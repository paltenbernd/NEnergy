# NEnergy – Neighbourhood Energy

NEnergy is a Qt 6 desktop port of the web application
“Neighborhood Energy Grid Simulation” (React frontend + FastAPI backend in
Docker). It simulates a local energy grid over a whole year: houses with solar
panels sell their surplus to their neighbours, houses without solar panels
buy cheaper energy from the shared grid.

- **Author:** Peter Altenbernd <peter.altenbernd@h-da.de>
- **License:** GPL-3.0-or-later (metadata file: CC0-1.0)
- **Version:** 1.4.0 (set in `src/common.pri`; qmake generates `version.h`)

## Features

- Interactive neighbourhood map (houses, roads, power lines taken over from the
  original): click on a house to add it to or remove it from the grid, hover
  for current and accumulated values.
- Neighbourhood summary (current / accumulated), buyer and seller prices,
  provider price, yearly average gains and savings.
- Time line with play/pause, slider, calendar and the simulated year; after
  December 31st the playback continues with January 1st of the next year.
  The year is only displayed: the weather data is the same averaged year.
- Season and energy-flow animations.
- Prices:
  - Energy sold to the neighbourhood is paid with the global, dynamic grid
    seller price (settings “Calculation → Neighbourhood Price”), the same for all
    houses.
  - Surplus solar energy that the neighbourhood does not buy is fed into the
    public grid and paid with the EEG feed-in tariff. Global default:
    7.70 ct/kWh (partial feed-in, systems up to 10 kWp, commissioned from
    1 August 2026); 0 reproduces the original application.
  - Per house (tab “House Settings”): provider price (empty = default provider
    price, 0.40 €/kWh) and, for houses with solar panels, feed-in tariff
    (empty = global EEG tariff).
  - The provider comparison in the price panel uses the mean provider price of
    the buying houses.
- Solar system per house (tab “House Settings”, only houses with solar panels):
  - Peak power in kWp (empty = “Calculation → Default Peak Power”, 10 kWp);
    the generation is proportional to it.
  - Roof tilt 0–90° (default 30°) and orientation in eight compass directions
    (N, NE, E, SE, S, SW, W, NW; default south).
  - Tilt and orientation give a yield factor in percent relative to the
    optimum (south, 30–40° = 100 %); the daily generation is multiplied by it.
    Table (rows 0°–90° in 10° steps; columns S, SE/SW, E/W, NE/NW, N; linear
    interpolation between rows), see `src/core/SolarOrientation.cpp`:

    | Tilt | S   | SE/SW | E/W | NE/NW | N  |
    |-----:|----:|------:|----:|------:|---:|
    | 0°   | 87  | 87    | 87  | 87    | 87 |
    | 10°  | 91  | 89    | 86  | 81    | 76 |
    | 20°  | 97  | 94    | 85  | 75    | 67 |
    | 30°  | 100 | 96    | 83  | 69    | 59 |
    | 40°  | 100 | 95    | 81  | 63    | 52 |
    | 50°  | 96  | 92    | 78  | 57    | 45 |
    | 60°  | 90  | 87    | 73  | 51    | 39 |
    | 70°  | 83  | 80    | 67  | 45    | 33 |
    | 80°  | 75  | 72    | 60  | 39    | 28 |
    | 90°  | 66  | 64    | 53  | 34    | 25 |

  - With the defaults (south, 30°, default peak power) every house has a yield
    factor of exactly 100 %, so the results equal those of the original.
- Settings files (JSON): at start-up a file dialog asks for a settings file;
  without one (Cancel) the default settings apply. The simulation does not
  start by itself – the play button starts it. When leaving the application a
  dialog offers to save the settings. “File → Load Settings…” (<kbd>Ctrl</kbd>+<kbd>O</kbd>),
  “File → Save Settings…” (<kbd>Ctrl</kbd>+<kbd>S</kbd>) and the buttons
  “Load…”/“Save…” of the advanced settings load and save at any time. The
  window title shows the file name and marks unsaved changes with `*`.
- Advanced settings: all 17 calculation parameters, house equipment and solar
  systems, notification preferences. “Apply” takes over the changes, “Save…”
  also writes them to a settings file.
- Desktop notifications via `org.freedesktop.Notifications` (simulation
  finished, price threshold crossed, surplus/deficit change, settings saved);
  every type can be switched off. Without a notification service the messages
  appear in the status bar.
- Zoom: <kbd>Ctrl</kbd>+<kbd>+</kbd>, <kbd>Ctrl</kbd>+<kbd>-</kbd>,
  <kbd>Ctrl</kbd>+<kbd>0</kbd>, <kbd>Ctrl</kbd>+mouse wheel or touchpad pinch
  (50 % – 200 %).
- The user interface follows the desktop language (English, German).
- Exactly one window: settings, introduction and “About” are pages of the main
  window; a second start activates the running instance; closing the window
  quits the application.

The calculation logic of the Python backend was ported to C++ and is verified
bit-exactly against reference data produced by the original backend
(`src/tests/data/golden.json`, five scenarios × 365 days; with a feed-in
tariff of 0 and without individual prices the results are identical to the
original). This includes
Python's rounding (`round()`, ties to even) and the compensated `sum()` of
Python ≥ 3.12.

## Folder structure

```
.github/        GitHub Actions workflow (Linux + WebAssembly, releases)
build/          build output; the DEB package and the web version are created here
NEnergy.pro     top-level qmake project (subdirs)
packaging/      build-deb.sh, build-wasm.sh, nginx-nenergy.conf, smoke-test-wasm.py,
                desktop entry, AppStream metainfo, Debian files
README.md
resources/      icons, images, data (weather, houses), licence text, .qrc
src/            core (library), app (Qt Widgets application), tests (Qt Test)
translations/   nenergy_de.ts
```

## Building

Requirements (Ubuntu 24.04 / TUXEDO OS):

```sh
sudo apt install build-essential qt6-base-dev qt6-base-dev-tools qt6-l10n-tools dpkg-dev
```

Build in the `build` folder; the unit tests are executed automatically after
they have been linked, so a failing test stops the build:

```sh
mkdir -p build/qt && cd build/qt
qmake6 ../../NEnergy.pro
make -j"$(nproc)"
make check          # runs all tests again
./src/app/nenergy
```

`CONFIG+=notests` skips the tests.

## Debian package

```sh
./packaging/build-deb.sh
sudo apt install ./build/nenergy_1.2.0_amd64.deb
```

The package installs

| Path | Content |
|------|---------|
| `/usr/bin/nenergy` | application |
| `/usr/share/applications/de.h_da.NEnergy.desktop` | desktop entry, `Icon=` with absolute path |
| `/usr/share/icons/hicolor/*/apps/nenergy.{png,svg}` | icon (16 – 512 px, SVG) |
| `/usr/share/metainfo/de.h_da.NEnergy.metainfo.xml` | AppStream metadata for Discover / PackageKit |
| `/usr/share/doc/nenergy/` | copyright, changelog, README |

## Web version (WebAssembly)

The same sources also run in the browser. Differences to the desktop version:

- Settings files are loaded with the file dialog of the browser and saved as
  a download. At start-up the page asks whether to load a settings file
  (browsers open their file dialog only after a click); without a file the
  default settings apply.
- There is no “Quit”: the browser closes the tab. With unsaved settings the
  browser asks before the page is closed or reloaded. The tab title shows the
  settings file and marks unsaved changes with `*`.
- Questions and messages do not block (single-threaded WebAssembly has no
  modal `exec()`).
- No single instance (every tab is independent; there is no `QLocalServer`
  in the browser) and no D-Bus: notifications appear in the status bar.
- The program preferences (zoom, animations, last file) are kept in the
  `localStorage` of the browser.
- The window fills the page. Unit tests only run in the desktop build.

`CONFIG+=web_ui` builds the user interface of the web version on the desktop
(`qmake6 CONFIG+=web_ui NEnergy.pro && make`), e.g. to try it without
Emscripten; only the browser calls (`localStorage`, tab title, leave warning)
need the real WebAssembly build.

### Building with GitHub Actions

Every push to `main` starts `.github/workflows/build.yml`. Afterwards
*Actions → run → Artifacts* contains:

- `nenergy-web`: `nenergy-web-<version>.tar.gz` and `nginx-nenergy.conf`
- `nenergy-deb`: the DEB (with unit tests and lintian)

The workflow also starts the web version in a headless Chromium
(`packaging/smoke-test-wasm.py`): the neighbourhood map must appear and the
browser console must not contain errors.

Qt and Emscripten version are set at the top of the workflow (`QT_VERSION`,
`EMSDK_VERSION`). Every Qt version needs exactly its Emscripten version, see
the Qt documentation “Qt for WebAssembly”.

### Building locally

Requirements: Qt for WebAssembly (`wasm_singlethread`) with the matching
desktop Qt, e.g. with the Qt Online Installer or
`aqt install-qt all_os wasm 6.12.1 wasm_singlethread --autodesktop -O ~/Qt`,
and the emsdk in the matching version.

```bash
source ~/emsdk/emsdk_env.sh
QT_WASM=~/Qt/6.12.1/wasm_singlethread ./packaging/build-wasm.sh
```

Result: `build/wasm/` and `build/nenergy-web-<version>.tar.gz` (with
pre-compressed `.gz` files for nginx).

### Publishing a new version

1. Increase `NENERGY_VERSION` in `src/common.pri` (and changelog, metainfo,
   man page) and push.
2. On GitHub: *Actions* → *Build* → *Run workflow* → tick
   “GitHub-Release … veröffentlichen” → *Run workflow*.
   (Alternatively with Git: `git tag v1.4.0 && git push origin v1.4.0`.)

The workflow then builds and tests everything and creates the release
`v<version>`. If the version already exists it stops with a message. The
files can be downloaded without login, the newest version always at the same
address:

- `https://github.com/paltenbernd/NEnergy/releases/latest/download/nenergy-web.tar.gz`
- `https://github.com/paltenbernd/NEnergy/releases/latest/download/nginx-nenergy.conf`
- the DEB (`nenergy_<version>_amd64.deb`)

Updating the web version on the server:

```bash
cd /tmp
curl -LO https://github.com/paltenbernd/NEnergy/releases/latest/download/nenergy-web.tar.gz
sudo tar -C /var/www/nenergy -xzf nenergy-web.tar.gz
```

### Serving with nginx

```bash
sudo mkdir -p /var/www/nenergy
sudo tar -C /var/www/nenergy -xzf nenergy-web-1.4.0.tar.gz
sudo cp packaging/nginx-nenergy.conf /etc/nginx/snippets/nenergy.conf
# in the server { ... } block:  include snippets/nenergy.conf;
sudo nginx -t && sudo systemctl reload nginx
```

The application is then available at `https://<server>/nenergy/`. `.wasm`
must be served as `application/wasm`; the configuration sets the types
itself, `/etc/nginx/mime.types` does not have to be changed.

## Translations

```sh
/usr/lib/qt6/bin/lupdate src/core src/app -ts translations/nenergy_de.ts
# edit with Qt Linguist, then build; the .qm file is embedded automatically
```

## Data and settings

### Settings files

A settings file contains everything needed to reproduce a scenario:

```json
{
    "application": "NEnergy",
    "type": "settings",
    "formatVersion": 1,
    "version": "1.3.0",
    "calculation": { "installed_power_kwp": 10, "feed_in_tariff": 0.077, "...": 0 },
    "houses": [
        { "id": "1", "solar_p": 1, "people": 6, "heat_pump": 0, "ev": 0,
          "part_of_grid": true, "provider_price": null, "feed_in_tariff": null,
          "peak_power": null, "roof_tilt": 30, "orientation": "S" }
    ],
    "notifications": { "enabled": true, "simulationFinished": true, "priceThreshold": false,
                       "priceThresholdValue": 0.25, "netFlowFlip": false, "settingsChanged": true },
    "simulation": { "year": 2026 }
}
```

- `calculation` uses the JSON keys of the original backend's configuration,
  `houses` the keys of the original `houses.json` plus `part_of_grid` and the
  per-house values; `null` means “global default”.
- Values are applied on top of the defaults: missing values, values of the
  wrong type or out of range and unknown houses are ignored. Files of other
  programs or of a newer format version are rejected with a message.
- Files are written atomically (`QSaveFile`).
- `SettingsDocument` (`src/core/SettingsDocument.h`) only converts between the
  document and bytes; a web build (Qt for WebAssembly) can read and write the
  bytes with the browser's file dialogs.

### Program preferences

`~/.config/NEnergy/NEnergy.json` keeps only preferences of the program itself:
zoom, animations, window geometry and the last used settings file. They are
kept by a `SettingsStorage` (`src/core/SettingsStorage.h`): the desktop app
uses `JsonFileSettingsStorage`, the tests `MemorySettingsStorage`; a web build
only has to add a storage that keeps the document in the browser (e.g.
`localStorage`/IndexedDB). Groups of version 1.2.0 (calculation,
notifications, …) are removed from this file; the INI file `NEnergy.conf`
and the database `~/.local/share/NEnergy/NEnergy/houses.db` of earlier
versions are no longer used.

### Houses at run time

During a session the houses are kept in an in-memory SQLite database (schema
of the original backend plus the columns for prices and solar system). The
repository can still open database files; older databases are migrated
automatically.

The original application has no login; therefore NEnergy has no
authentication either.

## Code conventions

- Every function is preceded by an English comment that explains its purpose.
- Ownership is expressed exclusively with `std::unique_ptr` / `std::shared_ptr`;
  the code contains no `new`/`delete`. Raw pointers appear only where Qt's API
  prescribes them (event handler parameters, `main`'s `argv`) and never own
  anything. Member widgets are declared parent-before-child, so the smart
  pointers release children before their parents.
- No lambdas: all signal/slot connections use member function pointers.
