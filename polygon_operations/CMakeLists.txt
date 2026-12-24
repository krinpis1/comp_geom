cmake_minimum_required(VERSION 3.16)
project(PolygonOperationsQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

qt_add_executable(PolygonOperationsQt
    main.cpp
    mainwindow.h
    mainwindow.cpp
    polygon_canvas.h
    polygon_canvas.cpp
)

target_link_libraries(PolygonOperationsQt PRIVATE Qt6::Widgets)
