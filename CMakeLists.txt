cmake_minimum_required(VERSION 3.16)
project(MazeSolver VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_add_executable(MazeSolver WIN32
    main.cpp mainwindow.cpp mainwindow.h mainwindow.ui
    MazeData.cpp MazeData.h MazeGenerator.cpp MazeGenerator.h
    AlgorithmCore.cpp AlgorithmCore.h
)
target_link_libraries(MazeSolver PRIVATE Qt6::Widgets)
if(MSVC)
    target_compile_options(MazeSolver PRIVATE /utf-8)
endif()
