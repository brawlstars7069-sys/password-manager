#include <QApplication>
#include "MainWindow.h"
#include "PasswordManagerModel.h"
#include "PasswordPresenter.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    PasswordManagerModel model;
    MainWindow window;
    PasswordPresenter presenter(&window, &model);

    window.show();

    return app.exec();
}
