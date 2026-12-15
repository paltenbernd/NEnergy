// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SettingsPage.h"

#include "Formatting.h"

#include <QCoreApplication>
#include <QHeaderView>
#include <QIcon>
#include <QKeyEvent>

#include <array>
#include <cmath>

namespace NEnergy {

namespace {

// Number of decimals shown for a parameter.
int decimalsFor(const ConfigField &field)
{
    if (field.key == ConfigKey::FeedInTariff) {
        return 4;
    }
    if (field.isPrice) {
        return 3;
    }
    if (field.isPercent) {
        return 1;
    }
    return 2;
}

// Value as shown in the editor (percent values are multiplied by 100).
double displayValue(const ConfigField &field, double value)
{
    return field.isPercent ? value * 100.0 : value;
}

// Translated title of a parameter group.
QString groupTitle(ConfigGroup group)
{
    switch (group) {
    case ConfigGroup::EnergyGeneration: return SettingsPage::tr("Energy Generation");
    case ConfigGroup::EnergyConsumption: return SettingsPage::tr("Energy Consumption");
    case ConfigGroup::GridPrice: return SettingsPage::tr("Neighbourhood Price");
    }
    return QString();
}

// Value with the unit of the parameter as shown in the editor (e.g. "80.0 %").
QString valueWithUnit(const ConfigField &field, double value)
{
    const QString number = Formatting::number(displayValue(field, value), decimalsFor(field));
    return field.unit.isEmpty() ? number : number + QStringLiteral(" ") + field.unit;
}

// Rich-text tooltip of a parameter: name, explanation, default value and
// range. Rich text is wrapped by Qt, so long explanations stay readable.
QString fieldToolTip(const ConfigField &field)
{
    const QString label = QCoreApplication::translate("ConfigField", field.label.toUtf8().constData());
    const QString description = QCoreApplication::translate("ConfigField", field.tooltip.toUtf8().constData());
    const SimulationConfig defaults = SimulationConfig::defaults();
    return QStringLiteral("<p><b>%1</b></p><p>%2</p><p>%3<br/>%4</p>")
        .arg(label.toHtmlEscaped(), description.toHtmlEscaped(),
             SettingsPage::tr("Default: %1").arg(valueWithUnit(field, defaults.value(field.key)).toHtmlEscaped()),
             SettingsPage::tr("Range: %1 to %2")
                 .arg(valueWithUnit(field, field.minimum).toHtmlEscaped(),
                      valueWithUnit(field, field.maximum).toHtmlEscaped()));
}

// Rich-text tooltip of a parameter group with the formula it controls.
QString groupToolTip(ConfigGroup group)
{
    QString title;
    QString text;
    QString formula;
    switch (group) {
    case ConfigGroup::EnergyGeneration:
        title = SettingsPage::tr("Energy Generation");
        text = SettingsPage::tr("Daily solar generation of every house with solar panels. The solar irradiation "
                                "and the temperature come from the weather data of the simulated day.");
        formula = SettingsPage::tr("Generation = irradiation / 100 \u00d7 3 \u00d7 peak power of the house "
                                   "\u00d7 performance ratio \u00d7 temperature factor \u00d7 yield factor<br/>"
                                   "Temperature factor = 1 \u2212 max(0, temperature \u2212 reference "
                                   "temperature) \u00d7 temperature coefficient, but at least 0.85<br/>Yield "
                                   "factor = percentage for roof tilt and orientation of the house (south, "
                                   "30\u00b0 = 100 %)");
        break;
    case ConfigGroup::EnergyConsumption:
        title = SettingsPage::tr("Energy Consumption");
        text = SettingsPage::tr("Daily electricity consumption of every house, depending on its inhabitants, "
                                "electric vehicles and heat pump as well as on the temperature of the day.");
        formula = SettingsPage::tr("Consumption = persons \u00d7 consumption per person + EVs \u00d7 EV "
                                   "consumption \u00d7 (1 + max(0, EV cold threshold \u2212 temperature) "
                                   "\u00d7 EV cold increase) + max(0, heat pump threshold \u2212 temperature) "
                                   "\u00d7 heat pump base per degree (only with a heat pump)");
        break;
    case ConfigGroup::GridPrice:
        title = SettingsPage::tr("Neighbourhood Price");
        text = SettingsPage::tr("Dynamic price of the neighbourhood grid, the same for all houses. A surplus "
                                "lowers the price, a shortage raises it. Surplus solar energy that the "
                                "neighbourhood does not buy is fed into the public grid and paid with the EEG "
                                "feed-in tariff. Savings are compared with the provider price.");
        formula = SettingsPage::tr("Seller price = base grid price \u00d7 (1 \u2212 price sensitivity \u00d7 "
                                   "net flow / consumption), limited to min and max grid price<br/>Buyer price = "
                                   "seller price + grid fee<br/>Gains = energy sold in the neighbourhood \u00d7 "
                                   "seller price + energy fed into the public grid \u00d7 feed-in tariff");
        break;
    }
    return QStringLiteral("<p><b>%1</b></p><p>%2</p><p><i>%3</i></p>").arg(title, text, formula);
}

} // namespace

// Creates the three tabs and the footer buttons.
SettingsPage::SettingsPage()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_footerLayout(std::make_unique<QHBoxLayout>())
    , m_title(std::make_unique<QLabel>(tr("Advanced Settings")))
    , m_tabs(std::make_unique<QTabWidget>())
    , m_calculationPage(std::make_unique<QWidget>())
    , m_calculationLayout(std::make_unique<QHBoxLayout>())
    , m_houseModel(std::make_unique<HouseTableModel>())
    , m_houseDelegate(std::make_unique<HouseTableDelegate>())
    , m_housesPage(std::make_unique<QWidget>())
    , m_housesLayout(std::make_unique<QVBoxLayout>())
    , m_housesHint(std::make_unique<QLabel>(
          tr("Equipment, solar system and prices of the houses. Leave peak power or a price empty to use the "
             "default of the calculation settings. Roof tilt and orientation determine the yield factor that "
             "scales the generation. Energy sold to the neighbourhood is always paid with the global neighbourhood "
             "price. Whether a house takes part in the grid is chosen by clicking it on the map.")))
    , m_houseView(std::make_unique<QTableView>())
    , m_notificationsPage(std::make_unique<QWidget>())
    , m_notificationsLayout(std::make_unique<QVBoxLayout>())
    , m_notificationsForm(std::make_unique<QFormLayout>())
    , m_notificationsIntro(std::make_unique<QLabel>(
          tr("NEnergy can inform you with desktop notifications about events of the simulation.")))
    , m_notificationsEnabled(std::make_unique<QCheckBox>(tr("Show desktop notifications")))
    , m_notifySimulationFinished(std::make_unique<QCheckBox>(tr("When the simulated year is finished")))
    , m_notifyPriceThreshold(std::make_unique<QCheckBox>(tr("When the buyer grid price crosses a threshold")))
    , m_priceThreshold(std::make_unique<QDoubleSpinBox>())
    , m_notifyNetFlowFlip(std::make_unique<QCheckBox>(tr("When the neighborhood switches between surplus and deficit")))
    , m_notifySettingsChanged(std::make_unique<QCheckBox>(tr("When settings are saved or reset")))
    , m_serviceStatus(std::make_unique<QLabel>())
    , m_testButton(std::make_unique<QPushButton>(tr("Send test notification")))
    , m_resetButton(std::make_unique<QPushButton>(tr("Reset to defaults")))
    , m_cancelButton(std::make_unique<QPushButton>(tr("Cancel")))
    , m_loadButton(std::make_unique<QPushButton>(QIcon::fromTheme(QStringLiteral("document-open")), tr("Load…")))
    , m_saveButton(std::make_unique<QPushButton>(QIcon::fromTheme(QStringLiteral("document-save")), tr("Save…")))
    , m_applyButton(std::make_unique<QPushButton>(tr("Apply")))
{
    setLayout(m_layout.get());
    m_layout->setContentsMargins(24, 18, 24, 18);
    QFont titleFont = m_title->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.5);
    titleFont.setBold(true);
    m_title->setFont(titleFont);
    m_layout->addWidget(m_title.get());
    m_layout->addWidget(m_tabs.get(), 1);

    // --- Calculation tab -----------------------------------------------------
    m_calculationPage->setLayout(m_calculationLayout.get());
    const std::array<ConfigGroup, 3> groups = {ConfigGroup::EnergyGeneration, ConfigGroup::EnergyConsumption,
                                               ConfigGroup::GridPrice};
    for (const ConfigGroup group : groups) {
        m_groups.push_back(std::make_unique<QGroupBox>(groupTitle(group)));
        m_groups.back()->setToolTip(groupToolTip(group));
        m_groupLayouts.push_back(std::make_unique<QFormLayout>());
        m_groups.back()->setLayout(m_groupLayouts.back().get());
        m_groupLayouts.back()->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        m_calculationLayout->addWidget(m_groups.back().get(), 0, Qt::AlignTop);
    }
    for (const ConfigField &field : SimulationConfig::fields()) {
        const std::size_t groupIndex = static_cast<std::size_t>(field.group);
        const QString label = QCoreApplication::translate("ConfigField", field.label.toUtf8().constData());
        const QString tooltip = fieldToolTip(field);
        m_fieldLabels.push_back(std::make_unique<QLabel>(label));
        m_fieldLabels.back()->setToolTip(tooltip);
        m_editors.push_back(createEditor(field));
        m_editors.back()->setToolTip(tooltip);
        m_fieldLabels.back()->setBuddy(m_editors.back().get());
        m_groupLayouts[groupIndex]->addRow(m_fieldLabels.back().get(), m_editors.back().get());
        if (field.key == ConfigKey::AverageProviderPrice || field.key == ConfigKey::FeedInTariff
            || field.key == ConfigKey::InstalledPowerKwp) {
            connect(m_editors.back().get(), &QDoubleSpinBox::valueChanged, this,
                    &SettingsPage::updateDefaultProviderPrice);
        }
    }
    m_tabs->addTab(m_calculationPage.get(), tr("Calculation Settings"));
    m_tabs->setTabToolTip(CalculationTab,
                          tr("Parameters of the energy and price calculation. Hover over a group or a field for "
                             "an explanation."));

    // --- Houses tab ----------------------------------------------------------
    m_housesPage->setLayout(m_housesLayout.get());
    m_housesHint->setWordWrap(true);
    m_houseView->setModel(m_houseModel.get());
    m_houseView->setItemDelegate(m_houseDelegate.get());
    m_houseView->verticalHeader()->hide();
    m_houseView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_houseView->horizontalHeader()->setSectionResizeMode(HouseTableModel::ProviderPriceColumn,
                                                          QHeaderView::ResizeToContents);
    m_houseView->horizontalHeader()->setSectionResizeMode(HouseTableModel::PeakPowerColumn,
                                                          QHeaderView::ResizeToContents);
    m_houseView->horizontalHeader()->setSectionResizeMode(HouseTableModel::OrientationColumn,
                                                          QHeaderView::ResizeToContents);
    m_houseView->horizontalHeader()->setSectionResizeMode(HouseTableModel::FeedInTariffColumn,
                                                          QHeaderView::ResizeToContents);
    m_houseView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_houseView->setEditTriggers(QAbstractItemView::AllEditTriggers);
    m_houseView->setAlternatingRowColors(true);
    m_housesLayout->addWidget(m_housesHint.get());
    m_housesLayout->addWidget(m_houseView.get(), 1);
    m_tabs->addTab(m_housesPage.get(), tr("House Settings"));
    m_tabs->setTabToolTip(HousesTab, tr("Equipment and individual prices of the houses."));

    // --- Notifications tab ---------------------------------------------------
    m_notificationsPage->setLayout(m_notificationsLayout.get());
    m_notificationsIntro->setWordWrap(true);
    m_priceThreshold->setDecimals(2);
    m_priceThreshold->setRange(0.0, 10.0);
    m_priceThreshold->setSingleStep(0.01);
    m_priceThreshold->setSuffix(QStringLiteral(" €/kWh"));
    m_priceThreshold->setToolTip(tr("A notification is sent when the buyer price rises above or falls below this value."));
    m_serviceStatus->setWordWrap(true);
    m_notificationsLayout->addWidget(m_notificationsIntro.get());
    m_notificationsLayout->addWidget(m_notificationsEnabled.get());
    m_notificationsForm->addRow(m_notifySimulationFinished.get());
    m_notificationsForm->addRow(m_notifyPriceThreshold.get());
    m_notificationsForm->addRow(tr("Price threshold:"), m_priceThreshold.get());
    m_notificationsForm->addRow(m_notifyNetFlowFlip.get());
    m_notificationsForm->addRow(m_notifySettingsChanged.get());
    m_notificationsForm->setContentsMargins(24, 4, 0, 4);
    m_notificationsForm->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    m_priceThreshold->setMinimumWidth(160);
    m_notificationsLayout->addLayout(m_notificationsForm.get());
    m_notificationsLayout->addWidget(m_serviceStatus.get());
    m_notificationsLayout->addWidget(m_testButton.get(), 0, Qt::AlignLeft);
    m_notificationsLayout->addStretch(1);
    m_tabs->addTab(m_notificationsPage.get(), tr("Notifications"));
    m_tabs->setTabToolTip(NotificationsTab, tr("Which desktop notifications NEnergy sends."));

    // --- Footer ------------------------------------------------------------------
    m_footerLayout->addWidget(m_resetButton.get());
    m_footerLayout->addWidget(m_loadButton.get());
    m_footerLayout->addWidget(m_saveButton.get());
    m_footerLayout->addStretch(1);
    m_footerLayout->addWidget(m_cancelButton.get());
    m_footerLayout->addWidget(m_applyButton.get());
    m_applyButton->setDefault(true);
    m_resetButton->setToolTip(tr("Restore the default calculation parameters and house equipment"));
    m_loadButton->setToolTip(tr("Load the settings from a settings file (JSON) and apply them (Ctrl+O)"));
    m_saveButton->setToolTip(tr("Apply the changes and save all settings to a settings file (JSON) (Ctrl+S)"));
    m_applyButton->setToolTip(tr("Apply all changes and recalculate the simulation"));
    m_cancelButton->setToolTip(tr("Discard the changes and return to the simulation (Escape)"));
    m_layout->addLayout(m_footerLayout.get());

    connect(m_applyButton.get(), &QPushButton::clicked, this, &SettingsPage::applyRequested);
    connect(m_loadButton.get(), &QPushButton::clicked, this, &SettingsPage::loadRequested);
    connect(m_saveButton.get(), &QPushButton::clicked, this, &SettingsPage::saveRequested);
    connect(m_cancelButton.get(), &QPushButton::clicked, this, &SettingsPage::cancelRequested);
    connect(m_resetButton.get(), &QPushButton::clicked, this, &SettingsPage::resetRequested);
    connect(m_testButton.get(), &QPushButton::clicked, this, &SettingsPage::testNotificationRequested);
    connect(m_notificationsEnabled.get(), &QCheckBox::toggled, this, &SettingsPage::updateNotificationControls);
    connect(m_notifyPriceThreshold.get(), &QCheckBox::toggled, this, &SettingsPage::updateNotificationControls);
}

// Loads all editors.
void SettingsPage::setValues(const SimulationConfig &config, const HouseList &houses,
                             const NotificationSettings &notifications)
{
    setSimulationValues(config, houses);
    m_notificationsEnabled->setChecked(notifications.enabled);
    m_notifySimulationFinished->setChecked(notifications.simulationFinished);
    m_notifyPriceThreshold->setChecked(notifications.priceThreshold);
    m_priceThreshold->setValue(notifications.priceThresholdValue);
    m_notifyNetFlowFlip->setChecked(notifications.netFlowFlip);
    m_notifySettingsChanged->setChecked(notifications.settingsChanged);
    updateNotificationControls();
}

// Loads parameters and houses; remembers the displayed values so that
// untouched fields keep their exact (unrounded) values.
void SettingsPage::setSimulationValues(const SimulationConfig &config, const HouseList &houses)
{
    m_loadedConfig = config;
    m_loadedEditorValues.clear();
    const std::vector<ConfigField> &fields = SimulationConfig::fields();
    for (std::size_t index = 0; index < fields.size(); ++index) {
        m_editors[index]->setValue(displayValue(fields[index], config.value(fields[index].key)));
        m_loadedEditorValues.push_back(m_editors[index]->value());
    }
    m_houseModel->setHouses(houses);
    m_houseModel->setDefaultProviderPrice(config.averageProviderPrice);
    m_houseModel->setDefaultFeedInTariff(config.feedInTariff);
    m_houseModel->setDefaultPeakPower(config.installedPowerKwp);
}

// Reads the editors; only changed fields replace the loaded values.
SimulationConfig SettingsPage::config() const
{
    SimulationConfig result = m_loadedConfig;
    const std::vector<ConfigField> &fields = SimulationConfig::fields();
    for (std::size_t index = 0; index < fields.size(); ++index) {
        const double shown = m_editors[index]->value();
        if (index < m_loadedEditorValues.size() && std::abs(shown - m_loadedEditorValues[index]) < 1e-12) {
            continue;
        }
        result.setValue(fields[index].key, fields[index].isPercent ? shown / 100.0 : shown);
    }
    return result;
}

// Returns the edited houses.
HouseList SettingsPage::houses() const
{
    return m_houseModel->houses();
}

// Reads the notification editors.
NotificationSettings SettingsPage::notificationSettings() const
{
    NotificationSettings settings;
    settings.enabled = m_notificationsEnabled->isChecked();
    settings.simulationFinished = m_notifySimulationFinished->isChecked();
    settings.priceThreshold = m_notifyPriceThreshold->isChecked();
    settings.priceThresholdValue = m_priceThreshold->value();
    settings.netFlowFlip = m_notifyNetFlowFlip->isChecked();
    settings.settingsChanged = m_notifySettingsChanged->isChecked();
    return settings;
}

// Explains where notifications go.
void SettingsPage::setNotificationServiceAvailable(bool available)
{
    m_serviceStatus->setText(available
                                 ? tr("Notifications are shown by the desktop. Their appearance can be configured "
                                      "in the notification settings of your desktop environment.")
                                 : tr("No desktop notification service was found. Messages are shown in the "
                                      "status bar of the window instead."));
}

// Switches to a tab.
void SettingsPage::showTab(Tab tab)
{
    m_tabs->setCurrentIndex(static_cast<int>(tab));
}

// Escape closes the page without saving.
void SettingsPage::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        Q_EMIT cancelRequested();
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

// Detail options follow the master switch; the threshold follows its option.
void SettingsPage::updateNotificationControls()
{
    const bool enabled = m_notificationsEnabled->isChecked();
    m_notifySimulationFinished->setEnabled(enabled);
    m_notifyPriceThreshold->setEnabled(enabled);
    m_priceThreshold->setEnabled(enabled && m_notifyPriceThreshold->isChecked());
    m_notifyNetFlowFlip->setEnabled(enabled);
    m_notifySettingsChanged->setEnabled(enabled);
}

// Shows the (possibly edited) global provider price and feed-in tariff as
// defaults in the house table.
void SettingsPage::updateDefaultProviderPrice()
{
    const SimulationConfig edited = config();
    m_houseModel->setDefaultProviderPrice(edited.averageProviderPrice);
    m_houseModel->setDefaultFeedInTariff(edited.feedInTariff);
    m_houseModel->setDefaultPeakPower(edited.installedPowerKwp);
}

// Spin box with range, step, decimals and unit of the parameter.
std::unique_ptr<QDoubleSpinBox> SettingsPage::createEditor(const ConfigField &field) const
{
    std::unique_ptr<QDoubleSpinBox> editor = std::make_unique<QDoubleSpinBox>();
    editor->setDecimals(decimalsFor(field));
    editor->setRange(displayValue(field, field.minimum), displayValue(field, field.maximum));
    editor->setSingleStep(field.step);
    if (!field.unit.isEmpty()) {
        editor->setSuffix(QStringLiteral(" ") + field.unit);
    }
    editor->setAccelerated(true);
    editor->setMinimumWidth(130);
    return editor;
}

} // namespace NEnergy
