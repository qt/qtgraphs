# Copyright (C) 2026 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

cmake_minimum_required(VERSION 3.16)

project(customseriescanvas LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Graphs)

qt_standard_project_setup(REQUIRES 6.12)

if(NOT QT_FEATURE_graphs_2d_high_performance_backend)
    message(FATAL_ERROR
        "This example needs Qt Graphs built with "
        "-feature-graphs-2d-high-performance-backend.")
endif()

qt_add_executable(customseriescanvas
    main.cpp
)

set_target_properties(customseriescanvas PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

target_link_libraries(customseriescanvas PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Graphs
)

qt_add_qml_module(customseriescanvas
    URI CustomSeriesCanvasExample
    QML_FILES
        qml/customseriescanvas/Main.qml
        qml/customseriescanvas/LegendItem.qml
        qml/customseriescanvas/CountryLegend.qml
        qml/customseriescanvas/YearRangeSelector.qml
    SOURCES bubblechart.h bubblechart.cpp
    DEPENDENCIES
        QtGraphs
)

qt_add_resources(customseriescanvas "data"
    PREFIX "/data"
    BASE data
    FILES data/bubble_data_subset.csv
)
