cmake_minimum_required(VERSION 3.16)
project(PhotoEditor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

# Основное приложение
add_executable(PhotoEditor
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(PhotoEditor Qt5::Widgets)

# Подключаем тесты как подпроект
add_subdirectory(tests)

# Для Windows
if(WIN32)
    set_target_properties(PhotoEditor PROPERTIES WIN32_EXECUTABLE TRUE)
endif()