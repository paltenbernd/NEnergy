// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "PyRound.h"

#include <array>
#include <charconv>
#include <cmath>
#include <system_error>

namespace NEnergy {

// Rounds like Python: std::to_chars with a fixed precision produces the
// correctly rounded decimal representation of the exact binary value
// (ties to even, independent of the C locale); parsing it back yields the
// same double Python would return.
double pyRound(double value, int digits)
{
    if (!std::isfinite(value)) {
        return value;
    }
    std::array<char, 512> buffer{};
    const std::to_chars_result written = std::to_chars(buffer.data(), buffer.data() + buffer.size(),
                                                       value, std::chars_format::fixed, digits);
    if (written.ec != std::errc()) {
        return value;
    }
    double result = 0.0;
    const std::from_chars_result parsed = std::from_chars(buffer.data(), written.ptr, result);
    if (parsed.ec != std::errc()) {
        return value;
    }
    return result;
}

// Limits a value to [minValue, maxValue] (Python: min(max(value, lo), hi)).
double clampValue(double value, double minValue, double maxValue)
{
    return pyMin(pyMax(value, minValue), maxValue);
}

// Python max(): returns the first argument unless the second one is larger.
double pyMax(double first, double second)
{
    return (second > first) ? second : first;
}

// Python min(): returns the first argument unless the second one is smaller.
double pyMin(double first, double second)
{
    return (second < first) ? second : first;
}

// Port of the float branch of CPython's builtin_sum_impl (3.12+).
double pySum(const std::vector<double> &values)
{
    double result = 0.0;
    double compensation = 0.0;
    for (const double value : values) {
        const double total = result + value;
        if (std::fabs(result) >= std::fabs(value)) {
            compensation += (result - total) + value;
        } else {
            compensation += (value - total) + result;
        }
        result = total;
    }
    if (compensation != 0.0 && std::isfinite(compensation)) {
        result += compensation;
    }
    return result;
}

} // namespace NEnergy
