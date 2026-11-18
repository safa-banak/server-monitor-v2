add_executable(dashboard src/main.cpp)
target_include_directories(dashboard PRIVATE src)
target_link_libraries(dashboard PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
