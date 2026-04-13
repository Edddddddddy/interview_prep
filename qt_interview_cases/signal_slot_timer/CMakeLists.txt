cmake_minimum_required(VERSION 3.16)

project(qt_signal_slot_timer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(qt_signal_slot_timer
    main.cpp
)

target_link_libraries(qt_signal_slot_timer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

