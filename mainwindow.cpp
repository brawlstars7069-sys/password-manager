#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Qt Password Manager (MVP + Patterns)");
    resize(900, 600);
    setupUI();
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Верхняя панель
    QHBoxLayout *topLayout = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Поиск по сервису...");
    loadBtn = new QPushButton("Загрузить базу (Login)");
    saveBtn = new QPushButton("Сохранить базу");

    topLayout->addWidget(new QLabel("Поиск:"));
    topLayout->addWidget(searchEdit);
    topLayout->addWidget(loadBtn);
    topLayout->addWidget(saveBtn);
    mainLayout->addLayout(topLayout);

    // Таблица
    tableWidget = new QTableWidget();
    tableWidget->setColumnCount(4);
    tableWidget->setHorizontalHeaderLabels({"Сервис", "Логин", "Пароль (Шифр)", "Дата"});
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    mainLayout->addWidget(tableWidget);

    // Действия
    QHBoxLayout *tableActionsLayout = new QHBoxLayout();
    copyPassBtn = new QPushButton("Копировать пароль");
    deleteBtn = new QPushButton("Удалить запись");
    tableActionsLayout->addWidget(copyPassBtn);
    tableActionsLayout->addWidget(deleteBtn);
    tableActionsLayout->addStretch();
    mainLayout->addLayout(tableActionsLayout);

    // Нижняя панель
    QHBoxLayout *bottomLayout = new QHBoxLayout();

    // Генератор
    QGroupBox *genGroup = new QGroupBox("Генератор паролей");
    QVBoxLayout *genLayout = new QVBoxLayout(genGroup);

    QHBoxLayout *lenLayout = new QHBoxLayout();
    lenLayout->addWidget(new QLabel("Длина:"));
    lengthSpinBox = new QSpinBox();
    lengthSpinBox->setRange(4, 64);
    lengthSpinBox->setValue(12);
    lenLayout->addWidget(lengthSpinBox);
    genLayout->addLayout(lenLayout);

    radioSimple = new QRadioButton("Буквы+Цифры");
    radioComplex = new QRadioButton("Сложный (+Символы)");
    radioComplex->setChecked(true);
    genLayout->addWidget(radioSimple);
    genLayout->addWidget(radioComplex);

    generateBtn = new QPushButton("Сгенерировать");
    genLayout->addWidget(generateBtn);
    bottomLayout->addWidget(genGroup, 1);

    // Добавление
    QGroupBox *addGroup = new QGroupBox("Новая запись");
    QFormLayout *formLayout = new QFormLayout(addGroup);

    serviceEdit = new QLineEdit();
    loginEdit = new QLineEdit();
    passwordEdit = new QLineEdit();
    strengthLabel = new QLabel("N/A");
    addBtn = new QPushButton("Добавить в список");

    formLayout->addRow("Сервис:", serviceEdit);
    formLayout->addRow("Логин:", loginEdit);
    formLayout->addRow("Пароль:", passwordEdit);
    formLayout->addRow("Сила:", strengthLabel);
    formLayout->addRow(addBtn);

    bottomLayout->addWidget(addGroup, 2);
    mainLayout->addLayout(bottomLayout);
}

void MainWindow::showEntries(const QList<PasswordEntry>& entries) {
    tableWidget->setRowCount(0);
    for (const auto& entry : entries) {
        int row = tableWidget->rowCount();
        tableWidget->insertRow(row);
        tableWidget->setItem(row, 0, new QTableWidgetItem(entry.service));
        tableWidget->setItem(row, 1, new QTableWidgetItem(entry.login));
        tableWidget->setItem(row, 2, new QTableWidgetItem(entry.encryptedPassword));
        tableWidget->setItem(row, 3, new QTableWidgetItem(entry.createdDate));
    }
}

void MainWindow::showMessage(const QString& title, const QString& msg) {
    QMessageBox::information(this, title, msg);
}

QString MainWindow::getServiceInput() const { return serviceEdit->text(); }
QString MainWindow::getLoginInput() const { return loginEdit->text(); }
QString MainWindow::getPasswordInput() const { return passwordEdit->text(); }
void MainWindow::setPasswordInput(const QString& pass) { passwordEdit->setText(pass); }

void MainWindow::clearInputs() {
    serviceEdit->clear();
    loginEdit->clear();
    passwordEdit->clear();
    strengthLabel->setText("N/A");
}

int MainWindow::getSelectedEntryIndex() const {
    return tableWidget->currentRow();
}

QString MainWindow::getSearchQuery() const { return searchEdit->text(); }
int MainWindow::getPasswordLength() const { return lengthSpinBox->value(); }
bool MainWindow::isComplexGeneratorSelected() const { return radioComplex->isChecked(); }

void MainWindow::updateStrengthLabel(const QString& strength) {
    strengthLabel->setText(strength);
    if (strength == "Отличный") strengthLabel->setStyleSheet("color: green; font-weight: bold;");
    else if (strength == "Слабый") strengthLabel->setStyleSheet("color: red;");
    else strengthLabel->setStyleSheet("color: black;");
}

QString MainWindow::askMasterPassword() {
    bool ok;
    QString text = QInputDialog::getText(this, "Аутентификация",
                                         "Введите мастер-пароль (admin):", QLineEdit::Password,
                                         "", &ok);
    return ok ? text : QString();
}
