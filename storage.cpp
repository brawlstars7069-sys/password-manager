#include "Storage.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>

// --- JsonFileStorage ---

JsonFileStorage::JsonFileStorage(const QString& fname) : filename(fname) {}

bool JsonFileStorage::save(const QList<PasswordEntry>& entries) {
    QJsonArray array;
    for (const auto& entry : entries) {
        array.append(entry.toJson());
    }
    QJsonDocument doc(array);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(doc.toJson());
    file.close();
    return true;
}

QList<PasswordEntry> JsonFileStorage::load() {
    QList<PasswordEntry> entries;
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return entries;

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonArray array = doc.array();

    for (const auto& val : array) {
        entries.append(PasswordEntry::fromJson(val.toObject()));
    }
    file.close();
    return entries;
}

// --- SecureStorageProxy ---

SecureStorageProxy::SecureStorageProxy(const QString& filename) {
    realStorage = new JsonFileStorage(filename);
    isAuthenticated = false;
}

SecureStorageProxy::~SecureStorageProxy() {
    delete realStorage;
}

bool SecureStorageProxy::save(const QList<PasswordEntry>& entries) {
    // Сохранение разрешаем всегда
    return realStorage->save(entries);
}

QList<PasswordEntry> SecureStorageProxy::load() {
    if (!isAuthenticated) {
        qDebug() << "Access denied by Proxy: Not authenticated.";
        return QList<PasswordEntry>();
    }
    qDebug() << "Access granted by Proxy.";
    return realStorage->load();
}

void SecureStorageProxy::authenticate(bool status) {
    isAuthenticated = status;
}

bool SecureStorageProxy::isAuth() const {
    return isAuthenticated;
}
