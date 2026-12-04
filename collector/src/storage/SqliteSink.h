#pragma once
#include <string>
#include <mutex>
#include <sqlite3.h>

namespace monitor {

class SqliteSink {
public:
    explicit SqliteSink(const std::string& db_path);
    ~SqliteSink();

    // Preventing Copying (Rule of Five)
    SqliteSink(const SqliteSink&) = delete;
    SqliteSink& operator=(const SqliteSink&) = delete;

    bool insert_sample(const std::string& host_id, const std::string& hostname,
                       long long ts_ms, long long received_at_ms, double cpu_pct,
                       long long mem_total, long long mem_used, double load1);
                       
    std::string query_last(const std::string& host_id, int limit);

private:
    void init_schema();
    sqlite3* db_ = nullptr;
    std::mutex mtx_;
};

} // namespace monitor
