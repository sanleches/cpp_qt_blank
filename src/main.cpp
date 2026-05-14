#include <DeviceManager/ApplicationController.hpp>
#include <DeviceManager/app/AppInfo.hpp>

#include <QApplication>

int main(int argc, char *argv[]) {
    Q_INIT_RESOURCE(resources);

    QApplication app(argc, argv);
    QApplication::setApplicationName(DeviceManager::applicationName());
    QApplication::setApplicationVersion(DeviceManager::applicationVersion());

    DeviceManager::ApplicationController controller;
    controller.showMainWindow();

    return app.exec();
}
