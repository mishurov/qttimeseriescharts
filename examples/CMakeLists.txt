# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22)

project(QtTimeSeriesChartsExamples VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

set(PROJECT_SOURCES main.cpp)

if(APPLE)
    set(MACOSX_BUNDLE_ICON_FILE qtimeseriescharts.icns)
    set(APP_ICON_MACOS "${CMAKE_CURRENT_SOURCE_DIR}/qtimeseriescharts.icns")
    set_source_files_properties(${APP_ICON_MACOS} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    set(PROJECT_SOURCES ${PROJECT_SOURCES} ${APP_ICON_MACOS})
elseif(WIN32)
    set(APP_ICON_WINDOWS "${CMAKE_CURRENT_SOURCE_DIR}/qtimeseriescharts.rc")
    set(PROJECT_SOURCES ${PROJECT_SOURCES} ${APP_ICON_WINDOWS})
endif()

add_subdirectory(../src ${CMAKE_CURRENT_BINARY_DIR}/QtTimeSeriesCharts)

qt_add_executable(app${PROJECT_NAME} main.cpp)
qt_add_resources(app${PROJECT_NAME} "icons" PREFIX "/icons" FILES qtimeseriescharts.ico)

## compiles all qml files into binary
# file(GLOB_RECURSE QML_SOURCES
#     RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
#     ${CMAKE_CURRENT_SOURCE_DIR}/*.qml
#     ${CMAKE_CURRENT_SOURCE_DIR}/*.js
# )

set(QML_SOURCES "Main.qml")

qt_add_qml_module(app${PROJECT_NAME}
    URI ${PROJECT_NAME}
    QML_FILES
        ${QML_SOURCES}
    SOURCES
        backend.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting a
# explicit, fixed bundle identifier manually though.
set_target_properties(app${PROJECT_NAME} PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appQtTimeSeriesChartsExamples
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE FALSE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(app${PROJECT_NAME}
    PRIVATE
    QtTimeSeriesCharts
    Qt6::Quick
)

target_include_directories(app${PROJECT_NAME} PUBLIC ../src)
#target_link_directories(app${PROJECT_NAME} PRIVATE ./QtTimeSeriesCharts)

include(GNUInstallDirs)
install(TARGETS app${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
