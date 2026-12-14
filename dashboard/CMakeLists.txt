set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_executable(dashboard
    src/main.cpp
    src/MainWindow.cpp
    src/QueryClient.cpp
)

target_link_libraries(dashboard PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::Charts
)

target_include_directories(dashboard PRIVATE
    src
)
