add_executable(agent src/main.cpp src/collectors/LinuxProcCollector.cpp)
target_include_directories(agent PRIVATE src)
