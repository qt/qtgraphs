# Copyright (C) 2024 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

cmake_minimum_required(VERSION 3.16)
project(cockpit LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTORCC ON)

if(NOT DEFINED INSTALL_EXAMPLESDIR)
  set(INSTALL_EXAMPLESDIR "examples")
endif()

set(INSTALL_EXAMPLEDIR "${INSTALL_EXAMPLESDIR}")

find_package(Qt6 COMPONENTS Core)

qt_standard_project_setup()
find_package(Qt6 COMPONENTS Gui)
find_package(Qt6 COMPONENTS Quick)
find_package(Qt6 COMPONENTS Graphs)
find_package(Qt6 COMPONENTS ShaderTools)

qt_add_executable(cockpit
    main.cpp
)
set_target_properties(cockpit PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

target_link_libraries(cockpit PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::Graphs
    Qt6::ShaderTools
)

qt_add_qml_module(cockpit
    URI CockpitExample
    NO_RESOURCE_TARGET_PATH
    QML_FILES
        qml/cockpit/main.qml
        qml/cockpit/Speedometer.qml
        qml/cockpit/Map.qml
        qml/cockpit/ArtificialHorizon.qml
        qml/cockpit/VibrationSensor.qml
        qml/cockpit/ControlPanel.qml
)

qt_add_shaders(cockpit "cockpit_shaders"
    GLSL "300es, 330"
    PREFIX
        ""
    FILES
        qml/cockpit/bar.frag
        qml/cockpit/circleMarker.frag
        qml/cockpit/pitchbar.frag
)

qt_add_resources(cockpit "cockpit_resources"
    PREFIX
        ""
    FILES
        qml/cockpit/airplane-ico.png
        qml/cockpit/plane-fro.png
)

install(TARGETS cockpit
    RUNTIME DESTINATION "${INSTALL_EXAMPLEDIR}"
    BUNDLE DESTINATION "${INSTALL_EXAMPLEDIR}"
    LIBRARY DESTINATION "${INSTALL_EXAMPLEDIR}"
)
