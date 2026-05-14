#include <DeviceManager/ui/MainWindow.hpp>

#include <DeviceManager/app/AppInfo.hpp>
#include <DeviceManager/ui/DevicePage.hpp>
#include <DeviceManager/ui/EventLogWidget.hpp>
#include <DeviceManager/ui/InstallerPage.hpp>
#include <DeviceManager/ui/OverviewPage.hpp>
#include <DeviceManager/ui/ProfilesPage.hpp>
#include <DeviceManager/ui/SettingsPage.hpp>

#include <QAction>
#include <QKeySequence>
#include <QListWidget>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStackedWidget>
#include <QStatusBar>

namespace DeviceManager {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_navigation(new QListWidget(this))
    , m_pages(new QStackedWidget(this))
    , m_overviewPage(new OverviewPage(this))
    , m_installerPage(new InstallerPage(this))
    , m_profilesPage(new ProfilesPage(this))
    , m_devicePage(new DevicePage(this))
    , m_settingsPage(new SettingsPage(this))
    , m_eventLog(new EventLogWidget(this))
{
    setWindowTitle(applicationName());
    resize(1180, 720);

    setupMenuBar();
    setupStatusBar();
    setupNavigation();

    auto *splitter = new QSplitter(this);
    splitter->addWidget(m_navigation);
    splitter->addWidget(m_pages);
    splitter->addWidget(m_eventLog);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 2);
    splitter->setStretchFactor(2, 1);
    splitter->setSizes({180, 650, 350});
    setCentralWidget(splitter);
}

OverviewPage *MainWindow::overviewPage() const { return m_overviewPage; }
InstallerPage *MainWindow::installerPage() const { return m_installerPage; }
ProfilesPage *MainWindow::profilesPage() const { return m_profilesPage; }
DevicePage *MainWindow::devicePage() const { return m_devicePage; }
SettingsPage *MainWindow::settingsPage() const { return m_settingsPage; }
EventLogWidget *MainWindow::eventLog() const { return m_eventLog; }

void MainWindow::setupMenuBar()
{
    auto *fileMenu = menuBar()->addMenu(QStringLiteral("&File"));
    auto *exitAction = fileMenu->addAction(QStringLiteral("E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    auto *helpMenu = menuBar()->addMenu(QStringLiteral("&Help"));
    helpMenu->addAction(QStringLiteral("&About"), this, [this]() {
        QMessageBox::information(this,
                                 QStringLiteral("About"),
                                 QStringLiteral("%1\nVersion %2\n\n%3")
                                     .arg(applicationName(), applicationVersion(), applicationDescription()));
    });
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage(QStringLiteral("Template backend ready."));
}

void MainWindow::setupNavigation()
{
    m_navigation->setMinimumWidth(170);
    m_navigation->addItem(QStringLiteral("Overview"));
    m_navigation->addItem(QStringLiteral("Installer"));
    m_navigation->addItem(QStringLiteral("Profiles"));
    m_navigation->addItem(QStringLiteral("Device"));
    m_navigation->addItem(QStringLiteral("Settings"));

    m_pages->addWidget(m_overviewPage);
    m_pages->addWidget(m_installerPage);
    m_pages->addWidget(m_profilesPage);
    m_pages->addWidget(m_devicePage);
    m_pages->addWidget(m_settingsPage);

    connect(m_navigation, &QListWidget::currentRowChanged, m_pages, &QStackedWidget::setCurrentIndex);
    connect(m_navigation, &QListWidget::currentTextChanged, this, [this](const QString &pageName) {
        statusBar()->showMessage(QStringLiteral("Viewing: %1").arg(pageName));
    });
    m_navigation->setCurrentRow(0);
}

} // namespace DeviceManager
