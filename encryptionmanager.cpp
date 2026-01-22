#include "EncryptionManager.h"
#include <QByteArray>

EncryptionManager* EncryptionManager::instance = nullptr;

EncryptionManager::EncryptionManager() {
    // В реальном приложении ключ должен быть сложнее или вводиться пользователем
    secretKey = "SuperSecretMasterKey";
}

EncryptionManager* EncryptionManager::getInstance() {
    if (instance == nullptr) {
        instance = new EncryptionManager();
    }
    return instance;
}

QString EncryptionManager::encrypt(const QString &input) {
    QByteArray data = input.toUtf8();
    QByteArray key = secretKey.toUtf8();
    QByteArray output = data;

    for (int i = 0; i < data.size(); ++i) {
        output[i] = data[i] ^ key[i % key.size()];
    }
    return QString(output.toBase64());
}

QString EncryptionManager::decrypt(const QString &input) {
    QByteArray data = QByteArray::fromBase64(input.toUtf8());
    QByteArray key = secretKey.toUtf8();
    QByteArray output = data;

    for (int i = 0; i < data.size(); ++i) {
        output[i] = data[i] ^ key[i % key.size()];
    }
    return QString(output);
}
