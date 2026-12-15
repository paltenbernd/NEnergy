// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "SettingsStorage.h"

#include <QByteArray>
#include <QJsonObject>
#include <QJsonValue>

#include <memory>

namespace NEnergy {

// Persistent preferences of the program itself: zoom, animations, window
// geometry and the last used settings file. They are one JSON document
// (~/.config/NEnergy/NEnergy.json, in the browser the localStorage) with the
// groups "view", "window" and
// "files", kept by a SettingsStorage, so a web build can replace the file by
// browser storage. The settings of a simulation (calculation parameters,
// houses, notifications, year) are not stored here: the user loads and saves
// them as settings files (SettingsDocument).
class AppSettings
{
public:
    // Version of the JSON layout, stored as "formatVersion".
    static constexpr int FormatVersion = 2;

    // Uses the default JSON file.
    AppSettings();

    // Uses the given storage (e.g. a file in a test directory or memory).
    explicit AppSettings(std::unique_ptr<SettingsStorage> storage);

    // Writes pending changes.
    ~AppSettings();

    // Not copyable: the object owns its storage.
    AppSettings(const AppSettings &) = delete;

    // Not copyable: the object owns its storage.
    AppSettings &operator=(const AppSettings &) = delete;

    // Default JSON file of the application.
    static QString defaultFileName();

    // Returns the settings file that was last loaded or saved (empty if none).
    QString lastSettingsFile() const;

    // Remembers the settings file that was loaded or saved.
    void setLastSettingsFile(const QString &fileName);

    // Returns the stored zoom factor of the view (1.0 = 100 %).
    double zoomFactor() const;

    // Stores the zoom factor of the view.
    void setZoomFactor(double factor);

    // Returns the stored main window geometry.
    QByteArray windowGeometry() const;

    // Stores the main window geometry (Base64 in the JSON document).
    void setWindowGeometry(const QByteArray &geometry);

    // Returns whether the season animations are enabled.
    bool seasonAnimations() const;

    // Enables or disables the season animations.
    void setSeasonAnimations(bool enabled);

    // Returns whether the energy flow animations are enabled.
    bool energyAnimations() const;

    // Enables or disables the energy flow animations.
    void setEnergyAnimations(bool enabled);

    // Writes pending changes to the storage; returns false on failure.
    bool sync();

    // Returns the storage location (file name).
    QString fileName() const;

    // Returns the whole settings document (e.g. for export).
    QJsonObject toJson() const;

    // Returns the settings document as indented JSON text.
    QByteArray toJsonText() const;

private:
    // Reads the document from the storage; invalid JSON gives defaults.
    void load();

    // Returns a value of a group (undefined if missing).
    QJsonValue value(const QString &group, const QString &key) const;

    // Sets a value of a group and marks the document as changed.
    void setValue(const QString &group, const QString &key, const QJsonValue &value);

    // Reads a number; non-numeric values give the default.
    double number(const QString &group, const QString &key, double defaultValue) const;

    // Reads a flag; non-boolean values give the default.
    bool flag(const QString &group, const QString &key, bool defaultValue) const;

    std::unique_ptr<SettingsStorage> m_storage;
    QJsonObject m_document;
    bool m_dirty = false;
};

} // namespace NEnergy
