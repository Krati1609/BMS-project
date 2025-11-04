cmake_minimum_required(VERSION 3.5)

project(BMSproject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup()

qt_add_executable(BMSproject
    BMSproject.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    main.cpp
    library.cpp
    library.h
    addbookdialog.cpp
    addbookdialog.h
    addbookdialog.ui
    markasreaddialog.cpp
    markasreaddialog.h
    markasreaddialog.ui
    viewbooksdialog.cpp
    viewbooksdialog.h
    viewbooksdialog.ui
    showstatsdialog.h showstatsdialog.cpp showstatsdialog.ui
    showstats.qrc
)

target_link_libraries(BMSproject PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
