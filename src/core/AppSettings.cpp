// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "AppSettings.h"

#include "AppInfo.h"

#include <QDir>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QStandardPaths>
#include <QStringList>
#include <QtGlobal>


namespace NEnergy {

namespace {

const QString ViewGroup = QStringLiteral("view");
const QString WindowGroup = QStringLiteral("window");
const QString FilesGroup = QStringLiteral("files");

} // namespace

// Returns the storage of the program preferences: a JSON file on the
// desktop, the localStorage of the browser in the web version.
static std::unique_ptr<SettingsStorage> defaultStorage()
{
#ifdef Q_OS_WASM
    return std::make_unique<LocalStorageSettingsStorage>(QStringLiteral("NEnergy.preferences"));
#else
    return std::make_unique<JsonFileSettingsStorage>(AppSettings::defaultFileName());
#endif
}

// Opens the default storage.
AppSettings::AppSettings()
    : AppSettings(defaultStorage())
{
}

// Takes ownership of the given storage and loads the document.
AppSettings::AppSettings(std::unique_ptr<SettingsStorage> storage)
    : m_storage(std::move(storage))
{
    load();
}

// Saves unsaved changes when the object goes away.
AppSettings::~AppSettings()
{
    sync();
}

// ~/.config/NEnergy/NEnergy.json (program preferences only).
QString AppSettings::defaultFileName()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation))
        .filePath(AppInfo::name() + QStringLiteral("/") + AppInfo::name() + QStringLiteral(".json"));
}

// Reads the last used settings file.
QString AppSettings::lastSettingsFile() const
{
    return value(FilesGroup, QStringLiteral("lastSettingsFile")).toString();
}

// Writes the last used settings file.
void AppSettings::setLastSettingsFile(const QString &fileName)
{
    setValue(FilesGroup, QStringLiteral("lastSettingsFile"), fileName);
}

// Parses the stored document; anything that is not a JSON object is replaced
// by the defaults on the next save.
void AppSettings::load()
{
    m_document = QJsonObject();
    if (!m_storage->exists()) {
        return;
    }
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(m_storage->load(), &error);
    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        qWarning("NEnergy: invalid settings file %s (%s), using defaults", qPrintable(m_storage->location()),
                 qPrintable(error.errorString()));
        return;
    }
    // Only the groups of the program preferences are kept; values of earlier
    // versions (calculation, notifications, ...) now live in settings files.
    const QJsonObject stored = document.object();
    for (const QString &group : {ViewGroup, WindowGroup, FilesGroup}) {
        if (stored.value(group).isObject()) {
            m_document.insert(group, stored.value(group));
        }
    }
    // Removing outdated groups counts as a change, so they disappear on save.
    const QStringList known{ViewGroup, WindowGroup, FilesGroup, QStringLiteral("application"),
                            QStringLiteral("formatVersion")};
    for (const QString &key : stored.keys()) {
        if (!known.contains(key)) {
            m_dirty = true;
        }
    }
}

// Looks up group and key.
QJsonValue AppSettings::value(const QString &group, const QString &key) const
{
    return m_document.value(group).toObject().value(key);
}

// Replaces the value inside its group object.
void AppSettings::setValue(const QString &group, const QString &key, const QJsonValue &value)
{
    QJsonObject groupObject = m_document.value(group).toObject();
    if (groupObject.value(key) == value) {
        return;
    }
    groupObject.insert(key, value);
    m_document.insert(group, groupObject);
    m_dirty = true;
}

// Numbers only; strings or booleans are treated as missing.
double AppSettings::number(const QString &group, const QString &key, double defaultValue) const
{
    const QJsonValue stored = value(group, key);
    return stored.isDouble() ? stored.toDouble() : defaultValue;
}

// Booleans only; other types are treated as missing.
bool AppSettings::flag(const QString &group, const QString &key, bool defaultValue) const
{
    const QJsonValue stored = value(group, key);
    return stored.isBool() ? stored.toBool() : defaultValue;
}

// Reads the zoom factor (default 1.0).
double AppSettings::zoomFactor() const
{
    return number(ViewGroup, QStringLiteral("zoom"), 1.0);
}

// Writes the zoom factor.
void AppSettings::setZoomFactor(double factor)
{
    setValue(ViewGroup, QStringLiteral("zoom"), factor);
}

// Reads the saved window geometry (Base64 text in the document).
QByteArray AppSettings::windowGeometry() const
{
    return QByteArray::fromBase64(value(WindowGroup, QStringLiteral("geometry")).toString().toLatin1());
}

// Writes the window geometry as Base64 text.
void AppSettings::setWindowGeometry(const QByteArray &geometry)
{
    setValue(WindowGroup, QStringLiteral("geometry"), QString::fromLatin1(geometry.toBase64()));
}

// Reads the season animation flag (default off, as in the original).
bool AppSettings::seasonAnimations() const
{
    return flag(ViewGroup, QStringLiteral("seasonAnimations"), false);
}

// Writes the season animation flag.
void AppSettings::setSeasonAnimations(bool enabled)
{
    setValue(ViewGroup, QStringLiteral("seasonAnimations"), enabled);
}

// Reads the energy animation flag (default off, as in the original).
bool AppSettings::energyAnimations() const
{
    return flag(ViewGroup, QStringLiteral("energyAnimations"), false);
}

// Writes the energy animation flag.
void AppSettings::setEnergyAnimations(bool enabled)
{
    setValue(ViewGroup, QStringLiteral("energyAnimations"), enabled);
}

// Saves the document if it changed since the last save.
bool AppSettings::sync()
{
    if (!m_dirty) {
        return true;
    }
    if (!m_storage->save(toJsonText())) {
        qWarning("NEnergy: settings could not be saved to %s", qPrintable(m_storage->location()));
        return false;
    }
    m_dirty = false;
    return true;
}

// Returns the storage location.
QString AppSettings::fileName() const
{
    return m_storage->location();
}

// Adds the application name and the layout version to the values.
QJsonObject AppSettings::toJson() const
{
    QJsonObject document = m_document;
    document.insert(QStringLiteral("application"), AppInfo::name());
    document.insert(QStringLiteral("formatVersion"), FormatVersion);
    return document;
}

// Indented UTF-8 JSON text.
QByteArray AppSettings::toJsonText() const
{
    return QJsonDocument(toJson()).toJson(QJsonDocument::Indented);
}

} // namespace NEnergy
