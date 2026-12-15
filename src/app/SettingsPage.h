// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "HouseTableDelegate.h"
#include "HouseTableModel.h"
#include "NotificationSettings.h"
#include "SimulationConfig.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>
#include <vector>

namespace NEnergy {

// "Advanced Settings" page inside the main window (no separate dialog
// window): calculation parameters, house equipment and notifications.
class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    // The tabs of the page.
    enum Tab {
        CalculationTab,
        HousesTab,
        NotificationsTab
    };

    // Builds the page.
    SettingsPage();

    // Fills the editors with the given values.
    void setValues(const SimulationConfig &config, const HouseList &houses,
                   const NotificationSettings &notifications);

    // Shows the calculation and house values without touching the
    // notification preferences (used by "Reset to defaults").
    void setSimulationValues(const SimulationConfig &config, const HouseList &houses);

    // Returns the edited calculation parameters.
    SimulationConfig config() const;

    // Returns the edited house equipment.
    HouseList houses() const;

    // Returns the edited notification preferences.
    NotificationSettings notificationSettings() const;

    // Shows whether the desktop notification service is reachable.
    void setNotificationServiceAvailable(bool available);

    // Activates a tab.
    void showTab(Tab tab);

Q_SIGNALS:
    // "Apply" was clicked.
    void applyRequested();

    // "Load…" was clicked: load a settings file.
    void loadRequested();

    // "Save…" was clicked: apply the changes and save a settings file.
    void saveRequested();

    // "Cancel" or Escape was used.
    void cancelRequested();

    // "Reset to defaults" was clicked.
    void resetRequested();

    // "Send test notification" was clicked.
    void testNotificationRequested();

protected:
    // Escape cancels the page.
    void keyPressEvent(QKeyEvent *event) override;

private Q_SLOTS:
    // Enables the detail options only while notifications are on.
    void updateNotificationControls();

    // Shows the edited global peak power, provider price and feed-in tariff
    // as defaults in the house table.
    void updateDefaultProviderPrice();

private:
    // Creates the editor of one calculation parameter.
    std::unique_ptr<QDoubleSpinBox> createEditor(const ConfigField &field) const;

    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QHBoxLayout> m_footerLayout;
    std::unique_ptr<QLabel> m_title;
    std::unique_ptr<QTabWidget> m_tabs;

    std::unique_ptr<QWidget> m_calculationPage;
    std::unique_ptr<QHBoxLayout> m_calculationLayout;
    std::vector<std::unique_ptr<QGroupBox>> m_groups;
    std::vector<std::unique_ptr<QFormLayout>> m_groupLayouts;
    std::vector<std::unique_ptr<QLabel>> m_fieldLabels;
    std::vector<std::unique_ptr<QDoubleSpinBox>> m_editors;

    std::unique_ptr<HouseTableModel> m_houseModel;
    std::unique_ptr<HouseTableDelegate> m_houseDelegate;
    std::unique_ptr<QWidget> m_housesPage;
    std::unique_ptr<QVBoxLayout> m_housesLayout;
    std::unique_ptr<QLabel> m_housesHint;
    std::unique_ptr<QTableView> m_houseView;

    std::unique_ptr<QWidget> m_notificationsPage;
    std::unique_ptr<QVBoxLayout> m_notificationsLayout;
    std::unique_ptr<QFormLayout> m_notificationsForm;
    std::unique_ptr<QLabel> m_notificationsIntro;
    std::unique_ptr<QCheckBox> m_notificationsEnabled;
    std::unique_ptr<QCheckBox> m_notifySimulationFinished;
    std::unique_ptr<QCheckBox> m_notifyPriceThreshold;
    std::unique_ptr<QDoubleSpinBox> m_priceThreshold;
    std::unique_ptr<QCheckBox> m_notifyNetFlowFlip;
    std::unique_ptr<QCheckBox> m_notifySettingsChanged;
    std::unique_ptr<QLabel> m_serviceStatus;
    std::unique_ptr<QPushButton> m_testButton;

    std::unique_ptr<QPushButton> m_resetButton;
    std::unique_ptr<QPushButton> m_cancelButton;
    std::unique_ptr<QPushButton> m_loadButton;
    std::unique_ptr<QPushButton> m_saveButton;
    std::unique_ptr<QPushButton> m_applyButton;

    SimulationConfig m_loadedConfig;
    std::vector<double> m_loadedEditorValues;
};

} // namespace NEnergy
