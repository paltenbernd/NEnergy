// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "ToggleSwitch.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include <memory>

namespace NEnergy {

// Top bar of the dashboard: title, animation switches, "Opt all in/out",
// weather of the current day, information and settings buttons.
class HeaderPanel : public QFrame
{
    Q_OBJECT

public:
    // Builds the header.
    HeaderPanel();

    // Shows the average temperature and solar irradiation of the day.
    void setWeather(double temperature, double irradiation, bool valid);

    // Sets the season switch without emitting a signal.
    void setSeasonAnimations(bool enabled);

    // Sets the energy switch without emitting a signal.
    void setEnergyAnimations(bool enabled);

    // Adapts icon and switch sizes to the zoom factor.
    void setScale(double scale);

Q_SIGNALS:
    // The user toggled the season animation switch.
    void seasonAnimationsToggled(bool enabled);

    // The user toggled the energy animation switch.
    void energyAnimationsToggled(bool enabled);

    // "Opt all in" was clicked.
    void optAllInClicked();

    // "Opt all out" was clicked.
    void optAllOutClicked();

    // The information button was clicked.
    void infoClicked();

    // The settings button was clicked.
    void settingsClicked();

private:
    std::unique_ptr<QHBoxLayout> m_layout;
    std::unique_ptr<QVBoxLayout> m_titleLayout;
    std::unique_ptr<QLabel> m_title;
    std::unique_ptr<QLabel> m_description;
    std::unique_ptr<QFrame> m_dividerAnimations;
    std::unique_ptr<QGridLayout> m_animationLayout;
    std::unique_ptr<QLabel> m_animationsLabel;
    std::unique_ptr<QLabel> m_seasonLabel;
    std::unique_ptr<ToggleSwitch> m_seasonSwitch;
    std::unique_ptr<QLabel> m_energyLabel;
    std::unique_ptr<ToggleSwitch> m_energySwitch;
    std::unique_ptr<QFrame> m_dividerButtons;
    std::unique_ptr<QPushButton> m_optInButton;
    std::unique_ptr<QPushButton> m_optOutButton;
    std::unique_ptr<QFrame> m_dividerWeather;
    std::unique_ptr<QGridLayout> m_weatherLayout;
    std::unique_ptr<QLabel> m_temperatureTitle;
    std::unique_ptr<QLabel> m_temperatureAvg;
    std::unique_ptr<QLabel> m_temperatureValue;
    std::unique_ptr<QLabel> m_temperatureUnit;
    std::unique_ptr<QLabel> m_irradiationTitle;
    std::unique_ptr<QLabel> m_irradiationAvg;
    std::unique_ptr<QLabel> m_irradiationValue;
    std::unique_ptr<QLabel> m_irradiationUnit;
    std::unique_ptr<QToolButton> m_infoButton;
    std::unique_ptr<QToolButton> m_settingsButton;
};

} // namespace NEnergy
