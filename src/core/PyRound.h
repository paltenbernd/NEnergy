// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <vector>

namespace NEnergy {

// Rounds a value to the given number of decimal digits exactly like Python's
// built-in round(value, digits): the exact binary value is rounded and ties
// go to the even digit. This keeps the C++ port bit-compatible with the
// original Python backend.
double pyRound(double value, int digits);

// Limits a value to the closed interval [minValue, maxValue]; equivalent to
// the Python helper clamp() of the original backend.
double clampValue(double value, double minValue, double maxValue);

// Returns the larger of the two values with Python's max() tie semantics
// (the first argument wins on equality).
double pyMax(double first, double second);

// Returns the smaller of the two values with Python's min() tie semantics
// (the first argument wins on equality).
double pyMin(double first, double second);

// Sums the values exactly like Python's built-in sum() for floats. Since
// Python 3.12 (the backend runs on 3.12) sum() uses Neumaier's compensated
// summation, which can differ from naive addition in the last bit and thereby
// change a subsequent rounding.
double pySum(const std::vector<double> &values);

} // namespace NEnergy
