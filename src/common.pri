# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Settings shared by all sub projects.

NENERGY_VERSION = 1.4.0

CONFIG += c++17 warn_on
CONFIG -= debug_and_release debug_and_release_target

QMAKE_CXXFLAGS += -Wextra -Wpedantic
# Qt 6.12 headers use "= delete(message)" (C++26), which clang reports as an
# extension in C++17 mode with -Wpedantic.
wasm: QMAKE_CXXFLAGS += -Wno-c++26-extensions

DEFINES += \
    QT_NO_CAST_FROM_ASCII \
    QT_NO_CAST_TO_ASCII \
    QT_NO_URL_CAST_FROM_STRING \
    QT_DISABLE_DEPRECATED_BEFORE=0x060000

# Web version (WebAssembly, see packaging/build-wasm.sh): file dialogs of the
# browser, no D-Bus notifications, no single instance. CONFIG+=web_ui builds
# the same user interface on the desktop, e.g. to try it without Emscripten.
wasm|web_ui {
    CONFIG  += nenergy_web
    DEFINES += NENERGY_WEB
}

NENERGY_SRC_DIR = $$PWD
NENERGY_ROOT_DIR = $$clean_path($$PWD/..)

INCLUDEPATH += $$PWD/core
DEPENDPATH  += $$PWD/core
