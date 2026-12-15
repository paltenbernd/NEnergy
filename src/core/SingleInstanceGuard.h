// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QLocalServer>
#include <QObject>
#include <QString>

#include <memory>

namespace NEnergy {

// Makes sure that only one NEnergy window exists per user session. The
// first instance listens on a local socket; a second instance connects,
// asks the first one to raise its window and terminates.
class SingleInstanceGuard : public QObject
{
    Q_OBJECT

public:
    // Creates a guard for the given socket key.
    explicit SingleInstanceGuard(QString key = defaultKey());

    // Releases the local socket.
    ~SingleInstanceGuard() override;

    // Returns the per-user default key ("nenergy-<user>").
    static QString defaultKey();

    // Returns true if this process is the primary instance (and starts
    // listening). Returns false if another instance is already running; that
    // instance has then been asked to activate its window.
    bool tryToRun();

    // Returns true if this process owns the instance socket.
    bool isPrimary() const;

    // Returns the socket key.
    QString key() const;

Q_SIGNALS:
    // Emitted in the primary instance when another start was attempted.
    void activationRequested();

private Q_SLOTS:
    // Reads the message of a connecting secondary instance.
    void handleNewConnection();

private:
    QString m_key;
    std::unique_ptr<QLocalServer> m_server;
};

} // namespace NEnergy
