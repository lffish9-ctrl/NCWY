cmake_minimum_required(VERSION 3.19)
project(NCWY LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(NCWY
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    filter.h filter.cpp
    filter_group.h filter_group.cpp
    res.qrc
    CreateFilterWindow.h CreateFilterWindow.cpp
    CredDiag.h CredDiag.cpp
    Executer.h Executer.cpp
    py_worker.h py_worker.cpp
    credential.h

)

qt_add_resources(NCWY "resources"
    PREFIX "/"
    FILES
        res.qrc
)

target_link_libraries(NCWY
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS NCWY
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET NCWY
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

find_package(Qt6 REQUIRED COMPONENTS Sql)
target_link_libraries(NCWY PRIVATE Qt6::Sql)

if(NOT DEBUG)
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O3")
endif()

set(CMAKE_AUTORCC ON)
