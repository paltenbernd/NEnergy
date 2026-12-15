# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Top-level qmake project of NEnergy (Neighbourhood Energy).
#
#   core  - static library with the simulation logic, persistence and services
#   app   - the Qt Widgets desktop application "nenergy"
#   tests - Qt Test unit tests; they are executed automatically after linking,
#           so a failing test breaks the build. Use CONFIG+=notests to skip them.
#
#   packaging/build-deb.sh   Debian package (desktop), see README
#   packaging/build-wasm.sh  web version (WebAssembly), see README

TEMPLATE = subdirs

SUBDIRS = core app

core.subdir = src/core

app.subdir  = src/app
app.depends = core

# WebAssembly test programs cannot run on the build machine.
wasm: CONFIG += notests

!CONFIG(notests) {
    SUBDIRS += tests
    tests.subdir  = src/tests
    tests.depends = core
    # Build (and thereby run) the tests before the application is linked.
    app.depends  += tests
}

OTHER_FILES += \
    README.md \
    packaging/build-deb.sh \
    packaging/build-wasm.sh \
    packaging/nginx-nenergy.conf \
    packaging/smoke-test-wasm.py \
    .github/workflows/build.yml \
    packaging/de.h_da.NEnergy.desktop \
    packaging/de.h_da.NEnergy.metainfo.xml
