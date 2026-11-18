cmake_minimum_required(VERSION 3.20)
project(server_monitor LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)
find_package(SQLite3 REQUIRED)

add_subdirectory(agent)
add_subdirectory(collector)
add_subdirectory(dashboard)
