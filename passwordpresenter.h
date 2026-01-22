#ifndef PASSWORDPRESENTER_H
#define PASSWORDPRESENTER_H

#include <QObject>
#include "MainWindow.h"
#include "PasswordManagerModel.h"
#include "PasswordGenerators.h"

class PasswordPresenter : public QObject {
    Q_OBJECT

private:
    MainWindow *view;
    PasswordManagerModel *model;
    GeneratorContext *generatorContext;

public:
    PasswordPresenter(MainWindow *v, PasswordManagerModel *m);
    ~PasswordPresenter();

private:
    void connectSignals();
    void refreshView();

private slots:
    void onGenerateClicked();
    void onAddClicked();
    void onDeleteClicked();
    void onSearchChanged();
    void onPasswordInputChanged(const QString &text);
    void onSaveClicked();
    void onLoadClicked();
    void onCopyClicked();
};

#endif // PASSWORDPRESENTER_H
