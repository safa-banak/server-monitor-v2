cmake_minimum_required(VERSION 3.20)

# Project definition and language
project(server_monitor LANGUAGES CXX)

# Setting the C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find system libraries
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Charts)
find_package(SQLite3 REQUIRED)
find_package(Threads REQUIRED)

# --- Setup Google Test ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Activating tests
enable_testing()

# Add test folder
add_subdirectory(tests)

# Add subdirectories (modules)
add_subdirectory(agent)
add_subdirectory(collector)
add_subdirectory(dashboard)
