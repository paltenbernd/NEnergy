# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The desktop application "nenergy".

include(../common.pri)

TEMPLATE = app
TARGET   = nenergy
QT       = core gui widgets sql
!wasm: QT += network            # single instance (QLocalServer)
!nenergy_web: QT += dbus        # desktop notifications

# Static Qt for WebAssembly: link the SQLite driver of the in-memory database.
wasm: QTPLUGIN += qsqlite

NENERGY_CORE_LIB_DIR = $$clean_path($$OUT_PWD/../core)
LIBS           += -L$$NENERGY_CORE_LIB_DIR -lnenergycore
PRE_TARGETDEPS += $$NENERGY_CORE_LIB_DIR/libnenergycore.a
INCLUDEPATH    += $$NENERGY_CORE_LIB_DIR   # generated version.h

HEADERS += \
    AboutPage.h \
    DashboardWidget.h \
    HeaderPanel.h \
    HouseTableDelegate.h \
    InfoSidebar.h \
    IntroPage.h \
    MainWindow.h \
    NeighborhoodMap.h \
    PricePanel.h \
    SeasonEffects.h \
    SettingsPage.h \
    SummaryPanel.h \
    TimelineBar.h \
    ToggleSwitch.h \
    UiHelpers.h \
    WebPage.h \
    ZoomableScrollArea.h

SOURCES += \
    AboutPage.cpp \
    DashboardWidget.cpp \
    HeaderPanel.cpp \
    HouseTableDelegate.cpp \
    InfoSidebar.cpp \
    IntroPage.cpp \
    MainWindow.cpp \
    NeighborhoodMap.cpp \
    PricePanel.cpp \
    SeasonEffects.cpp \
    SettingsPage.cpp \
    SummaryPanel.cpp \
    TimelineBar.cpp \
    ToggleSwitch.cpp \
    UiHelpers.cpp \
    WebPage.cpp \
    ZoomableScrollArea.cpp \
    main.cpp

# D-Bus notifications only on the desktop.
!nenergy_web {
    HEADERS += DBusNotifier.h
    SOURCES += DBusNotifier.cpp
}

# ---------------------------------------------------------------------------
# Installation ("make install INSTALL_ROOT=<dir>"), used by build-deb.sh.
# Not for WebAssembly: build-wasm.sh collects the files for the web server.
# ---------------------------------------------------------------------------
!wasm {
isEmpty(PREFIX): PREFIX = /usr

target.path = $$PREFIX/bin

desktop.path  = $$PREFIX/share/applications
desktop.files = $$NENERGY_ROOT_DIR/packaging/de.h_da.NEnergy.desktop

metainfo.path  = $$PREFIX/share/metainfo
metainfo.files = $$NENERGY_ROOT_DIR/packaging/de.h_da.NEnergy.metainfo.xml

icon_scalable.path  = $$PREFIX/share/icons/hicolor/scalable/apps
icon_scalable.files = $$NENERGY_ROOT_DIR/resources/icons/nenergy.svg

# The PNG icons are renamed to nenergy.png while installing.
for(size, $$list(16 22 24 32 48 64 128 256 512)) {
    icon_$${size}.path  = $$PREFIX/share/icons/hicolor/$${size}x$${size}/apps
    icon_$${size}.extra = install -D -m 0644 $$shell_quote($$NENERGY_ROOT_DIR/resources/icons/nenergy-$${size}.png) \
                          $$shell_quote($(INSTALL_ROOT)$$PREFIX/share/icons/hicolor/$${size}x$${size}/apps/nenergy.png)
    INSTALLS += icon_$${size}
}

pixmap.path  = $$PREFIX/share/pixmaps
pixmap.extra = install -D -m 0644 $$shell_quote($$NENERGY_ROOT_DIR/resources/icons/nenergy-256.png) \
               $$shell_quote($(INSTALL_ROOT)$$PREFIX/share/pixmaps/nenergy.png)

INSTALLS += target desktop metainfo icon_scalable pixmap
} # !wasm
