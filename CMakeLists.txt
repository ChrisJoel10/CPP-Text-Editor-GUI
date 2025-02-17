cmake_minimum_required(VERSION 3.16)

project(QtTextEditor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    finddialog.cpp
    finddialog.h
)

add_executable(QtTextEditor ${PROJECT_SOURCES})

target_link_libraries(QtTextEditor PRIVATE Qt6::Widgets)

set_target_properties(QtTextEditor PROPERTIES
    WIN32_EXECUTABLE ON
)
