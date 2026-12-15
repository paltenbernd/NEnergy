// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QString>

namespace NEnergy {

// Static information about the application.
class AppInfo
{
public:
    // Short application name, also used for the settings and data folders.
    static QString name();

    // Long, human readable name.
    static QString displayName();

    // Version from the qmake project (NENERGY_VERSION in src/common.pri).
    static QString version();

    // Name of the author.
    static QString author();

    // E-mail address of the author.
    static QString authorEmail();

    // SPDX identifier of the licence.
    static QString license();

    // Reverse-DNS identifier, used for the desktop file and AppStream.
    static QString desktopFileId();

    // Organisation domain.
    static QString organizationDomain();

    // Absolute path of the installed 256 px icon (used by notifications).
    static QString installedIconPath();
};

} // namespace NEnergy
