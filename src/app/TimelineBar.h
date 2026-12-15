// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDate>
#include <QDateEdit>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QSpinBox>
#include <QToolButton>

#include <memory>

namespace NEnergy {

// Bottom bar: play/pause button, day slider and a date field with calendar.
class TimelineBar : public QFrame
{
    Q_OBJECT

public:
    // Builds the bar.
    TimelineBar();

    // Shows a day without emitting dayRequested().
    void setDay(int day);

    // Shows the simulated year without emitting yearRequested().
    void setYear(int year);

    // Switches the button between play and pause.
    void setPlaying(bool playing);

    // Adapts sizes to the zoom factor.
    void setScale(double scale);

Q_SIGNALS:
    // The play/pause button was clicked.
    void playToggled();

    // The user selected a day with the slider or the calendar.
    void dayRequested(int day);

    // The user changed the simulated year.
    void yearRequested(int year);

private Q_SLOTS:
    // Converts the date of the date field into a day of year.
    void handleDateChanged(const QDate &date);

private:
    // Sets the button icon for the current state.
    void updatePlayIcon();

    std::unique_ptr<QHBoxLayout> m_layout;
    std::unique_ptr<QToolButton> m_playButton;
    std::unique_ptr<QSlider> m_slider;
    std::unique_ptr<QDateEdit> m_dateEdit;
    std::unique_ptr<QLabel> m_yearLabel;
    std::unique_ptr<QSpinBox> m_yearEdit;
    bool m_playing = false;
    double m_scale = 1.0;
};

} // namespace NEnergy
