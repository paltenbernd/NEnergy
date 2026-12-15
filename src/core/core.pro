# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Static library containing everything that does not need a GUI:
# the ported simulation logic, SQLite persistence, settings, the simulation
# clock, notification rules, single-instance handling, resources and the
# embedded translations. Both the application and the unit tests link it.

include(../common.pri)

TEMPLATE = lib
TARGET   = nenergycore
CONFIG  += staticlib lrelease embed_translations
QT       = core sql

# version.h is generated into the build directory from version.h.in.
NENERGY_VERSION_QUOTED = \"$$NENERGY_VERSION\"
QMAKE_SUBSTITUTES += version.h.in
INCLUDEPATH       += $$OUT_PWD
OTHER_FILES       += version.h.in

RESOURCES += $$NENERGY_ROOT_DIR/resources/resources.qrc

TRANSLATIONS = $$NENERGY_ROOT_DIR/translations/nenergy_de.ts
QM_FILES_RESOURCE_PREFIX = /i18n

HEADERS += \
    AbstractNotifier.h \
    AppInfo.h \
    AppSettings.h \
    SettingsDocument.h \
    SettingsStorage.h \
    EnergyCalculator.h \
    EnergyModel.h \
    Formatting.h \
    House.h \
    HouseRepository.h \
    HouseTableModel.h \
    Localization.h \
    MapGeometry.h \
    NotificationCenter.h \
    NotificationPolicy.h \
    NotificationSettings.h \
    PyRound.h \
    Resources.h \
    Season.h \
    SolarOrientation.h \
    SimulationClock.h \
    SimulationConfig.h \
    SimulationResult.h \
    Theme.h \
    WeatherData.h \
    ZoomController.h

SOURCES += \
    AppInfo.cpp \
    AppSettings.cpp \
    SettingsDocument.cpp \
    SettingsStorage.cpp \
    EnergyCalculator.cpp \
    EnergyModel.cpp \
    Formatting.cpp \
    House.cpp \
    HouseRepository.cpp \
    HouseTableModel.cpp \
    Localization.cpp \
    MapGeometry.cpp \
    NotificationCenter.cpp \
    NotificationPolicy.cpp \
    PyRound.cpp \
    Resources.cpp \
    Season.cpp \
    SolarOrientation.cpp \
    SimulationClock.cpp \
    SimulationConfig.cpp \
    SimulationResult.cpp \
    Theme.cpp \
    WeatherData.cpp \
    ZoomController.cpp

# Single instance via QLocalServer - not available in the browser.
!wasm {
    QT      += network
    HEADERS += SingleInstanceGuard.h
    SOURCES += SingleInstanceGuard.cpp
}
