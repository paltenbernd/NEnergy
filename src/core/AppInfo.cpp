// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "AppInfo.h"

#include "version.h"

namespace NEnergy {

// "NEnergy"
QString AppInfo::name()
{
    return QStringLiteral("NEnergy");
}

// "Neighbourhood Energy"
QString AppInfo::displayName()
{
    return QStringLiteral("Neighbourhood Energy");
}

// The version string defined in common.pri.
QString AppInfo::version()
{
    return QStringLiteral(NENERGY_VERSION);
}

// The author.
QString AppInfo::author()
{
    return QStringLiteral("Peter Altenbernd");
}

// The author's e-mail address.
QString AppInfo::authorEmail()
{
    return QStringLiteral("peter.altenbernd@h-da.de");
}

// GPL-3.0-or-later.
QString AppInfo::license()
{
    return QStringLiteral("GPL-3.0-or-later");
}

// "de.h_da.NEnergy" (AppStream id and desktop file name).
QString AppInfo::desktopFileId()
{
    return QStringLiteral("de.h_da.NEnergy");
}

// "h-da.de"
QString AppInfo::organizationDomain()
{
    return QStringLiteral("h-da.de");
}

// The icon installed by the Debian package.
QString AppInfo::installedIconPath()
{
    return QStringLiteral("/usr/share/icons/hicolor/256x256/apps/nenergy.png");
}

} // namespace NEnergy
