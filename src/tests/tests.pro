# SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Unit tests (Qt Test). Every test executable is run right after it has been
# linked (see tests.pri), so "make" fails as soon as a test fails.
# "make check" runs all of them again.

TEMPLATE = subdirs

SUBDIRS = \
    tst_calculations \
    tst_simulationresult \
    tst_persistence \
    tst_notifications \
    tst_controllers \
    tst_support
