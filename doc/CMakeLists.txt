# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22)

project(QtTimeSeriesChartsDoc VERSION 0.1)

find_package(Qt6 REQUIRED COMPONENTS CoreTools)

set(Qt6_BIN_DIR ${Qt6_DIR}/../../../bin)

find_program(QTPATHS_EXECUTABLE
    NAMES qtpaths
    PATHS ${Qt6_BIN_DIR}
    NO_DEFAULT_PATH
)

find_program(QDOC_EXECUTABLE
    NAMES qdoc
    PATHS ${Qt6_BIN_DIR}
    NO_DEFAULT_PATH
)

execute_process(
    COMMAND ${QTPATHS_EXECUTABLE} --query QT_INSTALL_DOCS
    OUTPUT_VARIABLE QT_INSTALL_DOCS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

execute_process(
    COMMAND ${QTPATHS_EXECUTABLE} --query QT_INSTALL_HEADERS
    OUTPUT_VARIABLE QT_INSTALL_HEADERS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

execute_process(
    COMMAND ${QTPATHS_EXECUTABLE} --query QT_VERSION
    OUTPUT_VARIABLE QT_VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

add_custom_target(generate_new_docs
    ${CMAKE_COMMAND} -E rm -rf ${CMAKE_CURRENT_BINARY_DIR}/html-new
    COMMAND ${CMAKE_COMMAND}
        -E env
            QT_INSTALL_DOCS=${QT_INSTALL_DOCS}
            QT_INSTALL_HEADERS=${QT_INSTALL_HEADERS}
            QT_VERSION=${QT_VERSION}
            QT_VER=${QT_VERSION}
            QT_VERSION_TAG=${QT_VERSION}
        ${QDOC_EXECUTABLE}
            --outputdir=${CMAKE_CURRENT_BINARY_DIR}/html-new
            ${CMAKE_CURRENT_SOURCE_DIR}/qttimeseriescharts.qdocconf
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running QDoc..."
    VERBATIM
)

add_custom_target(replace_with_new_docs
    ALL
    ${CMAKE_COMMAND} -E rm -rf ${CMAKE_CURRENT_BINARY_DIR}/html
    COMMAND ${CMAKE_COMMAND} -E rename
        ${CMAKE_CURRENT_BINARY_DIR}/html-new
        ${CMAKE_CURRENT_BINARY_DIR}/html
    DEPENDS generate_new_docs
    COMMENT "Removing previous docs..."
    VERBATIM
)
