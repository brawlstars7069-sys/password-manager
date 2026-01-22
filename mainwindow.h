#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QRadioButton>
#include "IPasswordView.h"

class MainWindow : public QMainWindow, public IPasswordView {
    Q_OBJECT

private:
    QTableWidget *tableWidget;
    QLineEdit *searchEdit;
    QLineEdit *serviceEdit;
    QLineEdit *loginEdit;
    QLineEdit *passwordEdit;
    QLabel *strengthLabel;

    QSpinBox *lengthSpinBox;
    QRadioButton *radioSimple;
    QRadioButton *radioComplex;

    QPushButton *generateBtn;
    QPushButton *addBtn;
    QPushButton *deleteBtn;
    QPushButton *saveBtn;
    QPushButton *loadBtn;
    QPushButton *copyPassBtn;

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void setupUI();

    // IPasswordView interface
    void showEntries(const QList<PasswordEntry>& entries) override;
    void showMessage(const QString& title, const QString& msg) override;
    QString getServiceInput() const override;
    QString getLoginInput() const override;
    QString getPasswordInput() const override;
    void setPasswordInput(const QString& pass) override;
    void clearInputs() override;
    int getSelectedEntryIndex() const override;
    QString getSearchQuery() const override;
    int getPasswordLength() const override;
    bool isComplexGeneratorSelected() const override;
    void updateStrengthLabel(const QString& strength) override;
    QString askMasterPassword() override;

    // Геттеры для презентера
    QPushButton* getGenerateBtn() const { return generateBtn; }
    QPushButton* getAddBtn() const { return addBtn; }
    QPushButton* getDeleteBtn() const { return deleteBtn; }
    QPushButton* getSaveBtn() const { return saveBtn; }
    QPushButton* getLoadBtn() const { return loadBtn; }
    QPushButton* getCopyBtn() const { return copyPassBtn; }
    QLineEdit* getSearchEdit() const { return searchEdit; }
    QLineEdit* getPasswordEdit() const { return passwordEdit; }
};

#endif // MAINWINDOW_H
