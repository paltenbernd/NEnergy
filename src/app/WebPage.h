// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QString>

namespace NEnergy::WebPage {

// Returns true for the web version (WebAssembly, or CONFIG+=web_ui on the
// desktop): settings are loaded and saved with the file dialogs of the
// browser, there is no "Quit" and no single instance.
constexpr bool isWebUi()
{
#ifdef NENERGY_WEB
    return true;
#else
    return false;
#endif
}

// Sets the title of the browser tab (no effect outside the browser).
void setTitle(const QString &title);

// Lets the browser ask before the page is closed or reloaded, e.g. while
// there are unsaved settings (no effect outside the browser).
void setLeaveWarning(bool enabled);

} // namespace NEnergy::WebPage
