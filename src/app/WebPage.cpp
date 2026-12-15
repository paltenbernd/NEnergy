// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "WebPage.h"

#ifdef Q_OS_WASM
#include <emscripten/val.h>

#include <string>
#endif

namespace NEnergy::WebPage {

// document.title of the page.
void setTitle(const QString &title)
{
#ifdef Q_OS_WASM
    emscripten::val::global("document").set("title", title.toStdString());
#else
    Q_UNUSED(title)
#endif
}

// window.onbeforeunload: a handler that cancels the event makes the browser
// show its own "Leave page?" question; null removes it.
void setLeaveWarning(bool enabled)
{
#ifdef Q_OS_WASM
    emscripten::val window = emscripten::val::global("window");
    if (enabled) {
        const emscripten::val handler = emscripten::val::global("Function").new_(
            std::string("event"), std::string("event.preventDefault(); event.returnValue = ''; return '';"));
        window.set("onbeforeunload", handler);
    } else {
        window.set("onbeforeunload", emscripten::val::null());
    }
#else
    Q_UNUSED(enabled)
#endif
}

} // namespace NEnergy::WebPage
