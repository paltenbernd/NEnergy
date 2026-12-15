// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SimulationClock.h"

namespace NEnergy {

namespace {

// Limits a day to the simulated range.
int clampDay(int day)
{
    if (day < SimulationClock::FirstDay) {
        return SimulationClock::FirstDay;
    }
    if (day > SimulationClock::LastDay) {
        return SimulationClock::LastDay;
    }
    return day;
}

// Limits a year to the supported range.
int clampYear(int year)
{
    if (year < SimulationClock::MinimumYear) {
        return SimulationClock::MinimumYear;
    }
    if (year > SimulationClock::MaximumYear) {
        return SimulationClock::MaximumYear;
    }
    return year;
}

} // namespace

// Creates the timer and connects its ticks to advance().
SimulationClock::SimulationClock(int startDay, int startYear)
    : m_timer(std::make_unique<QTimer>())
    , m_day(clampDay(startDay))
    , m_year(clampYear(startYear))
{
    m_timer->setInterval(DefaultIntervalMs);
    connect(m_timer.get(), &QTimer::timeout, this, &SimulationClock::advance);
}

// Returns the current day.
int SimulationClock::currentDay() const
{
    return m_day;
}

// Returns the simulated year.
int SimulationClock::year() const
{
    return m_year;
}

// Returns whether the timer is running.
bool SimulationClock::isPlaying() const
{
    return m_timer->isActive();
}

// Returns the timer interval.
int SimulationClock::intervalMs() const
{
    return m_timer->interval();
}

// Sets the timer interval (at least 10 ms).
void SimulationClock::setIntervalMs(int intervalMs)
{
    m_timer->setInterval(intervalMs < 10 ? 10 : intervalMs);
}

// Changes the day and notifies listeners if it really changed.
void SimulationClock::setCurrentDay(int day)
{
    const int clamped = clampDay(day);
    if (clamped == m_day) {
        return;
    }
    m_day = clamped;
    Q_EMIT dayChanged(m_day);
}

// Changes the year and notifies listeners if it really changed.
void SimulationClock::setYear(int year)
{
    const int clamped = clampYear(year);
    if (clamped == m_year) {
        return;
    }
    m_year = clamped;
    Q_EMIT yearChanged(m_year);
}

// Starts the timer.
void SimulationClock::play()
{
    if (m_timer->isActive()) {
        return;
    }
    m_timer->start();
    Q_EMIT playingChanged(true);
}

// Stops the timer.
void SimulationClock::pause()
{
    if (!m_timer->isActive()) {
        return;
    }
    m_timer->stop();
    Q_EMIT playingChanged(false);
}

// Switches between playing and paused.
void SimulationClock::toggle()
{
    if (isPlaying()) {
        pause();
    } else {
        play();
    }
}

// Day + 1, without wrapping.
void SimulationClock::stepForward()
{
    setCurrentDay(m_day + 1);
}

// Day - 1, without wrapping.
void SimulationClock::stepBackward()
{
    setCurrentDay(m_day - 1);
}

// Day + 1 with wrap-around at the end of the year; the playback then
// continues on January 1st of the next year.
void SimulationClock::advance()
{
    if (m_day >= LastDay) {
        const int completedYear = m_year;
        m_day = FirstDay;
        if (m_year < MaximumYear) {
            ++m_year;
        }
        Q_EMIT yearChanged(m_year);
        Q_EMIT dayChanged(m_day);
        Q_EMIT yearCompleted(completedYear);
        return;
    }
    ++m_day;
    Q_EMIT dayChanged(m_day);
}

} // namespace NEnergy
