#include "PasswordPresenter.h"
#include <QClipboard>
#include <QApplication>

PasswordPresenter::PasswordPresenter(MainWindow *v, PasswordManagerModel *m)
    : view(v), model(m)
{
    generatorContext = new GeneratorContext();
    connectSignals();
    refreshView();
}

PasswordPresenter::~PasswordPresenter() {
    delete generatorContext;
}

void PasswordPresenter::connectSignals() {
    connect(view->getGenerateBtn(), &QPushButton::clicked, this, &PasswordPresenter::onGenerateClicked);
    connect(view->getAddBtn(), &QPushButton::clicked, this, &PasswordPresenter::onAddClicked);
    connect(view->getDeleteBtn(), &QPushButton::clicked, this, &PasswordPresenter::onDeleteClicked);
    connect(view->getSearchEdit(), &QLineEdit::textChanged, this, &PasswordPresenter::onSearchChanged);
    connect(view->getPasswordEdit(), &QLineEdit::textChanged, this, &PasswordPresenter::onPasswordInputChanged);
    connect(view->getSaveBtn(), &QPushButton::clicked, this, &PasswordPresenter::onSaveClicked);
    connect(view->getLoadBtn(), &QPushButton::clicked, this, &PasswordPresenter::onLoadClicked);
    connect(view->getCopyBtn(), &QPushButton::clicked, this, &PasswordPresenter::onCopyClicked);
}

void PasswordPresenter::refreshView() {
    QString query = view->getSearchQuery();
    view->showEntries(model->search(query));
}

void PasswordPresenter::onGenerateClicked() {
    if (view->isComplexGeneratorSelected()) {
        generatorContext->setStrategy(new ComplexStrategy());
    } else {
        generatorContext->setStrategy(new AlphanumericStrategy());
    }

    QString pass = generatorContext->executeStrategy(view->getPasswordLength());
    view->setPasswordInput(pass);
}

void PasswordPresenter::onAddClicked() {
    QString service = view->getServiceInput();
    QString login = view->getLoginInput();
    QString pass = view->getPasswordInput();

    if (service.isEmpty() || pass.isEmpty()) {
        view->showMessage("Ошибка", "Сервис и пароль не могут быть пустыми!");
        return;
    }

    model->addEntry(service, login, pass);
    view->clearInputs();
    refreshView();
}

void PasswordPresenter::onDeleteClicked() {
    int index = view->getSelectedEntryIndex();
    if (index < 0) return;

    if (!view->getSearchQuery().isEmpty()) {
        view->showMessage("Внимание", "Удаление доступно только без активного фильтра поиска.");
        return;
    }

    model->removeEntry(index);
    refreshView();
}

void PasswordPresenter::onSearchChanged() {
    refreshView();
}

void PasswordPresenter::onPasswordInputChanged(const QString &text) {
    QString strength = model->checkStrength(text);
    view->updateStrengthLabel(strength);
}

void PasswordPresenter::onSaveClicked() {
    if (model->saveToDisk()) {
        view->showMessage("Успех", "База паролей сохранена.");
    } else {
        view->showMessage("Ошибка", "Не удалось сохранить файл.");
    }
}

void PasswordPresenter::onLoadClicked() {
    if (model->isStorageUnlocked()) {
        view->showMessage("Info", "База уже загружена.");
        return;
    }

    QString masterPass = view->askMasterPassword();
    if (masterPass.isEmpty()) return;

    bool success = model->loadFromDisk(masterPass);
    if (success) {
        view->showMessage("Успех", "База успешно загружена и расшифрована.");
        refreshView();
    } else {
        view->showMessage("Ошибка", "Неверный мастер-пароль или файл не найден.");
    }
}

void PasswordPresenter::onCopyClicked() {
    int index = view->getSelectedEntryIndex();
    if (index < 0) return;

    if (!view->getSearchQuery().isEmpty()) {
        view->showMessage("Внимание", "Копирование работает корректно только без фильтра.");
        return;
    }

    QString decrypted = model->getDecryptedPassword(index);
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(decrypted);
    view->showMessage("Буфер обмена", "Пароль скопирован!");
}
