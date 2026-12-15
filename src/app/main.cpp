// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// NEnergy - Neighbourhood Energy
// Desktop port of the "Neighborhood Energy Grid Simulation" web application.

#include "AppInfo.h"
#include "AppSettings.h"
#include "EnergyModel.h"
#include "HouseRepository.h"
#include "Localization.h"
#include "MainWindow.h"
#include "Resources.h"
#include "WeatherData.h"

#ifndef NENERGY_WEB
#include "DBusNotifier.h"
#endif
#ifndef Q_OS_WASM
#include "SingleInstanceGuard.h"
#endif

#include <QApplication>
#include "UiHelpers.h"

#include <QIcon>
#include <QLocale>
#include <QTimer>

#include <memory>

using namespace NEnergy;

// Sets up the application (names, translations, single instance), creates
// model and window and runs the event loop. In the browser (WebAssembly)
// every tab is independent and the window fills the page.
int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    QApplication::setApplicationName(AppInfo::name());
    QApplication::setApplicationDisplayName(AppInfo::name());
    QApplication::setOrganizationName(AppInfo::name());
    QApplication::setOrganizationDomain(AppInfo::organizationDomain());
    QApplication::setApplicationVersion(AppInfo::version());
    QGuiApplication::setDesktopFileName(AppInfo::desktopFileId());
    initResources();
    QApplication::setWindowIcon(UiHelpers::applicationIcon());

    // The user interface follows the language of the desktop.
    Localization localization;
    localization.install(QLocale::system());

#ifndef Q_OS_WASM
    // Only one window per user: a second start activates the running instance.
    // (QLocalServer does not exist in the browser.)
    SingleInstanceGuard guard;
    if (!guard.tryToRun()) {
        return 0;
    }
#endif

    WeatherData weather;
    weather.loadFromResource();

    // The houses live in an in-memory database: the settings of a session come
    // from a settings file (or the defaults) and are saved as a file again.
    QString databaseError;
    std::unique_ptr<HouseRepository> repository =
        std::make_unique<HouseRepository>(QStringLiteral(":memory:"), defaultHouses());
    if (!repository->open()) {
        databaseError = repository->lastError();
    }

    std::unique_ptr<AppSettings> settings = std::make_unique<AppSettings>();
    std::unique_ptr<EnergyModel> model =
        std::make_unique<EnergyModel>(std::move(repository), weather, SimulationConfig::defaults());
#ifdef NENERGY_WEB
    // No D-Bus in the browser: notifications appear in the status bar.
    std::shared_ptr<AbstractNotifier> notifier;
#else
    std::shared_ptr<AbstractNotifier> notifier = std::make_shared<DBusNotifier>();
#endif

    MainWindow window(std::move(settings), std::move(model), notifier);
#ifndef Q_OS_WASM
    QObject::connect(&guard, &SingleInstanceGuard::activationRequested, &window,
                     &MainWindow::activateFromOtherInstance);
#endif
#ifdef Q_OS_WASM
    window.showFullScreen();
#else
    window.show();
#endif
    if (!databaseError.isEmpty()) {
        window.showStatusMessage(QApplication::translate("main", "The house database could not be created (%1).")
                                     .arg(databaseError),
                                 15000);
    }
    // The question for a settings file appears as soon as the window is visible.
    QTimer::singleShot(0, &window, &MainWindow::loadSettingsAtStartup);
    return QApplication::exec();
}
