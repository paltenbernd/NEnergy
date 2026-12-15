// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTimer>

#include <memory>

namespace NEnergy {

// Drives the simulated day (1..365): manual stepping and automatic playback
// with a fixed interval; playback wraps from day 365 to day 1 like the
// original frontend (useSimulation hook).
class SimulationClock : public QObject
{
    Q_OBJECT

public:
    static constexpr int FirstDay = 1;
    static constexpr int LastDay = 365;
    static constexpr int DefaultIntervalMs = 120;
    static constexpr int MinimumYear = 1900;
    static constexpr int MaximumYear = 2999;
    static constexpr int DefaultYear = 2026;

    // Creates a stopped clock at the given day and year.
    explicit SimulationClock(int startDay = FirstDay, int startYear = DefaultYear);

    // Returns the simulated year (only displayed; the weather data is the
    // same averaged year for every simulated year).
    int year() const;

    // Returns the current day.
    int currentDay() const;

    // Returns true while the playback is running.
    bool isPlaying() const;

    // Returns the playback interval in milliseconds.
    int intervalMs() const;

    // Changes the playback interval in milliseconds.
    void setIntervalMs(int intervalMs);

public Q_SLOTS:
    // Jumps to a day; values are clamped to 1..365.
    void setCurrentDay(int day);

    // Changes the simulated year; values are clamped to 1900..2999.
    void setYear(int year);

    // Starts the playback.
    void play();

    // Stops the playback.
    void pause();

    // Starts or stops the playback.
    void toggle();

    // Moves one day forward (stops at day 365).
    void stepForward();

    // Moves one day backward (stops at day 1).
    void stepBackward();

    // Advances like a playback tick: day 365 wraps to day 1.
    void advance();

Q_SIGNALS:
    // Emitted whenever the current day changes.
    void dayChanged(int day);

    // Emitted whenever the simulated year changes.
    void yearChanged(int year);

    // Emitted when the playback starts or stops.
    void playingChanged(bool playing);

    // Emitted when the playback wraps from day 365 to day 1; completedYear
    // is the year that has just ended.
    void yearCompleted(int completedYear);

private:
    std::unique_ptr<QTimer> m_timer;
    int m_day = FirstDay;
    int m_year = DefaultYear;
};

} // namespace NEnergy
