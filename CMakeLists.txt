# SPDX-FileCopyrightText: 2026 MorphGlass contributors
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.20)
project(morphglass VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
# The QML module's generated resource objects are linked into the shared
# KWin effect plugin, so every participating target must be position-independent.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(ECM 6.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})
include(ECMQmlModule)

# KDEInstallDirs must precede Qt's package discovery because Qt includes
# GNUInstallDirs and otherwise causes conflicting KDE install-dir defaults.
include(KDEInstallDirs)

find_package(KWin 6.8 CONFIG REQUIRED)
find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick)
find_package(KF6GlobalAccel 6.0 REQUIRED)
find_package(KF6CoreAddons 6.0 REQUIRED)

include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

# KWin effect plugins are MODULE_LIBRARY targets. Qt's QML module helper
# cannot use such a target as its backing library, so keep the QML resources
# in a separate static target and link that into the effect plugin.
add_library(morphglass_qml STATIC)
ecm_add_qml_module(morphglass_qml
    URI org.kde.kwin.morphglass
    QML_FILES qml/Main.qml
    QT_NO_PLUGIN
)

kcoreaddons_add_plugin(morphglass
    SOURCES
        src/main.cpp
        src/morphglass.cpp
    INSTALL_NAMESPACE "kwin/effects/plugins"
)

target_link_libraries(morphglass PRIVATE
    KWin::kwin
    KF6::CoreAddons
    KF6::GlobalAccel
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    morphglass_qml
)
