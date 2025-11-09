cmake_minimum_required(VERSION 3.19)
project(organizer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(organizer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    task.h task.cpp
    taskmodel.h taskmodel.cpp
    taskswindow.h taskswindow.cpp taskswindow.ui
    calendarwindow.h calendarwindow.cpp calendarwindow.ui
    datetimedelegate.h datetimedelegate.cpp
    enumdelegate.h enumdelegate.cpp
)

qt_add_translations(
    TARGETS organizer
    TS_FILES organizer_pl_PL.ts
)

target_link_libraries(organizer
    PRIVATE
        Qt::Core
        Qt::Widgets
)
target_link_libraries(organizer PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS organizer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET organizer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
