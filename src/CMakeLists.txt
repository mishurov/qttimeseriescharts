# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22)

project(QtTimeSeriesCharts VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick)

qt_standard_project_setup(REQUIRES 6.10)

set(PROJECT_SOURCES
    items/qabstractrenderable.cpp
    items/qconstantline.cpp
    items/qgridlines.cpp
    items/qngons.cpp
    items/qstrokeconfiguration.cpp
    items/animations.cpp
    items/series/appearances.cpp
    items/series/qabstractseries.cpp
    items/series/qvalueseries.cpp
    items/series/qcolorseries.cpp
    items/series/qbandseries.cpp
    items/series/qohlcseries.cpp
    items/axes/qabstractaxis.cpp
    items/axes/qtimeaxis.cpp
    items/axes/qvalueaxis.cpp
    rendering/qabstractrenderer.cpp
    rendering/qconstantlinerenderer.cpp
    rendering/qgridlinesrenderer.cpp
    rendering/qngonsrenderer.cpp
    rendering/qabstractseriesrenderer.cpp
    rendering/qarearenderer.cpp
    rendering/qhistogramrenderer.cpp
    rendering/qcandlestickrenderer.cpp
    rendering/qabstractaxisrenderer.cpp
    rendering/qtimeaxisrenderer.cpp
    rendering/qvalueaxisrenderer.cpp
    rendering/qsgnodes.cpp
    rendering/shapes.cpp
    rendering/stroker.cpp
    datamodel/qsimpletablemodel.cpp
    datamodel/modelmappers.cpp
)

qt_add_qml_module(${PROJECT_NAME}
    URI ${PROJECT_NAME}
    SHARED
    PLUGIN_TARGET ${PROJECT_NAME}plugin
    NO_PLUGIN_OPTIONAL
    SOURCES ${PROJECT_SOURCES}
)

if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE "-Wl,--export-all-symbols")
elseif(MSVC)
    set_target_properties(${PROJECT_NAME} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE QT_TIMESERIESCHARTS_LIB)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/items
    ${CMAKE_CURRENT_SOURCE_DIR}/items/axes
    ${CMAKE_CURRENT_SOURCE_DIR}/items/series
    ${CMAKE_CURRENT_SOURCE_DIR}/rendering
    ${CMAKE_CURRENT_SOURCE_DIR}/datamodel
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Quick
)

add_subdirectory(../tests ${CMAKE_CURRENT_BINARY_DIR}/Tests)

find_package(Python3 COMPONENTS Interpreter Development)
execute_process(
    COMMAND ${Python3_EXECUTABLE} -c
    "import site; print(next(p for p in site.getsitepackages() if 'site-packages' in p))"
    OUTPUT_VARIABLE Python3_SITELIB
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
list(APPEND CMAKE_PREFIX_PATH
    "${Python3_SITELIB}/shiboken6_generator/lib/cmake"
)

find_package(Shiboken6Tools)
if(Shiboken6Tools_FOUND)
    set(BINDINGS_LIBRARY Py${PROJECT_NAME})
    set(WRAPPED_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/bindings.h)
    set(TYPESYSTEM_FILE ${CMAKE_CURRENT_SOURCE_DIR}/bindings.xml)
    set(GENERATED_SOURCES
        ${CMAKE_CURRENT_BINARY_DIR}/${BINDINGS_LIBRARY}/pyqttimeseriescharts_module_wrapper.cpp
        ${CMAKE_CURRENT_BINARY_DIR}/${BINDINGS_LIBRARY}/qsimpletablemodel_wrapper.cpp)

    set(SHIBOKEN_EXTRA "")

    if(APPLE)
        set(SHIBOKEN_EXTRA
            "-I${Qt6_DIR}/../../../include"
            "--framework-include-paths=${Qt6_DIR}/../.."
        )
    endif()

    if(NOT MINGW)
        shiboken_generator_create_binding(
            EXTENSION_TARGET ${BINDINGS_LIBRARY}
            GENERATED_SOURCES ${GENERATED_SOURCES}
            HEADERS ${WRAPPED_HEADER}
            TYPESYSTEM_FILE ${TYPESYSTEM_FILE}
            LIBRARY_TARGET ${PROJECT_NAME}
            QT_MODULES Core Quick
            SHIBOKEN_EXTRA_OPTIONS ${SHIBOKEN_EXTRA}
        )
    endif()
endif()
