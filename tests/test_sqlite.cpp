#include <gtest/gtest.h>
#include "storage/SqliteSink.h"
#include <cstdio>
#include <string>

// A fixture (test environment) to avoid code duplication
class SqliteSinkTest : public ::testing::Test {
protected:
    void SetUp() override {
        db_path = "test_monitor.db";
        std::remove(db_path.c_str()); // Deleting the existing database (if it exists)
        sink = new monitor::SqliteSink(db_path);
    }

    void TearDown() override {
        delete sink;
        std::remove(db_path.c_str());  // Clearing the database after the test is complete
    }

    std::string db_path;
    monitor::SqliteSink* sink;
};

// Test 1: Do insertion (Insert) and reading (Query) work correctly?
TEST_F(SqliteSinkTest, InsertAndQuery) {
    // 1. Insert a test record
    bool success = sink->insert_sample(
	"test-host-id", "test-hostname",
	1000, 2000,    // ts_ms, received_at_ms
	45.5, 8000, 4000, 1.5  // cpu, mem_total, mem_used, load
    );

    ASSERT_TRUE(success);    // Checking whether the insertion was successful or not

    // 2. Reading a record from the database
    std::string json_result = sink->query_last("test-host-id", 10);

    // 3. Check if the data is returned correctly
    // Since the output is JSON, we check whether the value `cpu_pct` (i.e., 45.5) is present in it.
    ASSERT_NE(json_result.find("45.5"), std::string::npos);
    ASSERT_NE(json_result.find("1000"), std::string::npos);
}
