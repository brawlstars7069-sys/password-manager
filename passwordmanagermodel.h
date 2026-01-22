#ifndef PASSWORDMANAGERMODEL_H
#define PASSWORDMANAGERMODEL_H

#include <QList>
#include <QString>
#include "PasswordEntry.h"
#include "Storage.h"

class PasswordManagerModel {
private:
    QList<PasswordEntry> entries;
    SecureStorageProxy* storage;

public:
    PasswordManagerModel();
    ~PasswordManagerModel();

    void addEntry(const QString &service, const QString &login, const QString &rawPassword);
    void removeEntry(int index);
    QList<PasswordEntry> search(const QString &query);
    const QList<PasswordEntry>& getAllEntries() const;

    bool saveToDisk();
    bool loadFromDisk(const QString &masterPassword);
    bool isStorageUnlocked() const;

    QString getDecryptedPassword(int index);
    QString checkStrength(const QString& password);
};

#endif // PASSWORDMANAGERMODEL_H
