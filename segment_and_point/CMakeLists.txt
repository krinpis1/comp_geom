cmake_minimum_required(VERSION 3.16)

project(segment_and_point VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    drawwidget.cpp
    drawwidget.h
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(segment_and_point
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(segment_and_point
        ${PROJECT_SOURCES}
    )
endif()

target_link_libraries(segment_and_point PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

target_include_directories(segment_and_point PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(segment_and_point)
endif()
