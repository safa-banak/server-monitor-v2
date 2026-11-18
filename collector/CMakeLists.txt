add_executable(collector src/main.cpp)
target_include_directories(collector PRIVATE src)
target_link_libraries(collector PRIVATE SQLite::SQLite3)
