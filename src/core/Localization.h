// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QLocale>
#include <QString>
#include <QStringList>
#include <QTranslator>

#include <memory>

namespace NEnergy {

// Loads the translations that match the desktop language. English is the
// source language; German is shipped as nenergy_de.qm (embedded in the
// binary). Qt's own translations (qtbase_*.qm) are loaded from the system if
// available, so standard dialogs and context menus are translated as well.
class Localization
{
public:
    // Creates an object without loaded translations.
    Localization();

    // Removes the installed translators from the application.
    ~Localization();

    // Not copyable: the object owns a unique resource.
    Localization(const Localization &) = delete;

    // Not copy-assignable: the object owns a unique resource.
    Localization &operator=(const Localization &) = delete;

    // Loads and installs the translators for the locale (normally
    // QLocale::system()). Returns true if an application translation was
    // found; for English (or unsupported languages) false is returned and
    // the built-in English texts are used.
    bool install(const QLocale &locale);

    // Returns the language code of the installed application translation,
    // or "en" if the source texts are used.
    QString language() const;

    // Returns the languages the application is available in.
    static QStringList availableLanguages();

private:
    std::unique_ptr<QTranslator> m_appTranslator;
    std::unique_ptr<QTranslator> m_qtTranslator;
    bool m_appInstalled = false;
    bool m_qtInstalled = false;
};

} // namespace NEnergy
