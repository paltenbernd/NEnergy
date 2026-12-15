// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "HeaderPanel.h"

#include "Formatting.h"
#include "Theme.h"
#include "UiHelpers.h"

#include <QFontMetrics>
#include <QIcon>

#include <algorithm>

namespace NEnergy {

// Creates all child widgets and wires the buttons to the public signals.
HeaderPanel::HeaderPanel()
    : m_layout(std::make_unique<QHBoxLayout>())
    , m_titleLayout(std::make_unique<QVBoxLayout>())
    , m_title(UiHelpers::label(QStringLiteral("headerTitle"), tr("NEIGHBORHOOD ENERGY GRID SIMULATION")))
    , m_description(UiHelpers::label(QStringLiteral("headerDescription"), tr("Monitoring and simulation dashboard")))
    , m_dividerAnimations(UiHelpers::divider(Qt::Vertical))
    , m_animationLayout(std::make_unique<QGridLayout>())
    , m_animationsLabel(UiHelpers::label(QStringLiteral("sectionLabel"), tr("Animations")))
    , m_seasonLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Season")))
    , m_seasonSwitch(std::make_unique<ToggleSwitch>())
    , m_energyLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Energy")))
    , m_energySwitch(std::make_unique<ToggleSwitch>())
    , m_dividerButtons(UiHelpers::divider(Qt::Vertical))
    , m_optInButton(std::make_unique<QPushButton>(tr("Opt all in")))
    , m_optOutButton(std::make_unique<QPushButton>(tr("Opt all out")))
    , m_dividerWeather(UiHelpers::divider(Qt::Vertical))
    , m_weatherLayout(std::make_unique<QGridLayout>())
    , m_temperatureTitle(UiHelpers::label(QStringLiteral("sectionLabel"), tr("Temperature")))
    , m_temperatureAvg(UiHelpers::label(QStringLiteral("smallLabel"), tr("avg")))
    , m_temperatureValue(UiHelpers::label(QStringLiteral("valueNeutral"), QStringLiteral("-.--")))
    , m_temperatureUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("°C")))
    , m_irradiationTitle(UiHelpers::label(QStringLiteral("sectionLabel"), tr("Solar irradiation")))
    , m_irradiationAvg(UiHelpers::label(QStringLiteral("smallLabel"), tr("avg")))
    , m_irradiationValue(UiHelpers::label(QStringLiteral("valueNeutral"), QStringLiteral("-.--")))
    , m_irradiationUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("W/m²")))
    , m_infoButton(std::make_unique<QToolButton>())
    , m_settingsButton(std::make_unique<QToolButton>())
{
    setProperty("panel", true);
    setAttribute(Qt::WA_StyledBackground, true);
    setLayout(m_layout.get());

    m_titleLayout->setSpacing(2);
    m_titleLayout->addStretch(1);
    m_titleLayout->addWidget(m_title.get());
    m_titleLayout->addWidget(m_description.get());
    m_titleLayout->addStretch(1);
    m_layout->addLayout(m_titleLayout.get());
    m_layout->addWidget(m_dividerAnimations.get());

    m_animationLayout->addWidget(m_animationsLabel.get(), 0, 0, 1, 2);
    m_animationLayout->addWidget(m_seasonLabel.get(), 1, 0);
    m_animationLayout->addWidget(m_seasonSwitch.get(), 1, 1);
    m_animationLayout->addWidget(m_energyLabel.get(), 2, 0);
    m_animationLayout->addWidget(m_energySwitch.get(), 2, 1);
    m_animationLayout->setVerticalSpacing(2);
    m_layout->addLayout(m_animationLayout.get());
    m_layout->addWidget(m_dividerButtons.get());

    m_optInButton->setProperty("role", QStringLiteral("action"));
    m_optOutButton->setProperty("role", QStringLiteral("action"));
    m_optInButton->setToolTip(tr("Add all houses to the neighborhood grid"));
    m_optOutButton->setToolTip(tr("Remove all houses from the neighborhood grid"));
    m_optInButton->setCursor(Qt::PointingHandCursor);
    m_optOutButton->setCursor(Qt::PointingHandCursor);
    m_optInButton->setFocusPolicy(Qt::TabFocus);
    m_optOutButton->setFocusPolicy(Qt::TabFocus);
    m_layout->addWidget(m_optInButton.get());
    m_layout->addWidget(m_optOutButton.get());
    m_layout->addWidget(m_dividerWeather.get());

    m_weatherLayout->addWidget(m_temperatureTitle.get(), 0, 0, 1, 3);
    m_weatherLayout->addWidget(m_temperatureAvg.get(), 1, 0);
    m_weatherLayout->addWidget(m_temperatureValue.get(), 1, 1, Qt::AlignRight);
    m_weatherLayout->addWidget(m_temperatureUnit.get(), 1, 2);
    m_weatherLayout->addWidget(m_irradiationTitle.get(), 0, 4, 1, 3);
    m_weatherLayout->addWidget(m_irradiationAvg.get(), 1, 4);
    m_weatherLayout->addWidget(m_irradiationValue.get(), 1, 5, Qt::AlignRight);
    m_weatherLayout->addWidget(m_irradiationUnit.get(), 1, 6);
    m_weatherLayout->setColumnMinimumWidth(3, 18);
    m_weatherLayout->setVerticalSpacing(0);
    m_layout->addLayout(m_weatherLayout.get());
    m_layout->addStretch(1);

    m_infoButton->setText(QStringLiteral("i"));
    m_infoButton->setProperty("role", QStringLiteral("round"));
    m_infoButton->setToolTip(tr("About the simulation"));
    m_infoButton->setCursor(Qt::PointingHandCursor);
    m_infoButton->setFocusPolicy(Qt::TabFocus);
    m_settingsButton->setProperty("role", QStringLiteral("round"));
    m_settingsButton->setToolTip(tr("Advanced Settings"));
    m_settingsButton->setCursor(Qt::PointingHandCursor);
    m_settingsButton->setFocusPolicy(Qt::TabFocus);
    m_settingsButton->setIcon(QIcon(QStringLiteral(":/images/setting.png")));
    m_layout->addWidget(m_infoButton.get());
    m_layout->addWidget(m_settingsButton.get());

    m_seasonSwitch->setToolTip(tr("Seasonal background animations"));
    m_energySwitch->setToolTip(tr("Animated energy flow in the grid"));

    connect(m_seasonSwitch.get(), &ToggleSwitch::toggled, this, &HeaderPanel::seasonAnimationsToggled);
    connect(m_energySwitch.get(), &ToggleSwitch::toggled, this, &HeaderPanel::energyAnimationsToggled);
    connect(m_optInButton.get(), &QPushButton::clicked, this, &HeaderPanel::optAllInClicked);
    connect(m_optOutButton.get(), &QPushButton::clicked, this, &HeaderPanel::optAllOutClicked);
    connect(m_infoButton.get(), &QToolButton::clicked, this, &HeaderPanel::infoClicked);
    connect(m_settingsButton.get(), &QToolButton::clicked, this, &HeaderPanel::settingsClicked);
    setScale(1.0);
}

// Values with two decimals like the original header, or placeholders.
void HeaderPanel::setWeather(double temperature, double irradiation, bool valid)
{
    m_temperatureValue->setText(valid ? Formatting::number(temperature, 2) : QStringLiteral("-.--"));
    m_irradiationValue->setText(valid ? Formatting::number(irradiation, 2) : QStringLiteral("-.--"));
}

// Updates the switch without feedback loop.
void HeaderPanel::setSeasonAnimations(bool enabled)
{
    const QSignalBlocker blocker(m_seasonSwitch.get());
    m_seasonSwitch->setChecked(enabled);
    m_seasonSwitch->update();
}

// Updates the switch without feedback loop.
void HeaderPanel::setEnergyAnimations(bool enabled)
{
    const QSignalBlocker blocker(m_energySwitch.get());
    m_energySwitch->setChecked(enabled);
    m_energySwitch->update();
}

// Scales margins, icons and fixed sizes.
void HeaderPanel::setScale(double scale)
{
    const int margin = Theme::px(14, scale);
    m_layout->setContentsMargins(Theme::px(20, scale), margin, margin, margin);
    m_layout->setSpacing(Theme::px(14, scale));
    // Long (e.g. German) titles wrap into two lines instead of widening the header.
    m_title->setWordWrap(true);
    m_title->setMaximumWidth(Theme::px(500, scale));
    m_title->ensurePolished();
    const int titleWidth = std::min(QFontMetrics(m_title->font()).horizontalAdvance(m_title->text()) + Theme::px(4, scale),
                                    Theme::px(500, scale));
    m_title->setMinimumWidth(titleWidth);
    m_title->setMinimumHeight(m_title->heightForWidth(titleWidth));
    m_animationLayout->setHorizontalSpacing(Theme::px(10, scale));
    m_weatherLayout->setHorizontalSpacing(Theme::px(6, scale));
    m_seasonSwitch->setScale(scale);
    m_energySwitch->setScale(scale);

    const qreal ratio = devicePixelRatioF();
    const int symbol = Theme::px(26, scale);
    m_optInButton->setIcon(QIcon(UiHelpers::houseSymbol(QColor(0x82, 0x82, 0x82), false, symbol, ratio)));
    m_optOutButton->setIcon(QIcon(UiHelpers::houseSymbol(QColor(0xd9, 0xd9, 0xd9), false, symbol, ratio)));
    m_optInButton->setIconSize(QSize(qRound(symbol * 74.0 / 64.0), symbol));
    m_optOutButton->setIconSize(QSize(qRound(symbol * 74.0 / 64.0), symbol));

    const int round = Theme::px(36, scale);
    m_infoButton->setFixedSize(round, round);
    m_settingsButton->setFixedSize(round, round);
    m_settingsButton->setIconSize(QSize(Theme::px(22, scale), Theme::px(22, scale)));
}

} // namespace NEnergy
