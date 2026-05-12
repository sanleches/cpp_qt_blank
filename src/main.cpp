#include <QtWidgets/QApplication>

#include <MyProject/ApplicationController.hpp>
#include <MyProject/public.hpp>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(MyProject::applicationName());
    QApplication::setApplicationVersion(MyProject::applicationVersion());

    MyProject::ApplicationController controller;
    controller.showMainWindow();

    return app.exec();
}
