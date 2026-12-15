// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Formatting.h"

#include <cmath>

namespace NEnergy {

// January 1st plus (day - 1) days; the day is clamped to 1..365.
QDate Formatting::dateForDay(int day)
{
    const int clamped = day < 1 ? 1 : (day > 365 ? 365 : day);
    return QDate(ReferenceYear, 1, 1).addDays(clamped - 1);
}

// The day of year of the date; invalid dates map to day 1.
int Formatting::dayForDate(const QDate &date)
{
    if (!date.isValid()) {
        return 1;
    }
    const int day = date.dayOfYear();
    return day > 365 ? 365 : day;
}

// "dd. MMMM" in the given locale.
QString Formatting::dayLabel(int day, const QLocale &locale)
{
    return locale.toString(dateForDay(day), QStringLiteral("dd. MMMM"));
}

// "dd. MMMM" of the reference year followed by the simulated year. The
// weather data has 365 days, so the day/month mapping always uses the
// non-leap reference year.
QString Formatting::dayLabel(int day, int year, const QLocale &locale)
{
    return dayLabel(day, locale) + QLatin1Char(' ') + QString::number(year);
}

// Fixed point formatting with the locale's decimal separator but without
// group separators (like toFixed() in the web frontend).
QString Formatting::number(double value, int decimals, const QLocale &locale)
{
    QLocale withoutGroups = locale;
    withoutGroups.setNumberOptions(locale.numberOptions() | QLocale::OmitGroupSeparator);
    return withoutGroups.toString(value, 'f', decimals);
}

// Like number(), but returns "-.--" for missing values.
QString Formatting::numberOrPlaceholder(double value, int decimals, bool negativeIsMissing, const QLocale &locale)
{
    if (std::isnan(value) || (negativeIsMissing && value == -1.0)) {
        return QStringLiteral("-.--");
    }
    return number(value, decimals, locale);
}

} // namespace NEnergy
