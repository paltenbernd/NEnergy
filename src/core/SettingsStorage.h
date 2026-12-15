// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QByteArray>
#include <QString>

namespace NEnergy {

// Where the JSON settings document is kept. AppSettings only works with the
// serialized document, so a web build (WebAssembly) can provide a storage that
// writes to the browser (e.g. localStorage or IndexedDB) instead of a file.
class SettingsStorage
{
public:
    // Virtual destructor for deletion through the interface.
    virtual ~SettingsStorage() = default;

    // Returns whether a stored document exists.
    virtual bool exists() const = 0;

    // Returns the stored document (empty if there is none).
    virtual QByteArray load() const = 0;

    // Replaces the stored document; returns false on failure.
    virtual bool save(const QByteArray &document) = 0;

    // Describes the storage location (file name or a symbolic name).
    virtual QString location() const = 0;
};

// Stores the settings document in a file; writes are atomic (QSaveFile).
class JsonFileSettingsStorage : public SettingsStorage
{
public:
    // Uses the given file; missing directories are created when saving.
    explicit JsonFileSettingsStorage(const QString &fileName);

    // Returns whether the file exists.
    bool exists() const override;

    // Reads the whole file.
    QByteArray load() const override;

    // Writes the file atomically.
    bool save(const QByteArray &document) override;

    // Returns the file name.
    QString location() const override;

private:
    QString m_fileName;
};

// Keeps the settings document in memory only (tests, or a session without
// persistent storage).
class MemorySettingsStorage : public SettingsStorage
{
public:
    // Starts with the given document (empty = nothing stored).
    explicit MemorySettingsStorage(const QByteArray &document = QByteArray());

    // Returns whether a document was stored.
    bool exists() const override;

    // Returns the stored document.
    QByteArray load() const override;

    // Stores the document.
    bool save(const QByteArray &document) override;

    // Returns ":memory:".
    QString location() const override;

private:
    QByteArray m_document;
};

#ifdef Q_OS_WASM
// Stores the settings document in the localStorage of the browser (web
// version); the document survives reloading the page.
class LocalStorageSettingsStorage : public SettingsStorage
{
public:
    // Uses the given localStorage key.
    explicit LocalStorageSettingsStorage(const QString &key);

    // Returns whether the key exists.
    bool exists() const override;

    // Returns the stored text.
    QByteArray load() const override;

    // Stores the text under the key.
    bool save(const QByteArray &document) override;

    // Returns "localStorage:<key>".
    QString location() const override;

private:
    QString m_key;
};
#endif

} // namespace NEnergy
