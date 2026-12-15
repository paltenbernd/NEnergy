// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

namespace NEnergy {

// Registers the resources (icons, images, data, licence, translations) that
// are compiled into the static core library. Must be called once before the
// resources are used; calling it more than once is harmless.
void initResources();

} // namespace NEnergy
