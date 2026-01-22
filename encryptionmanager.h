#ifndef ENCRYPTIONMANAGER_H
#define ENCRYPTIONMANAGER_H

#include <QString>

// PATTERN: SINGLETON
class EncryptionManager {
private:
    static EncryptionManager* instance;
    QString secretKey;

    EncryptionManager();

public:
    EncryptionManager(const EncryptionManager&) = delete;
    EncryptionManager& operator=(const EncryptionManager&) = delete;

    static EncryptionManager* getInstance();

    QString encrypt(const QString &input);
    QString decrypt(const QString &input);
};

#endif // ENCRYPTIONMANAGER_H
