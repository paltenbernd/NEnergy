// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Localization.h"

#include <QCoreApplication>
#include <QLibraryInfo>

namespace NEnergy {

// Creates the (empty) translators.
Localization::Localization()
    : m_appTranslator(std::make_unique<QTranslator>())
    , m_qtTranslator(std::make_unique<QTranslator>())
{
}

// Uninstalls the translators before they are destroyed.
Localization::~Localization()
{
    if (m_appInstalled) {
        QCoreApplication::removeTranslator(m_appTranslator.get());
    }
    if (m_qtInstalled) {
        QCoreApplication::removeTranslator(m_qtTranslator.get());
    }
}

// Tries the locale's UI languages in order (e.g. de_DE, de) for both the
// application and Qt's own translations and sets the default locale used
// for number and date formatting.
bool Localization::install(const QLocale &locale)
{
    QLocale::setDefault(locale);

    if (m_qtTranslator->load(locale, QStringLiteral("qtbase"), QStringLiteral("_"),
                             QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        m_qtInstalled = QCoreApplication::installTranslator(m_qtTranslator.get());
    }
    if (m_appTranslator->load(locale, QStringLiteral("nenergy"), QStringLiteral("_"), QStringLiteral(":/i18n"))) {
        m_appInstalled = QCoreApplication::installTranslator(m_appTranslator.get());
    }
    return m_appInstalled;
}

// Returns the language of the loaded translation file.
QString Localization::language() const
{
    if (!m_appInstalled) {
        return QStringLiteral("en");
    }
    const QString language = m_appTranslator->language();
    return language.isEmpty() ? QStringLiteral("en") : language.left(2);
}

// English (source) and German.
QStringList Localization::availableLanguages()
{
    return {QStringLiteral("en"), QStringLiteral("de")};
}

} // namespace NEnergy
