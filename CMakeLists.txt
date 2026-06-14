cmake_minimum_required(VERSION 3.16)

project(rock5_panel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(rock5_panel
    main.cpp
    system_monitor.cpp
)

target_link_libraries(rock5_panel
    Qt5::Widgets
)