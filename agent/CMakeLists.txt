add_executable(agent src/main.cpp src/collectors/LinuxProcCollector.cpp src/transport/TcpTransport.cpp src/core/AgentLoop.cpp)
target_include_directories(agent PRIVATE src)
