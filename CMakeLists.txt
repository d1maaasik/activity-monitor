cmake_minimum_required(VERSION 3.16)

project(UIRS_6SEM VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Charts)

qt_standard_project_setup()

qt_add_executable(UIRS_6SEM
    main.cpp
    mainwindow.h
    mainwindow.cpp
    activewindowtracker.h
    activewindowtracker.cpp
    idledetector.h
    idledetector.cpp
    databasemanager.cpp
    databasemanager.h
    applicationcontroller.cpp
    applicationcontroller.h
    applicationcontroller.h
    sessionmanager.cpp
    sessionmanager.h
    statisticsmanager.cpp
    statisticsmanager.h
    limitsmanager.h
    limitsmanager.cpp
    appusagelimiter.cpp
    appusagelimiter.h
)

target_link_libraries(UIRS_6SEM PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
)

set_target_properties(UIRS_6SEM PROPERTIES
    WIN32_EXECUTABLE TRUE
)
