// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "MainWindow.h"

#include "AppInfo.h"
#include "Formatting.h"

#include "SettingsStorage.h"
#include "UiHelpers.h"
#include "WebPage.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDate>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QIcon>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardPaths>
#include <QStatusBar>

#include <functional>

namespace NEnergy {

// Builds controllers, pages, actions and menus with the default settings and
// restores the view preferences; the settings file is asked for afterwards.
MainWindow::MainWindow(std::unique_ptr<AppSettings> settings, std::unique_ptr<EnergyModel> model,
                       std::shared_ptr<AbstractNotifier> notifier)
    : m_settings(std::move(settings))
    , m_model(std::move(model))
    , m_clock(std::make_unique<SimulationClock>(1, QDate::currentDate().year()))
    , m_zoom(std::make_unique<ZoomController>(m_settings->zoomFactor()))
    , m_notifications(std::make_unique<NotificationCenter>(std::move(notifier)))
    , m_stack(std::make_unique<QStackedWidget>())
    , m_scrollArea(std::make_unique<ZoomableScrollArea>())
    , m_dashboard(std::make_unique<DashboardWidget>())
    , m_settingsPage(std::make_unique<SettingsPage>())
    , m_introPage(std::make_unique<IntroPage>())
    , m_aboutPage(std::make_unique<AboutPage>())
    , m_zoomLabel(std::make_unique<QLabel>())
{
    setWindowTitle(tr("NEnergy – Neighbourhood Energy"));
    setWindowIcon(UiHelpers::applicationIcon());
    setMinimumSize(640, 480);

    m_scrollArea->setWidget(m_dashboard.get());
    m_stack->addWidget(m_scrollArea.get());
    m_stack->addWidget(m_settingsPage.get());
    m_stack->addWidget(m_introPage.get());
    m_stack->addWidget(m_aboutPage.get());
    setCentralWidget(m_stack.get());
    statusBar()->addPermanentWidget(m_zoomLabel.get());
    m_zoomLabel->setToolTip(tr("Zoom (Ctrl + mouse wheel, Ctrl++, Ctrl+-, Ctrl+0)"));

    m_notifications->setSettings(NotificationSettings{});
    m_settingsPage->setNotificationServiceAvailable(m_notifications->isAvailable());

    createActions();
    createMenus();
    connectSignals();

    // Restore the previous session.
    applyZoom(m_zoom->factor());
    setSeasonAnimations(m_settings->seasonAnimations());
    setEnergyAnimations(m_settings->energyAnimations());
    handleResultChanged();
    handleYearChanged(m_clock->year());
    handleDayChanged(m_clock->currentDay());
    handlePlayingChanged(false);
    if (!restoreGeometry(m_settings->windowGeometry())) {
        resize(1440, 920);
    }
    showPage(DashboardPage);
    m_savedDocument = currentDocument();
    updateWindowState();
}

// Stops the timers before the widgets are destroyed.
MainWindow::~MainWindow()
{
    m_clock->pause();
}

// Shows a temporary message in the status bar.
void MainWindow::showStatusMessage(const QString &message, int timeoutMs)
{
    statusBar()->showMessage(message, timeoutMs);
}

// Restores a minimized window and raises it.
void MainWindow::activateFromOtherInstance()
{
    if (isMinimized()) {
        showNormal();
    }
    show();
    raise();
    activateWindow();
    showStatusMessage(tr("NEnergy is already running."));
}

// Offers to save the settings, then stores the view preferences; the
// application quits with its only window. "Cancel" keeps it open.
void MainWindow::closeEvent(QCloseEvent *event)
{
    m_clock->pause();
    // The browser asks itself before a tab with unsaved settings is closed.
    if (!WebPage::isWebUi() && !offerToSave(settingsModified() ? tr("The settings have been changed. Do you want to save them before "
                                             "leaving NEnergy?")
                                        : tr("Do you want to save the settings before leaving NEnergy?"),
                     false)) {
        event->ignore();
        return;
    }
    m_settings->setWindowGeometry(saveGeometry());
    m_settings->setZoomFactor(m_zoom->factor());
    m_settings->sync();
    event->accept();
    QApplication::quit();
}

// New result: refresh the dashboard and restart the notification tracking.
void MainWindow::handleResultChanged()
{
    m_dashboard->setResult(m_model->result());
    m_notifications->resetDayTracking();
    m_notifications->dayDisplayed(dayState(m_clock->currentDay()));
    updateWindowState();
}

// Updates the dashboard and checks for notification-worthy changes.
void MainWindow::handleDayChanged(int day)
{
    m_dashboard->setDay(day);
    m_notifications->dayDisplayed(dayState(day));
}

// Shows the new simulated year.
void MainWindow::handleYearChanged(int year)
{
    m_dashboard->setYear(year);
    updateWindowState();
}

// Keeps button, action and dashboard in sync with the clock.
void MainWindow::handlePlayingChanged(bool playing)
{
    m_dashboard->setPlaying(playing);
    m_playAction->setText(playing ? tr("&Pause") : tr("&Play"));
    m_playAction->setIcon(QIcon::fromTheme(playing ? QStringLiteral("media-playback-pause")
                                                   : QStringLiteral("media-playback-start")));
}

// The playback wrapped from December 31st to January 1st of the next year.
void MainWindow::handleYearCompleted(int completedYear)
{
    const std::shared_ptr<const SimulationResult> result = m_model->result();
    m_notifications->yearCompleted(completedYear, result->averages().averagePriceBuyer, result->validGrid());
}

// Toggles a house and reports the change in the status bar.
void MainWindow::handleHouseClicked(const QString &houseId)
{
    if (!m_model->toggleHouse(houseId)) {
        return;
    }
    const int index = indexOfHouse(m_model->houses(), houseId);
    const bool inGrid = index >= 0 && m_model->houses()[static_cast<std::size_t>(index)].partOfGrid;
    showStatusMessage(inGrid ? tr("House %1 joined the neighborhood grid.").arg(houseId)
                             : tr("House %1 left the neighborhood grid.").arg(houseId));
}

// All houses take part in the grid.
void MainWindow::optAllIn()
{
    if (m_model->setAllInGrid(true)) {
        showStatusMessage(tr("All houses joined the neighborhood grid."));
    }
}

// No house takes part in the grid.
void MainWindow::optAllOut()
{
    if (m_model->setAllInGrid(false)) {
        showStatusMessage(tr("All houses left the neighborhood grid."));
    }
}

// Scales the dashboard and updates actions and the status bar label.
void MainWindow::applyZoom(double factor)
{
    m_dashboard->setScale(factor);
    m_zoomLabel->setText(tr("Zoom: %1 %").arg(m_zoom->percent()));
    m_zoomInAction->setEnabled(m_zoom->canZoomIn());
    m_zoomOutAction->setEnabled(m_zoom->canZoomOut());
    m_settings->setZoomFactor(factor);
}

// Season animations on/off (header switch and menu action).
void MainWindow::setSeasonAnimations(bool enabled)
{
    m_dashboard->setSeasonAnimations(enabled);
    const QSignalBlocker blocker(m_seasonAction.get());
    m_seasonAction->setChecked(enabled);
    m_settings->setSeasonAnimations(enabled);
}

// Energy animation on/off (header switch and menu action).
void MainWindow::setEnergyAnimations(bool enabled)
{
    m_dashboard->setEnergyAnimations(enabled);
    const QSignalBlocker blocker(m_energyAction.get());
    m_energyAction->setChecked(enabled);
    m_settings->setEnergyAnimations(enabled);
}

// Full screen keeps the single window, it only changes its state.
void MainWindow::setFullScreen(bool fullScreen)
{
    if (fullScreen) {
        showFullScreen();
    } else {
        showNormal();
    }
}

// Loads the current values into the settings page.
void MainWindow::openSettings()
{
    m_settingsPage->setValues(m_model->config(), m_model->houses(), m_notifications->settings());
    m_settingsPage->setNotificationServiceAvailable(m_notifications->isAvailable());
    m_settingsPage->showTab(SettingsPage::CalculationTab);
    showPage(SettingsPageIndex);
}

// Like openSettings(), but on the notification tab.
void MainWindow::openNotificationSettings()
{
    openSettings();
    m_settingsPage->showTab(SettingsPage::NotificationsTab);
}

// Applies the edited values and returns to the dashboard.
void MainWindow::applySettings()
{
    applySettingsPage();
    showStatusMessage(tr("Settings applied."));
    showDashboard();
}

// Applies the edits; the page stays open if saving is cancelled.
void MainWindow::saveFromSettingsPage()
{
    applySettingsPage();
    if (saveSettingsFile()) {
        showDashboard();
    }
}

// Loads defaults into the editors; they are applied with "Apply".
void MainWindow::resetSettings()
{
    m_settingsPage->setSimulationValues(SimulationConfig::defaults(), m_model->defaultHouses());
    showStatusMessage(tr("Default values loaded. Click “Apply” to use them."));
}

// File dialog at start-up; cancelling keeps the default settings.
void MainWindow::loadSettingsAtStartup()
{
    if (WebPage::isWebUi()) {
        // A browser opens its file dialog only after a click of the user.
        askInPage(PendingQuestion::LoadAtStartup);
        return;
    }
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Load Settings"), openLocation(), fileFilter());
    if (fileName.isEmpty() || !loadFrom(fileName)) {
        showStatusMessage(tr("No settings file loaded: the default settings are used."), 10000);
    }
}

// Menu "Load Settings…" and the settings page button.
void MainWindow::loadSettingsFile()
{
    m_clock->pause();
    if (WebPage::isWebUi()) {
        if (settingsModified()) {
            askInPage(PendingQuestion::DiscardAndLoad);
        } else {
            openFileInBrowser();
        }
        return;
    }
    if (!offerToSave(tr("The settings have been changed. Do you want to save them before loading other "
                        "settings?"),
                     true)) {
        return;
    }
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Load Settings"), openLocation(), fileFilter());
    if (!fileName.isEmpty()) {
        loadFrom(fileName);
    }
}

// Menu "Save Settings…", the settings page button and the question on exit.
bool MainWindow::saveSettingsFile()
{
    if (WebPage::isWebUi()) {
        // The browser downloads the file (usually into "Downloads").
        const SettingsDocument document = currentDocument();
        const QString fileName = QFileInfo(suggestedFileName()).fileName();
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
        QFileDialog::saveFileContent(document.toJsonText(), fileName, this);
#else
        QFileDialog::saveFileContent(document.toJsonText(), fileName);
#endif
        m_settingsFile = fileName;
        m_savedDocument = document;
        updateWindowState();
        showStatusMessage(tr("Settings saved as “%1”.").arg(fileName));
        return true;
    }
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Settings"), suggestedFileName(), fileFilter());
    if (fileName.isEmpty()) {
        return false;
    }
    if (QFileInfo(fileName).suffix().isEmpty()) {
        fileName += QStringLiteral(".json");
    }
    return saveTo(fileName);
}

// Back to the dashboard.
void MainWindow::showDashboard()
{
    showPage(DashboardPage);
}

// Shows the introduction.
void MainWindow::showIntroduction()
{
    showPage(IntroPageIndex);
}

// Shows the about page.
void MainWindow::showAbout()
{
    showPage(AboutPageIndex);
}

// Status bar fallback if no notification service exists.
void MainWindow::showNotificationFallback(const QString &title, const QString &body)
{
    showStatusMessage(title + QStringLiteral(": ") + body, 10000);
}

// Database errors are shown, but do not interrupt the user.
void MainWindow::showModelError(const QString &message)
{
    showStatusMessage(tr("Database error: %1").arg(message), 10000);
}

// Creates all actions with standard shortcuts and theme icons.
void MainWindow::createActions()
{
    m_loadAction =
        std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("document-open")), tr("&Load Settings…"));
    m_loadAction->setShortcut(QKeySequence::Open);
    m_saveAction =
        std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("document-save")), tr("&Save Settings…"));
    m_saveAction->setShortcut(QKeySequence::Save);
    m_quitAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("application-exit")), tr("&Quit"));
    m_quitAction->setShortcut(QKeySequence::Quit);

    m_zoomInAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("zoom-in")), tr("Zoom &In"));
    m_zoomInAction->setShortcuts({QKeySequence::ZoomIn, QKeySequence(Qt::CTRL | Qt::Key_Equal)});
    m_zoomOutAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("zoom-out")), tr("Zoom &Out"));
    m_zoomOutAction->setShortcut(QKeySequence::ZoomOut);
    m_zoomResetAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("zoom-original")), tr("&Actual Size"));
    m_zoomResetAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_0));
    m_seasonAction = checkableAction(tr("&Season Animations"));
    m_energyAction = checkableAction(tr("&Energy Animations"));
    m_fullScreenAction = checkableAction(tr("&Full Screen Mode"));
    m_fullScreenAction->setIcon(QIcon::fromTheme(QStringLiteral("view-fullscreen")));
    m_fullScreenAction->setShortcut(QKeySequence::FullScreen);

    m_playAction = std::make_unique<QAction>(tr("&Play"));
    m_playAction->setShortcut(QKeySequence(Qt::Key_Space));
    m_previousDayAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("go-previous")), tr("P&revious Day"));
    m_previousDayAction->setShortcut(QKeySequence(Qt::Key_Left));
    m_nextDayAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("go-next")), tr("&Next Day"));
    m_nextDayAction->setShortcut(QKeySequence(Qt::Key_Right));
    m_optInAction = std::make_unique<QAction>(tr("Opt All &In"));
    m_optOutAction = std::make_unique<QAction>(tr("Opt All &Out"));

    m_configureAction =
        std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("configure")), tr("&Configure NEnergy…"));
    m_configureAction->setShortcuts({QKeySequence(Qt::CTRL | Qt::Key_Comma),
                                     QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Comma)});
    m_notificationsAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("preferences-desktop-notification")),
                                                      tr("Configure &Notifications…"));
    m_introAction = std::make_unique<QAction>(QIcon::fromTheme(QStringLiteral("help-contents")), tr("&Introduction"));
    m_introAction->setShortcut(QKeySequence::HelpContents);
    m_aboutAction = std::make_unique<QAction>(UiHelpers::applicationIcon(), tr("&About NEnergy"));

    // Shortcuts must also work while the menu bar is hidden.
    for (const std::reference_wrapper<std::unique_ptr<QAction>> action :
         {std::ref(m_loadAction), std::ref(m_saveAction), std::ref(m_quitAction), std::ref(m_zoomInAction), std::ref(m_zoomOutAction), std::ref(m_zoomResetAction),
          std::ref(m_fullScreenAction), std::ref(m_playAction), std::ref(m_previousDayAction),
          std::ref(m_nextDayAction), std::ref(m_configureAction), std::ref(m_introAction)}) {
        addAction(action.get().get());
    }
}

// File, View, Simulation, Settings and Help menus (KDE conventions).
void MainWindow::createMenus()
{
    m_fileMenu = std::make_unique<QMenu>(tr("&File"));
    m_fileMenu->addAction(m_loadAction.get());
    m_fileMenu->addAction(m_saveAction.get());
    // A browser tab is closed by the browser, not by the application.
    if (!WebPage::isWebUi()) {
        m_fileMenu->addSeparator();
        m_fileMenu->addAction(m_quitAction.get());
    } else {
        m_quitAction->setEnabled(false);
    }

    m_viewMenu = std::make_unique<QMenu>(tr("&View"));
    m_viewMenu->addAction(m_zoomInAction.get());
    m_viewMenu->addAction(m_zoomOutAction.get());
    m_viewMenu->addAction(m_zoomResetAction.get());
    m_viewMenu->addSeparator();
    m_viewMenu->addAction(m_seasonAction.get());
    m_viewMenu->addAction(m_energyAction.get());
    m_viewMenu->addSeparator();
    m_viewMenu->addAction(m_fullScreenAction.get());

    m_simulationMenu = std::make_unique<QMenu>(tr("&Simulation"));
    m_simulationMenu->addAction(m_playAction.get());
    m_simulationMenu->addAction(m_previousDayAction.get());
    m_simulationMenu->addAction(m_nextDayAction.get());
    m_simulationMenu->addSeparator();
    m_simulationMenu->addAction(m_optInAction.get());
    m_simulationMenu->addAction(m_optOutAction.get());

    m_settingsMenu = std::make_unique<QMenu>(tr("Se&ttings"));
    m_settingsMenu->addAction(m_notificationsAction.get());
    m_settingsMenu->addAction(m_configureAction.get());

    m_helpMenu = std::make_unique<QMenu>(tr("&Help"));
    m_helpMenu->addAction(m_introAction.get());
    m_helpMenu->addSeparator();
    m_helpMenu->addAction(m_aboutAction.get());

    menuBar()->addMenu(m_fileMenu.get());
    menuBar()->addMenu(m_viewMenu.get());
    menuBar()->addMenu(m_simulationMenu.get());
    menuBar()->addMenu(m_settingsMenu.get());
    menuBar()->addMenu(m_helpMenu.get());
}

// Wires all components with member function pointers (no lambdas).
void MainWindow::connectSignals()
{
    connect(m_model.get(), &EnergyModel::resultChanged, this, &MainWindow::handleResultChanged);
    connect(m_model.get(), &EnergyModel::errorOccurred, this, &MainWindow::showModelError);
    connect(m_clock.get(), &SimulationClock::dayChanged, this, &MainWindow::handleDayChanged);
    connect(m_clock.get(), &SimulationClock::playingChanged, this, &MainWindow::handlePlayingChanged);
    connect(m_clock.get(), &SimulationClock::yearChanged, this, &MainWindow::handleYearChanged);
    connect(m_clock.get(), &SimulationClock::yearCompleted, this, &MainWindow::handleYearCompleted);
    connect(m_zoom.get(), &ZoomController::factorChanged, this, &MainWindow::applyZoom);
    connect(m_notifications.get(), &NotificationCenter::notificationFailed, this, &MainWindow::showNotificationFallback);

    connect(m_dashboard.get(), &DashboardWidget::houseClicked, this, &MainWindow::handleHouseClicked);
    connect(m_dashboard.get(), &DashboardWidget::optAllInRequested, this, &MainWindow::optAllIn);
    connect(m_dashboard.get(), &DashboardWidget::optAllOutRequested, this, &MainWindow::optAllOut);
    connect(m_dashboard.get(), &DashboardWidget::playToggled, m_clock.get(), &SimulationClock::toggle);
    connect(m_dashboard.get(), &DashboardWidget::dayRequested, m_clock.get(), &SimulationClock::setCurrentDay);
    connect(m_dashboard.get(), &DashboardWidget::yearRequested, m_clock.get(), &SimulationClock::setYear);
    connect(m_dashboard.get(), &DashboardWidget::settingsRequested, this, &MainWindow::openSettings);
    connect(m_dashboard.get(), &DashboardWidget::infoRequested, this, &MainWindow::showIntroduction);
    connect(m_dashboard.get(), &DashboardWidget::seasonAnimationsToggled, this, &MainWindow::setSeasonAnimations);
    connect(m_dashboard.get(), &DashboardWidget::energyAnimationsToggled, this, &MainWindow::setEnergyAnimations);
    connect(m_scrollArea.get(), &ZoomableScrollArea::zoomInRequested, m_zoom.get(), &ZoomController::zoomIn);
    connect(m_scrollArea.get(), &ZoomableScrollArea::zoomOutRequested, m_zoom.get(), &ZoomController::zoomOut);

    connect(m_settingsPage.get(), &SettingsPage::applyRequested, this, &MainWindow::applySettings);
    connect(m_settingsPage.get(), &SettingsPage::loadRequested, this, &MainWindow::loadSettingsFile);
    connect(m_settingsPage.get(), &SettingsPage::saveRequested, this, &MainWindow::saveFromSettingsPage);
    connect(m_settingsPage.get(), &SettingsPage::cancelRequested, this, &MainWindow::showDashboard);
    connect(m_settingsPage.get(), &SettingsPage::resetRequested, this, &MainWindow::resetSettings);
    connect(m_settingsPage.get(), &SettingsPage::testNotificationRequested, m_notifications.get(),
            &NotificationCenter::sendTestNotification);
    connect(m_introPage.get(), &IntroPage::closeRequested, this, &MainWindow::showDashboard);
    connect(m_aboutPage.get(), &AboutPage::closeRequested, this, &MainWindow::showDashboard);

    connect(m_loadAction.get(), &QAction::triggered, this, &MainWindow::loadSettingsFile);
    connect(m_saveAction.get(), &QAction::triggered, this, &MainWindow::saveSettingsFile);
    connect(m_quitAction.get(), &QAction::triggered, this, &MainWindow::close);
    connect(m_zoomInAction.get(), &QAction::triggered, m_zoom.get(), &ZoomController::zoomIn);
    connect(m_zoomOutAction.get(), &QAction::triggered, m_zoom.get(), &ZoomController::zoomOut);
    connect(m_zoomResetAction.get(), &QAction::triggered, m_zoom.get(), &ZoomController::reset);
    connect(m_seasonAction.get(), &QAction::toggled, this, &MainWindow::setSeasonAnimations);
    connect(m_energyAction.get(), &QAction::toggled, this, &MainWindow::setEnergyAnimations);
    connect(m_fullScreenAction.get(), &QAction::toggled, this, &MainWindow::setFullScreen);
    connect(m_playAction.get(), &QAction::triggered, m_clock.get(), &SimulationClock::toggle);
    connect(m_previousDayAction.get(), &QAction::triggered, m_clock.get(), &SimulationClock::stepBackward);
    connect(m_nextDayAction.get(), &QAction::triggered, m_clock.get(), &SimulationClock::stepForward);
    connect(m_optInAction.get(), &QAction::triggered, this, &MainWindow::optAllIn);
    connect(m_optOutAction.get(), &QAction::triggered, this, &MainWindow::optAllOut);
    connect(m_configureAction.get(), &QAction::triggered, this, &MainWindow::openSettings);
    connect(m_notificationsAction.get(), &QAction::triggered, this, &MainWindow::openNotificationSettings);
    connect(m_introAction.get(), &QAction::triggered, this, &MainWindow::showIntroduction);
    connect(m_aboutAction.get(), &QAction::triggered, this, &MainWindow::showAbout);
}

// Shows a page; simulation shortcuts are only active on the dashboard.
void MainWindow::showPage(Page page)
{
    m_stack->setCurrentIndex(static_cast<int>(page));
    const bool dashboard = page == DashboardPage;
    m_playAction->setEnabled(dashboard);
    m_previousDayAction->setEnabled(dashboard);
    m_nextDayAction->setEnabled(dashboard);
    m_optInAction->setEnabled(dashboard);
    m_optOutAction->setEnabled(dashboard);
    m_zoomInAction->setEnabled(dashboard && m_zoom->canZoomIn());
    m_zoomOutAction->setEnabled(dashboard && m_zoom->canZoomOut());
    m_zoomResetAction->setEnabled(dashboard);
    if (dashboard) {
        m_dashboard->setFocus();
    } else {
        m_stack->currentWidget()->setFocus();
    }
}

// Checkable action without icon.
std::unique_ptr<QAction> MainWindow::checkableAction(const QString &text)
{
    std::unique_ptr<QAction> action = std::make_unique<QAction>(text);
    action->setCheckable(true);
    return action;
}

// Extracts the values the notification rules need.
DayState MainWindow::dayState(int day) const
{
    DayState state;
    state.day = day;
    state.year = m_clock->year();
    const std::shared_ptr<const SimulationResult> result = m_model->result();
    if (!result) {
        return state;
    }
    const DayPanel panel = result->panel(day);
    state.validGrid = result->validGrid() && panel.valid;
    state.buyerPrice = panel.currentGridPriceBuyer;
    state.netFlow = panel.netFlow;
    return state;
}

// Takes over the edited parameters, houses and notification preferences.
void MainWindow::applySettingsPage()
{
    const SimulationConfig config = m_settingsPage->config();
    const HouseList houses = m_settingsPage->houses();
    const bool simulationChanged = config != m_model->config() || houses != m_model->houses();

    m_notifications->setSettings(m_settingsPage->notificationSettings());
    if (simulationChanged) {
        if (!m_model->applySettings(config, houses)) {
            showStatusMessage(tr("The house settings could not be applied: %1").arg(m_model->errorString()), 10000);
        }
        m_notifications->settingsChanged(tr("The calculation parameters and house settings have been applied."));
    }
    updateWindowState();
}

// Snapshot of everything a settings file contains.
SettingsDocument MainWindow::currentDocument() const
{
    SettingsDocument document;
    document.config = m_model->config();
    document.houses = m_model->houses();
    document.notifications = m_notifications->settings();
    document.year = m_clock->year();
    return document;
}

// Compares with the state of the last load or save.
bool MainWindow::settingsModified() const
{
    return currentDocument() != m_savedDocument;
}

// Reads the file, checks it and applies it; errors leave the settings as
// they are.
bool MainWindow::loadFrom(const QString &fileName)
{
    const JsonFileSettingsStorage storage(fileName);
    if (!storage.exists()) {
        showWarning(tr("Load Settings"), tr("The settings could not be loaded from “%1”.\n\n%2")
                                             .arg(QDir::toNativeSeparators(fileName),
                                                  tr("The file does not exist or cannot be read.")));
        return false;
    }
    return loadContent(fileName, storage.load());
}

// Checks the text and applies it; errors leave the settings as they are.
bool MainWindow::loadContent(const QString &fileName, const QByteArray &content)
{
    QString error;
    const std::optional<SettingsDocument> document =
        SettingsDocument::fromJson(content, m_model->defaultHouses(), QDate::currentDate().year(), &error);
    if (!document.has_value()) {
        showWarning(tr("Load Settings"), tr("The settings could not be loaded from “%1”.\n\n%2")
                                             .arg(QDir::toNativeSeparators(fileName), error));
        return false;
    }
    applyDocument(*document);
    m_settingsFile = fileName;
    m_savedDocument = currentDocument();
    m_settings->setLastSettingsFile(fileName);
    m_settings->sync();
    updateWindowState();
    showStatusMessage(tr("Settings loaded from “%1”.").arg(QDir::toNativeSeparators(fileName)));
    return true;
}

// Desktop: modal message box. Browser: a modal dialog would need exec(),
// which the single-threaded web version does not support, so the box is
// opened with open() and kept as a member.
void MainWindow::showWarning(const QString &title, const QString &text)
{
    if (!WebPage::isWebUi()) {
        QMessageBox::warning(this, title, text);
        return;
    }
    m_messageBox = std::make_unique<QMessageBox>(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    m_messageBox->open();
}

// Question inside the page, answered asynchronously in pageQuestionFinished().
void MainWindow::askInPage(PendingQuestion question)
{
    m_pendingQuestion = question;
    m_questionBox = std::make_unique<QMessageBox>(QMessageBox::Question, tr("Load Settings"), QString(),
                                                  QMessageBox::Open | QMessageBox::Cancel, this);
    m_questionBox->button(QMessageBox::Open)->setText(tr("Load File…"));
    if (question == PendingQuestion::LoadAtStartup) {
        m_questionBox->setText(tr("Do you want to load a settings file? Without a file the default settings "
                                  "are used."));
        m_questionBox->button(QMessageBox::Cancel)->setText(tr("Use Default Settings"));
    } else {
        m_questionBox->setText(tr("The settings have been changed and not saved. Load other settings anyway?"));
        m_questionBox->button(QMessageBox::Cancel)->setText(tr("Cancel"));
    }
    m_questionBox->setDefaultButton(QMessageBox::Open);
    connect(m_questionBox.get(), &QMessageBox::finished, this, &MainWindow::pageQuestionFinished);
    m_questionBox->open();
}

// "Load File…" opens the file dialog of the browser; the click of the user
// is still being processed, so the browser allows it.
void MainWindow::pageQuestionFinished(int result)
{
    const PendingQuestion question = m_pendingQuestion;
    m_pendingQuestion = PendingQuestion::None;
    if (result == QMessageBox::Open) {
        m_fileOpenedAtStartup = question == PendingQuestion::LoadAtStartup;
        openFileInBrowser();
    } else if (question == PendingQuestion::LoadAtStartup) {
        showStatusMessage(tr("No settings file loaded: the default settings are used."), 10000);
    }
}

// File dialog of the browser; the content arrives in fileContentReady().
void MainWindow::openFileInBrowser()
{
    const std::function<void(const QString &, const QByteArray &)> ready =
        std::bind(&MainWindow::fileContentReady, this, std::placeholders::_1, std::placeholders::_2);
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    QFileDialog::getOpenFileContent(fileFilter(), ready, this);
#else
    QFileDialog::getOpenFileContent(fileFilter(), ready);
#endif
}

// An empty file name means that the dialog was cancelled.
void MainWindow::fileContentReady(const QString &fileName, const QByteArray &content)
{
    const bool atStartup = m_fileOpenedAtStartup;
    m_fileOpenedAtStartup = false;
    if (fileName.isEmpty() || !loadContent(fileName, content)) {
        if (atStartup) {
            showStatusMessage(tr("No settings file loaded: the default settings are used."), 10000);
        }
    }
}

// Writes the JSON document atomically and remembers the file.
bool MainWindow::saveTo(const QString &fileName)
{
    const SettingsDocument document = currentDocument();
    JsonFileSettingsStorage storage(fileName);
    if (!storage.save(document.toJsonText())) {
        showWarning(tr("Save Settings"),
                    tr("The settings could not be saved to “%1”.").arg(QDir::toNativeSeparators(fileName)));
        return false;
    }
    m_settingsFile = fileName;
    m_savedDocument = document;
    m_settings->setLastSettingsFile(fileName);
    m_settings->sync();
    updateWindowState();
    showStatusMessage(tr("Settings saved to “%1”.").arg(QDir::toNativeSeparators(fileName)));
    return true;
}

// Model, notifications, year and (if open) the settings page.
void MainWindow::applyDocument(const SettingsDocument &document)
{
    m_clock->pause();
    if (!m_model->loadSettings(document.config, document.houses)) {
        showStatusMessage(tr("The house settings could not be applied: %1").arg(m_model->errorString()), 10000);
    }
    m_notifications->setSettings(document.notifications);
    m_clock->setYear(document.year);
    if (m_stack->currentIndex() == SettingsPageIndex) {
        m_settingsPage->setValues(m_model->config(), m_model->houses(), m_notifications->settings());
    }
}

// Question with "Save…", "Don't Save" and "Cancel".
bool MainWindow::offerToSave(const QString &question, bool onlyIfModified)
{
    if (onlyIfModified && !settingsModified()) {
        return true;
    }
    QMessageBox box(QMessageBox::Question, tr("Save Settings"), question,
                    QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, this);
    box.button(QMessageBox::Save)->setText(tr("Save…"));
    box.button(QMessageBox::Discard)->setText(tr("Don't Save"));
    box.button(QMessageBox::Cancel)->setText(tr("Cancel"));
    box.setDefaultButton(settingsModified() ? QMessageBox::Save : QMessageBox::Discard);
    switch (box.exec()) {
    case QMessageBox::Save:
        return saveSettingsFile();
    case QMessageBox::Discard:
        return true;
    default:
        return false;
    }
}

// Current file, else the last used one, else a name in the documents folder.
QString MainWindow::suggestedFileName() const
{
    if (!m_settingsFile.isEmpty()) {
        return m_settingsFile;
    }
    const QString last = m_settings->lastSettingsFile();
    if (!last.isEmpty() && QFileInfo(last).absoluteDir().exists()) {
        return last;
    }
    return QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
        .filePath(tr("NEnergy-settings") + QStringLiteral(".json"));
}

// The suggested file if it exists, otherwise its folder.
QString MainWindow::openLocation() const
{
    const QString suggested = suggestedFileName();
    return QFileInfo(suggested).isFile() ? suggested : QFileInfo(suggested).absolutePath();
}

// JSON files first, all files as alternative.
QString MainWindow::fileFilter()
{
    return tr("NEnergy settings (*.json);;All files (*)");
}

// "file.json[*] – NEnergy" with the modified marker of Qt.
void MainWindow::updateWindowState()
{
    const QString name = m_settingsFile.isEmpty() ? tr("Default settings") : QFileInfo(m_settingsFile).fileName();
    const bool modified = settingsModified();
    setWindowTitle(tr("%1[*] – Neighbourhood Energy").arg(name));
    setWindowModified(modified);
    if (WebPage::isWebUi()) {
        WebPage::setTitle((modified ? QStringLiteral("* ") : QString()) + name + QStringLiteral(" – NEnergy"));
        WebPage::setLeaveWarning(modified);
    }
}

} // namespace NEnergy
