#include "storage/SqliteSink.h"
#include <iostream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

namespace monitor {

SqliteSink::SqliteSink(const std::string& db_path) {
    if (sqlite3_open(db_path.c_str(), &db_) != SQLITE_OK){
	std::cerr << "[SqliteSink] Failed to open DB: " << sqlite3_errmsg(db_) << "\n";
	sqlite3_close(db_);
	db_ = nullptr;
	return;
    }
    init_schema();
}

SqliteSink::~SqliteSink(){
    if (db_) {
	sqlite3_close(db_);
    }
}

void SqliteSink::init_schema() {
    const char* sql = R"(
	CREATE TABLE IF NOT EXISTS hosts (
    	    host_id        TEXT PRIMARY KEY,
	    hostname       TEXT NOT NULL,
	    last_seen_ms   INTEGER NOT NULL
	);
	CREATE TABLE IF NOT EXISTS samples (
	    id              INTEGER PRIMARY KEY AUTOINCREMENT,
	    host_id         TEXT NOT NULL,
	    ts_ms	    INTEGER NOT NULL,
	    received_at_ms  INTEGER NOT NULL,
	    cpu_pct	    REAL,
	    mem_total       INTEGER,
	    mem_used	    INTEGER,
	    load1	    REAL
	);
	CREATE INDEX IF NOT EXISTS idx_samples_host_ts ON samples(host_id, ts_ms);
    )";

    char* err_msg = nullptr;
    if (sqlite3_exec(db_, sql, nullptr, nullptr, &err_msg) != SQLITE_OK) {
        std::cerr << "[SqliteSink] Schema error: " << err_msg << "\n";
	sqlite3_free(err_msg);
    } 
}

bool SqliteSink::insert_sample(const std::string& host_id, const std::string& hostname,
			long long ts_ms, long long received_at_ms,
			double cpu_pct, long long mem_total,
			long long mem_used, double load1) {
    std::lock_guard<std::mutex> lock(mtx_);
    
    sqlite3_exec(db_, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);
    
    // Upsert in hosts table
    const char* host_sql = "INSERT INTO hosts (host_id, hostname, last_seen_ms) "
			   "VALUES ( ?, ?, ? ) "
			   "ON CONFLICT(host_id) DO UPDATE SET last_seen_ms=excluded.last_seen_ms;";
    sqlite3_stmt* stmt_host = nullptr;
    sqlite3_prepare_v2(db_, host_sql, -1, &stmt_host, nullptr);
    sqlite3_bind_text(stmt_host, 1, host_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt_host, 2, hostname.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt_host, 3, received_at_ms);
    sqlite3_step(stmt_host);
    sqlite3_finalize(stmt_host);

    // Inserting in samples table
    const char* sample_sql = "INSERT INTO samples (host_id, ts_ms, received_at_ms, cpu_pct, mem_total, mem_used, load1)"
			     "VALUES ( ?, ?, ?, ?, ?, ?, ? );";
    sqlite3_stmt* stmt_sample = nullptr;
    sqlite3_prepare_v2(db_, sample_sql, -1, &stmt_sample, nullptr);
    sqlite3_bind_text(stmt_sample, 1, host_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt_sample, 2, ts_ms);
    sqlite3_bind_int64(stmt_sample, 3, received_at_ms);
    sqlite3_bind_double(stmt_sample, 4, cpu_pct);
    sqlite3_bind_int64(stmt_sample, 5, mem_total);
    sqlite3_bind_int64(stmt_sample, 6, mem_used);
    sqlite3_bind_double(stmt_sample, 7, load1);

    int rc = sqlite3_step(stmt_sample);
    sqlite3_finalize(stmt_sample);

    sqlite3_exec(db_, "COMMIT;", nullptr, nullptr, nullptr);

    return rc == SQLITE_DONE;
}

std::string SqliteSink::query_last(const std::string& host_id, int limit){
    std::lock_guard<std::mutex> lock(mtx_);      // Locking to prevent interference with `insert'
    
    // 1. Building a basic JSON structure
    json result;
    result["type"] = "result";
    result["v"] = 1;
    result["samples"] = json::array();
    
    // 2. Query preparation
    const char* sql = "SELECT ts_ms, cpu_pct, mem_total, mem_used, load1 "
                      "FROM samples WHERE host_id = ? "
                      "ORDER BY ts_ms DESC LIMIT ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
    std::cerr << "[SqliteSink] Query prepare error.\n";
    return "{\"type\":\"error\",\"message\":\"Query prepare failed\"}";
    }
    
    // 3. Binding parameters
    sqlite3_bind_text(stmt, 1, host_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, limit);
    
    // 4. Record-reading loop
    while (sqlite3_step(stmt) == SQLITE_ROW) {
    json sample;
    sample["ts_ms"]      = sqlite3_column_int64(stmt, 0);
    sample["cpu_pct"]    = sqlite3_column_double(stmt, 1);
    sample["mem_total"] = sqlite3_column_int64(stmt, 2);
    sample["mem_used"] = sqlite3_column_int64(stmt, 3);
    sample["load1"] = sqlite3_column_double(stmt, 4);
    
    result["samples"].push_back(sample);    
    }
    
    sqlite3_finalize(stmt);
    
    // 5. Convert to string and add \n (because our protocol is NDJSON
    return result.dump() + "\n";
    }
} // namespace monitor
