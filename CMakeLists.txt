
cmake_minimum_required(VERSION 3.16)

project(TaskTracker VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    Sql
)

qt_standard_project_setup()

qt_add_executable(TaskTracker

    main.cpp

    mainwindow.h
    mainwindow.cpp

    task.h
    task.cpp

    taskmanager.h
    taskmanager.cpp

    databasemanager.h
    databasemanager.cpp

    addtaskdialog.h
    addtaskdialog.cpp
)

target_link_libraries(TaskTracker PRIVATE
    Qt6::Widgets
    Qt6::Sql
)
