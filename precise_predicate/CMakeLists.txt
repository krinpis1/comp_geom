cmake_minimum_required(VERSION 3.16)

project(OrientationPredicateQt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Widgets)

add_executable(OrientationPredicateQt
    main.cpp
    mainwindow.h
    mainwindow.cpp
    bigint.h
    bigint.cpp
)

target_link_libraries(OrientationPredicateQt PRIVATE Qt6::Widgets)
