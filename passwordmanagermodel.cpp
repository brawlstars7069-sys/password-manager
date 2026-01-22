#include "PasswordManagerModel.h"
#include "EncryptionManager.h"
#include <QRegularExpression>

PasswordManagerModel::PasswordManagerModel() {
    storage = new SecureStorageProxy("passwords.json");
}

PasswordManagerModel::~PasswordManagerModel() {
    delete storage;
}

void PasswordManagerModel::addEntry(const QString &service, const QString &login, const QString &rawPassword) {
    QString encrypted = EncryptionManager::getInstance()->encrypt(rawPassword);
    PasswordEntry entry(service, login, encrypted);
    entries.append(entry);
}

void PasswordManagerModel::removeEntry(int index) {
    if (index >= 0 && index < entries.size()) {
        entries.removeAt(index);
    }
}

QList<PasswordEntry> PasswordManagerModel::search(const QString &query) {
    if (query.isEmpty()) return entries;

    QList<PasswordEntry> result;
    for (const auto &entry : entries) {
        if (entry.service.contains(query, Qt::CaseInsensitive)) {
            result.append(entry);
        }
    }
    return result;
}

const QList<PasswordEntry>& PasswordManagerModel::getAllEntries() const {
    return entries;
}

bool PasswordManagerModel::saveToDisk() {
    return storage->save(entries);
}

bool PasswordManagerModel::loadFromDisk(const QString &masterPassword) {
    if (masterPassword == "admin") {
        storage->authenticate(true);
        entries = storage->load();
        return true;
    } else {
        storage->authenticate(false);
        return false;
    }
}

bool PasswordManagerModel::isStorageUnlocked() const {
    return storage->isAuth();
}

QString PasswordManagerModel::getDecryptedPassword(int index) {
    if (index >= 0 && index < entries.size()) {
        return EncryptionManager::getInstance()->decrypt(entries[index].encryptedPassword);
    }
    return "";
}

QString PasswordManagerModel::checkStrength(const QString& password) {
    int score = 0;
    if (password.length() >= 8) score++;
    if (password.contains(QRegularExpression("[0-9]"))) score++;
    if (password.contains(QRegularExpression("[A-Z]"))) score++;
    if (password.contains(QRegularExpression("[!@#$%^&*]"))) score++;

    switch(score) {
    case 0: case 1: return "Слабый";
    case 2: return "Средний";
    case 3: return "Хороший";
    case 4: return "Отличный";
    default: return "Неизвестно";
    }
}
