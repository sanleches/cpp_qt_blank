#pragma once

#include <QMainWindow>

class QListWidget;
class QStackedWidget;

namespace DeviceManager {

class DevicePage;
class EventLogWidget;
class InstallerPage;
class OverviewPage;
class ProfilesPage;
class SettingsPage;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    OverviewPage *overviewPage() const;
    InstallerPage *installerPage() const;
    ProfilesPage *profilesPage() const;
    DevicePage *devicePage() const;
    SettingsPage *settingsPage() const;
    EventLogWidget *eventLog() const;

private:
    void setupMenuBar();
    void setupStatusBar();
    void setupNavigation();

    QListWidget *m_navigation;
    QStackedWidget *m_pages;
    OverviewPage *m_overviewPage;
    InstallerPage *m_installerPage;
    ProfilesPage *m_profilesPage;
    DevicePage *m_devicePage;
    SettingsPage *m_settingsPage;
    EventLogWidget *m_eventLog;
};

} // namespace DeviceManager
