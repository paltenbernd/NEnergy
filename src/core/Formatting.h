// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDate>
#include <QLocale>
#include <QString>

namespace NEnergy {

// Locale aware formatting helpers used by the user interface and the
// notification texts.
class Formatting
{
public:
    // Year used to map a simulated day of year to a calendar date (a
    // non-leap year, as in the original frontend).
    static constexpr int ReferenceYear = 2023;

    // Converts a day of year (1..365) into a date of the reference year.
    static QDate dateForDay(int day);

    // Converts a date into a day of year (1..365).
    static int dayForDate(const QDate &date);

    // Formats a day as "dd. MMMM" (e.g. "07. December" / "07. Dezember").
    static QString dayLabel(int day, const QLocale &locale = QLocale());

    // Formats a day of a simulated year as "dd. MMMM yyyy"
    // (e.g. "07. December 2026" / "07. Dezember 2026").
    static QString dayLabel(int day, int year, const QLocale &locale = QLocale());

    // Formats a number with a fixed number of decimals using the locale's
    // decimal separator, without group separators.
    static QString number(double value, int decimals, const QLocale &locale = QLocale());

    // Formats a number or returns the placeholder if it is not available
    // (NaN or, when negativeIsMissing is set, the backend's -1 marker).
    static QString numberOrPlaceholder(double value, int decimals, bool negativeIsMissing,
                                       const QLocale &locale = QLocale());
};

} // namespace NEnergy
