# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22)

project(QtTimeSeriesChartsTests VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Test Sql Gui)

set(CMAKE_AUTOMOC ON)

enable_testing(true)

qt_add_executable(run${PROJECT_NAME}
    auto/cpptest/main.cpp
    auto/cpptest/tst_qsimpletablemodel.cpp
    auto/cpptest/tst_modelmappers.cpp
)

add_test(NAME run${PROJECT_NAME} COMMAND ${PROJECT_NAME})

target_link_libraries(run${PROJECT_NAME}
    PRIVATE
    QtTimeSeriesCharts
    Qt::Test
    Qt6::Sql
    Qt6::Gui
)

target_include_directories(run${PROJECT_NAME} PUBLIC ../src)
