cmake_minimum_required(VERSION 3.20)

# Project definition and language
project(server_monitor LANGUAGES CXX)

# Setting the C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find system libraries
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)
find_package(SQLite3 REQUIRED)
find_package(Threads REQUIRED)

# Add subdirectories (modules)
add_subdirectory(agent)
add_subdirectory(collector)
#add_subdirectory(dashboard)
