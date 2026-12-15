// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "AboutPage.h"
#include "AbstractNotifier.h"
#include "AppSettings.h"
#include "DashboardWidget.h"
#include "EnergyModel.h"
#include "IntroPage.h"
#include "NotificationCenter.h"
#include "SettingsDocument.h"
#include "SettingsPage.h"
#include "SimulationClock.h"
#include "ZoomController.h"
#include "ZoomableScrollArea.h"

#include <QAction>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QMenu>
#include <QStackedWidget>

#include <memory>

namespace NEnergy {

// The one and only window of NEnergy. Settings, introduction and "About"
// are pages of a stacked widget, so the application never opens a second
// window; closing the window quits the application. The settings of the
// simulation come from settings files (JSON): at start-up a file dialog asks
// for one (cancel = default settings); leaving the application offers to save
// them.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Creates the window for the given settings, model and notifier.
    MainWindow(std::unique_ptr<AppSettings> settings, std::unique_ptr<EnergyModel> model,
               std::shared_ptr<AbstractNotifier> notifier);

    // Stops the playback before the members are destroyed.
    ~MainWindow() override;

    // Shows a message in the status bar.
    void showStatusMessage(const QString &message, int timeoutMs = 6000);

public Q_SLOTS:
    // Brings the window to the front (another start was attempted).
    void activateFromOtherInstance();

    // Start-up: asks for a settings file; without one the defaults apply.
    void loadSettingsAtStartup();

    // Asks for a settings file and loads it (unsaved changes are offered for
    // saving first).
    void loadSettingsFile();

    // Asks for a file name and saves the current settings; returns false if
    // the dialog was cancelled or the file could not be written.
    bool saveSettingsFile();

protected:
    // Saves window geometry, zoom and day before the application quits.
    void closeEvent(QCloseEvent *event) override;

private Q_SLOTS:
    // Shows the new simulation result.
    void handleResultChanged();

    // Shows another day and lets the notification center compare it.
    void handleDayChanged(int day);

    // Updates button, action text and icon of play/pause.
    void handlePlayingChanged(bool playing);

    // Shows a new simulated year.
    void handleYearChanged(int year);

    // Sends the "simulation finished" notification for the completed year.
    void handleYearCompleted(int completedYear);

    // Toggles the grid participation of a clicked house.
    void handleHouseClicked(const QString &houseId);

    // Adds all houses to the grid.
    void optAllIn();

    // Removes all houses from the grid.
    void optAllOut();

    // Applies a new zoom factor.
    void applyZoom(double factor);

    // Switches the season animations.
    void setSeasonAnimations(bool enabled);

    // Switches the energy flow animation.
    void setEnergyAnimations(bool enabled);

    // Switches between full screen and normal window mode.
    void setFullScreen(bool fullScreen);

    // Opens the settings page on the calculation tab.
    void openSettings();

    // Opens the settings page on the notifications tab.
    void openNotificationSettings();

    // Applies the edited settings and returns to the dashboard.
    void applySettings();

    // Settings page "Save…": applies the edits, then saves a settings file.
    void saveFromSettingsPage();

    // Web version: the user answered a question shown with askInPage().
    void pageQuestionFinished(int result);

    // Fills the settings page with default values.
    void resetSettings();

    // Returns from a page to the dashboard.
    void showDashboard();

    // Shows the introduction page.
    void showIntroduction();

    // Shows the "About" page.
    void showAbout();

    // Shows a notification text in the status bar (fallback).
    void showNotificationFallback(const QString &title, const QString &body);

    // Shows a database error in the status bar.
    void showModelError(const QString &message);

private:
    // The pages of the stacked widget.
    enum Page {
        DashboardPage,
        SettingsPageIndex,
        IntroPageIndex,
        AboutPageIndex
    };

    // Creates the actions with their shortcuts.
    void createActions();

    // Creates the menus.
    void createMenus();

    // Connects model, clock, zoom, notifications and pages.
    void connectSignals();

    // Switches the visible page and enables the dashboard actions.
    void showPage(Page page);

    // Creates a checkable action.
    static std::unique_ptr<QAction> checkableAction(const QString &text);

    // Builds the notification state of a day.
    DayState dayState(int day) const;

    // Applies the values of the settings page to model and notifications.
    void applySettingsPage();

    // Collects the current settings (parameters, houses, notifications, year).
    SettingsDocument currentDocument() const;

    // Returns whether the settings differ from the last loaded or saved state.
    bool settingsModified() const;

    // Questions shown inside the page of the web version.
    enum class PendingQuestion { None, LoadAtStartup, DiscardAndLoad };

    // Reads and applies a settings file; shows a message on failure.
    bool loadFrom(const QString &fileName);

    // Applies the content of a settings file; shows a message on failure.
    bool loadContent(const QString &fileName, const QByteArray &content);

    // Shows a warning (modal on the desktop, non-blocking in the browser).
    void showWarning(const QString &title, const QString &text);

    // Web version: asks a question without blocking (no exec() in the browser).
    void askInPage(PendingQuestion question);

    // Web version: opens the file dialog of the browser.
    void openFileInBrowser();

    // Web version: receives the file chosen in the browser.
    void fileContentReady(const QString &fileName, const QByteArray &content);

    // Writes the current settings to a file; shows a message on failure.
    bool saveTo(const QString &fileName);

    // Makes the given settings the current ones.
    void applyDocument(const SettingsDocument &document);

    // Offers to save the settings. With onlyIfModified the question is only
    // asked for unsaved changes. Returns false if the user cancelled.
    bool offerToSave(const QString &question, bool onlyIfModified);

    // Suggested file name for the file dialogs.
    QString suggestedFileName() const;

    // Start location of the open dialog (existing file or folder).
    QString openLocation() const;

    // File name filter of the file dialogs.
    static QString fileFilter();

    // Updates the window title (file name) and the modified marker.
    void updateWindowState();

    // Data and controllers.
    std::unique_ptr<AppSettings> m_settings;
    std::unique_ptr<EnergyModel> m_model;
    std::unique_ptr<SimulationClock> m_clock;
    std::unique_ptr<ZoomController> m_zoom;
    std::unique_ptr<NotificationCenter> m_notifications;

    // Pages.
    std::unique_ptr<QStackedWidget> m_stack;
    std::unique_ptr<ZoomableScrollArea> m_scrollArea;
    std::unique_ptr<DashboardWidget> m_dashboard;
    std::unique_ptr<SettingsPage> m_settingsPage;
    std::unique_ptr<IntroPage> m_introPage;
    std::unique_ptr<AboutPage> m_aboutPage;
    std::unique_ptr<QLabel> m_zoomLabel;

    // Menus.
    std::unique_ptr<QMenu> m_fileMenu;
    std::unique_ptr<QMenu> m_viewMenu;
    std::unique_ptr<QMenu> m_simulationMenu;
    std::unique_ptr<QMenu> m_settingsMenu;
    std::unique_ptr<QMenu> m_helpMenu;

    // Actions.
    std::unique_ptr<QAction> m_loadAction;
    std::unique_ptr<QAction> m_saveAction;
    std::unique_ptr<QAction> m_quitAction;
    std::unique_ptr<QAction> m_zoomInAction;
    std::unique_ptr<QAction> m_zoomOutAction;
    std::unique_ptr<QAction> m_zoomResetAction;
    std::unique_ptr<QAction> m_seasonAction;
    std::unique_ptr<QAction> m_energyAction;
    std::unique_ptr<QAction> m_fullScreenAction;
    std::unique_ptr<QAction> m_playAction;
    std::unique_ptr<QAction> m_previousDayAction;
    std::unique_ptr<QAction> m_nextDayAction;
    std::unique_ptr<QAction> m_optInAction;
    std::unique_ptr<QAction> m_optOutAction;
    std::unique_ptr<QAction> m_configureAction;
    std::unique_ptr<QAction> m_notificationsAction;
    std::unique_ptr<QAction> m_introAction;
    std::unique_ptr<QAction> m_aboutAction;

    // Settings file shown in the title and the state it was loaded or saved
    // with (default settings until a file is used).
    QString m_settingsFile;
    SettingsDocument m_savedDocument;

    // Non-blocking dialogs of the web version.
    std::unique_ptr<QMessageBox> m_questionBox;
    std::unique_ptr<QMessageBox> m_messageBox;
    PendingQuestion m_pendingQuestion = PendingQuestion::None;
    bool m_fileOpenedAtStartup = false;
};

} // namespace NEnergy
