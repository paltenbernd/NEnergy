// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SettingsStorage.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

#ifdef Q_OS_WASM
#include <emscripten/val.h>

#include <string>
#endif

namespace NEnergy {

// Remembers the file name.
JsonFileSettingsStorage::JsonFileSettingsStorage(const QString &fileName)
    : m_fileName(fileName)
{
}

// Checks whether the file is present.
bool JsonFileSettingsStorage::exists() const
{
    return QFileInfo::exists(m_fileName);
}

// Reads the file; an unreadable file yields an empty document.
QByteArray JsonFileSettingsStorage::load() const
{
    QFile file(m_fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        return QByteArray();
    }
    return file.readAll();
}

// Creates the directory and replaces the file atomically.
bool JsonFileSettingsStorage::save(const QByteArray &document)
{
    if (!QDir().mkpath(QFileInfo(m_fileName).absolutePath())) {
        return false;
    }
    QSaveFile file(m_fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    if (file.write(document) != document.size()) {
        file.cancelWriting();
        return false;
    }
    return file.commit();
}

// Returns the file name.
QString JsonFileSettingsStorage::location() const
{
    return m_fileName;
}

// Stores the initial document.
MemorySettingsStorage::MemorySettingsStorage(const QByteArray &document)
    : m_document(document)
{
}

// A document exists once something was stored.
bool MemorySettingsStorage::exists() const
{
    return !m_document.isEmpty();
}

// Returns the document.
QByteArray MemorySettingsStorage::load() const
{
    return m_document;
}

// Replaces the document.
bool MemorySettingsStorage::save(const QByteArray &document)
{
    m_document = document;
    return true;
}

// Symbolic location of the in-memory storage.
QString MemorySettingsStorage::location() const
{
    return QStringLiteral(":memory:");
}

#ifdef Q_OS_WASM
namespace {

// Returns window.localStorage (undefined if the browser blocks it).
emscripten::val localStorage()
{
    return emscripten::val::global("localStorage");
}

} // namespace

// Remembers the key.
LocalStorageSettingsStorage::LocalStorageSettingsStorage(const QString &key)
    : m_key(key)
{
}

// getItem() returns null for a missing key.
bool LocalStorageSettingsStorage::exists() const
{
    const emscripten::val storage = localStorage();
    if (storage.isUndefined() || storage.isNull()) {
        return false;
    }
    return !storage.call<emscripten::val>("getItem", m_key.toStdString()).isNull();
}

// Reads the stored UTF-8 text.
QByteArray LocalStorageSettingsStorage::load() const
{
    if (!exists()) {
        return QByteArray();
    }
    const std::string text = localStorage().call<emscripten::val>("getItem", m_key.toStdString()).as<std::string>();
    return QByteArray::fromStdString(text);
}

// Writes the text with setItem().
bool LocalStorageSettingsStorage::save(const QByteArray &document)
{
    const emscripten::val storage = localStorage();
    if (storage.isUndefined() || storage.isNull()) {
        return false;
    }
    storage.call<void>("setItem", m_key.toStdString(), document.toStdString());
    return true;
}

// Symbolic location for messages.
QString LocalStorageSettingsStorage::location() const
{
    return QStringLiteral("localStorage:") + m_key;
}
#endif

} // namespace NEnergy
