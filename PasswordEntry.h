#ifndef PASSWORDENTRY_H
#define PASSWORDENTRY_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

// Класс, представляющий одну запись пароля
class PasswordEntry {
public:
    QString service;
    QString login;
    QString encryptedPassword;
    QString createdDate;

    PasswordEntry() {}
    PasswordEntry(const QString &s, const QString &l, const QString &p)
        : service(s), login(l), encryptedPassword(p) {
        createdDate = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm");
    }

    QJsonObject toJson() const {
        QJsonObject json;
        json["service"] = service;
        json["login"] = login;
        json["password"] = encryptedPassword;
        json["date"] = createdDate;
        return json;
    }

    static PasswordEntry fromJson(const QJsonObject &json) {
        PasswordEntry entry;
        entry.service = json["service"].toString();
        entry.login = json["login"].toString();
        entry.encryptedPassword = json["password"].toString();
        entry.createdDate = json["date"].toString();
        return entry;
    }
};

#endif // PASSWORDENTRY_H
