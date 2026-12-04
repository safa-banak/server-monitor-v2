add_executable(collector
    src/main.cpp
    src/storage/SqliteSink.cpp
    src/server/TcpIngestServer.cpp
    src/server/QueryServer.cpp
)

# اضافه کردن مسیر هدرها
target_include_directories(collector PRIVATE
    ${CMAKE_SOURCE_DIR}/third_party
    src
)

# لینک کردن کتابخانه‌ها
target_link_libraries(collector PRIVATE
    SQLite::SQLite3
    Threads::Threads
)
