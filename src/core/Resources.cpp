// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Resources.h"

#include <QtGlobal>

// Q_INIT_RESOURCE must be used outside of any namespace, therefore the
// registration lives in this file-local helper.
static void registerCoreResources()
{
    Q_INIT_RESOURCE(resources);
    Q_INIT_RESOURCE(qmake_qmake_qm_files);
}

namespace NEnergy {

// Registers the resources exactly once.
void initResources()
{
    static bool registered = false;
    if (!registered) {
        registerCoreResources();
        registered = true;
    }
}

} // namespace NEnergy
