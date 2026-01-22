#ifndef IPASSWORDVIEW_H
#define IPASSWORDVIEW_H

#include <QList>
#include <QString>
#include "PasswordEntry.h"

class IPasswordView {
public:
    virtual ~IPasswordView() {}
    virtual void showEntries(const QList<PasswordEntry>& entries) = 0;
    virtual void showMessage(const QString& title, const QString& msg) = 0;
    virtual QString getServiceInput() const = 0;
    virtual QString getLoginInput() const = 0;
    virtual QString getPasswordInput() const = 0;
    virtual void setPasswordInput(const QString& pass) = 0;
    virtual void clearInputs() = 0;
    virtual int getSelectedEntryIndex() const = 0;
    virtual QString getSearchQuery() const = 0;
    virtual int getPasswordLength() const = 0;
    virtual bool isComplexGeneratorSelected() const = 0;
    virtual void updateStrengthLabel(const QString& strength) = 0;
    virtual QString askMasterPassword() = 0;
};

#endif // IPASSWORDVIEW_H
