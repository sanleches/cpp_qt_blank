#include <MyProject/ApplicationController.hpp>
#include <MyProject/MainWindow.hpp>

namespace MyProject {

ApplicationController::ApplicationController() : m_mainWindow(std::make_unique<MainWindow>()) {}

ApplicationController::~ApplicationController() = default;

void ApplicationController::showMainWindow() {
    if (m_mainWindow) {
        m_mainWindow->show();
    }
}

} // namespace MyProject
