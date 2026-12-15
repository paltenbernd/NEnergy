// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SingleInstanceGuard.h"

#include <QCryptographicHash>
#include <QLocalSocket>

namespace NEnergy {

namespace {

const QByteArray ActivateMessage = QByteArrayLiteral("activate\n");

} // namespace

// Stores the key; nothing is opened before tryToRun().
SingleInstanceGuard::SingleInstanceGuard(QString key)
    : m_key(std::move(key))
{
}

// Closes the server so the socket file is removed.
SingleInstanceGuard::~SingleInstanceGuard()
{
    if (m_server) {
        m_server->close();
    }
}

// Derives a short, file-system safe key from the user name.
QString SingleInstanceGuard::defaultKey()
{
    QString user = qEnvironmentVariable("USER");
    if (user.isEmpty()) {
        user = qEnvironmentVariable("LOGNAME");
    }
    const QByteArray hash = QCryptographicHash::hash(user.toUtf8(), QCryptographicHash::Sha1).toHex().left(12);
    return QStringLiteral("nenergy-") + QString::fromLatin1(hash);
}

// Tries to reach a running instance first; otherwise becomes the primary one.
bool SingleInstanceGuard::tryToRun()
{
    if (m_server) {
        return true;
    }
    {
        QLocalSocket socket;
        socket.connectToServer(m_key);
        if (socket.waitForConnected(300)) {
            socket.write(ActivateMessage);
            socket.flush();
            socket.waitForBytesWritten(300);
            socket.disconnectFromServer();
            return false;
        }
    }
    // No instance answered: remove a stale socket left by a crashed process.
    QLocalServer::removeServer(m_key);
    m_server = std::make_unique<QLocalServer>();
    m_server->setSocketOptions(QLocalServer::UserAccessOption);
    connect(m_server.get(), &QLocalServer::newConnection, this, &SingleInstanceGuard::handleNewConnection);
    if (!m_server->listen(m_key)) {
        // Running without the guard is better than not running at all.
        m_server.reset();
    }
    return true;
}

// The primary instance owns a listening server.
bool SingleInstanceGuard::isPrimary() const
{
    return m_server && m_server->isListening();
}

// Returns the socket key.
QString SingleInstanceGuard::key() const
{
    return m_key;
}

// Accepts all pending connections and emits activationRequested() for each
// valid activation message.
void SingleInstanceGuard::handleNewConnection()
{
    while (m_server && m_server->hasPendingConnections()) {
        std::unique_ptr<QLocalSocket> socket(m_server->nextPendingConnection());
        if (!socket) {
            break;
        }
        if (socket->bytesAvailable() < ActivateMessage.size()) {
            socket->waitForReadyRead(300);
        }
        const QByteArray message = socket->readAll();
        socket->disconnectFromServer();
        if (message.startsWith(ActivateMessage.trimmed())) {
            Q_EMIT activationRequested();
        }
    }
}

} // namespace NEnergy
