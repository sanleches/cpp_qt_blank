#pragma once

#include <memory>

namespace MyProject {

class MainWindow;

class ApplicationController {
public:
    ApplicationController();
    ~ApplicationController();
    void showMainWindow();

private:
    std::unique_ptr<MainWindow> m_mainWindow;
};

} // namespace MyProject
