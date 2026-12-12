# Find the Google Test library
Include(GoogleTest)

# Create executable file for tests
add_executable(unit_tests
    test_sqlite.cpp
    ../collector/src/storage/SqliteSink.cpp # For now, we will compile the collector >
)

# Adding the path to the headers (since our test file requires SqliteSink.h)
target_include_directories(unit_tests PRIVATE
    ../collector/src
    ../third_party
)

# Linking GTest, SQLite, and Threads to Test
target_link_libraries(unit_tests PRIVATE
    GTest::gtest_main
    SQLite::SQLite3
    Threads::Threads
)

# Register tests for CTest
gtest_discover_tests(unit_tests)
