# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Common settings of the unit test projects.

include(../common.pri)

QT       = core sql network testlib
CONFIG  += console testcase no_testcase_installs
CONFIG  -= app_bundle
TEMPLATE = app

NENERGY_CORE_LIB_DIR = $$clean_path($$OUT_PWD/../../core)
LIBS           += -L$$NENERGY_CORE_LIB_DIR -lnenergycore
PRE_TARGETDEPS += $$NENERGY_CORE_LIB_DIR/libnenergycore.a
INCLUDEPATH    += $$NENERGY_CORE_LIB_DIR   # generated version.h

DEFINES += NENERGY_TEST_DATA_DIR=\\\"$$PWD/data\\\"

# Run the test immediately after linking; a failing test stops the build.
QMAKE_POST_LINK += QT_QPA_PLATFORM=offscreen $$shell_quote($$OUT_PWD/$$TARGET) -silent
