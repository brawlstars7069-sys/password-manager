#ifndef STORAGE_H
#define STORAGE_H

#include <QList>
#include <QString>
#include "PasswordEntry.h"

// PATTERN: PROXY

// Интерфейс хранилища
class IStorage {
public:
    virtual ~IStorage() {}
    virtual bool save(const QList<PasswordEntry>& entries) = 0;
    virtual QList<PasswordEntry> load() = 0;
};

// Реальное хранилище
class JsonFileStorage : public IStorage {
private:
    QString filename;
public:
    JsonFileStorage(const QString& fname);
    bool save(const QList<PasswordEntry>& entries) override;
    QList<PasswordEntry> load() override;
};

// Прокси
class SecureStorageProxy : public IStorage {
private:
    JsonFileStorage* realStorage;
    bool isAuthenticated;

public:
    SecureStorageProxy(const QString& filename);
    ~SecureStorageProxy();

    bool save(const QList<PasswordEntry>& entries) override;
    QList<PasswordEntry> load() override;

    void authenticate(bool status);
    bool isAuth() const;
};

#endif // STORAGE_H
