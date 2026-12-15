// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "TimelineBar.h"

#include "Formatting.h"
#include "Theme.h"
#include "UiHelpers.h"

#include <QIcon>

namespace NEnergy {

// Creates button, slider (1..365) and date field (reference year).
TimelineBar::TimelineBar()
    : m_layout(std::make_unique<QHBoxLayout>())
    , m_playButton(std::make_unique<QToolButton>())
    , m_slider(std::make_unique<QSlider>(Qt::Horizontal))
    , m_dateEdit(std::make_unique<QDateEdit>())
    , m_yearLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Year")))
    , m_yearEdit(std::make_unique<QSpinBox>())
{
    setProperty("panel", true);
    setAttribute(Qt::WA_StyledBackground, true);
    setLayout(m_layout.get());

    m_playButton->setProperty("role", QStringLiteral("play"));
    m_playButton->setCursor(Qt::PointingHandCursor);
    m_playButton->setFocusPolicy(Qt::NoFocus);
    m_playButton->setToolTip(tr("Start or pause the simulation (Space)"));

    m_slider->setRange(1, 365);
    m_slider->setFocusPolicy(Qt::NoFocus);
    m_slider->setCursor(Qt::PointingHandCursor);
    m_slider->setToolTip(tr("Day of the year (Left/Right arrow keys)"));

    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setDisplayFormat(QStringLiteral("dd. MMMM"));
    m_dateEdit->setDateRange(Formatting::dateForDay(1), Formatting::dateForDay(365));
    m_dateEdit->setToolTip(tr("Choose a day in the calendar"));

    m_layout->addWidget(m_playButton.get());
    m_layout->addWidget(m_slider.get(), 1);
    m_yearEdit->setRange(1900, 2999);
    m_yearEdit->setGroupSeparatorShown(false);
    m_yearEdit->setToolTip(tr("Simulated year. The playback continues with the next year after December 31st."));
    m_yearLabel->setBuddy(m_yearEdit.get());

    m_layout->addWidget(m_dateEdit.get());
    m_layout->addWidget(m_yearLabel.get());
    m_layout->addWidget(m_yearEdit.get());

    connect(m_playButton.get(), &QToolButton::clicked, this, &TimelineBar::playToggled);
    connect(m_slider.get(), &QSlider::valueChanged, this, &TimelineBar::dayRequested);
    connect(m_dateEdit.get(), &QDateEdit::dateChanged, this, &TimelineBar::handleDateChanged);
    connect(m_yearEdit.get(), &QSpinBox::valueChanged, this, &TimelineBar::yearRequested);
    setDay(1);
    setScale(1.0);
}

// Synchronizes slider and date field without feedback.
void TimelineBar::setDay(int day)
{
    const QSignalBlocker sliderBlocker(m_slider.get());
    const QSignalBlocker dateBlocker(m_dateEdit.get());
    m_slider->setValue(day);
    m_dateEdit->setDate(Formatting::dateForDay(day));
}

// Synchronizes the year field without feedback.
void TimelineBar::setYear(int year)
{
    const QSignalBlocker blocker(m_yearEdit.get());
    m_yearEdit->setValue(year);
}

// Remembers the state and updates the icon.
void TimelineBar::setPlaying(bool playing)
{
    m_playing = playing;
    updatePlayIcon();
}

// Scales the button and margins.
void TimelineBar::setScale(double scale)
{
    m_scale = scale;
    const int button = Theme::px(40, scale);
    m_playButton->setFixedSize(button, button);
    m_playButton->setIconSize(QSize(Theme::px(30, scale), Theme::px(30, scale)));
    m_layout->setContentsMargins(Theme::px(16, scale), Theme::px(8, scale), Theme::px(16, scale), Theme::px(8, scale));
    m_layout->setSpacing(Theme::px(16, scale));
    m_dateEdit->setMinimumWidth(Theme::px(170, scale));
    m_yearEdit->setMinimumWidth(Theme::px(90, scale));
    updatePlayIcon();
}

// Forwards a calendar selection as day of year.
void TimelineBar::handleDateChanged(const QDate &date)
{
    const int day = Formatting::dayForDate(date);
    {
        const QSignalBlocker blocker(m_slider.get());
        m_slider->setValue(day);
    }
    Q_EMIT dayRequested(day);
}

// Play image of the original while paused, pause image while playing.
void TimelineBar::updatePlayIcon()
{
    const QString image = m_playing ? QStringLiteral(":/images/pause.png") : QStringLiteral(":/images/play.png");
    m_playButton->setIcon(QIcon(UiHelpers::icon(image, Theme::px(30, m_scale), devicePixelRatioF())));
    m_playButton->setToolTip(m_playing ? tr("Pause the simulation (Space)") : tr("Start the simulation (Space)"));
}

} // namespace NEnergy
