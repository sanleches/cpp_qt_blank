#pragma once

#include <memory>

namespace DeviceManager {

class DeviceBackend;
class MainWindow;

class ApplicationController final {
public:
    ApplicationController();
    ~ApplicationController();

    void showMainWindow();

private:
    void wireUi();
    void loadInitialState();

    std::unique_ptr<DeviceBackend> m_backend;
    std::unique_ptr<MainWindow> m_mainWindow;
};

} // namespace DeviceManager
