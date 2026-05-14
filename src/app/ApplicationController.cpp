#include <DeviceManager/ApplicationController.hpp>

#include <DeviceManager/backend/MockDeviceBackend.hpp>
#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/ui/DevicePage.hpp>
#include <DeviceManager/ui/EventLogWidget.hpp>
#include <DeviceManager/ui/InstallerPage.hpp>
#include <DeviceManager/ui/MainWindow.hpp>
#include <DeviceManager/ui/OverviewPage.hpp>
#include <DeviceManager/ui/ProfilesPage.hpp>

#include <optional>

namespace DeviceManager {

ApplicationController::ApplicationController()
    : m_backend(std::make_unique<MockDeviceBackend>())
    , m_mainWindow(std::make_unique<MainWindow>())
{
    wireUi();
    loadInitialState();
}

ApplicationController::~ApplicationController() = default;

void ApplicationController::showMainWindow()
{
    m_mainWindow->show();
}

void ApplicationController::wireUi()
{
    auto *log = m_mainWindow->eventLog();

    QObject::connect(m_backend.get(), &DeviceBackend::operationStarted, log, [log](const QString &name) {
        log->appendInfo(QStringLiteral("Started: %1").arg(name));
    });
    QObject::connect(m_backend.get(), &DeviceBackend::operationProgress, log, &EventLogWidget::appendInfo);
    QObject::connect(m_backend.get(), &DeviceBackend::operationFinished, log, [log](const OperationResult &result) {
        log->appendResult(result.success, result.message);
    });
    QObject::connect(m_backend.get(), &DeviceBackend::statusChanged, m_mainWindow->overviewPage(), &OverviewPage::setDeviceStatus);
    QObject::connect(m_backend.get(), &DeviceBackend::statusChanged, m_mainWindow->devicePage(), &DevicePage::setDeviceStatus);
    QObject::connect(m_backend.get(), &DeviceBackend::serviceStatusChanged, m_mainWindow->overviewPage(), &OverviewPage::setServiceStatus);
    QObject::connect(m_backend.get(), &DeviceBackend::profileApplied, m_mainWindow->overviewPage(), &OverviewPage::setActiveProfile);

    QObject::connect(m_mainWindow->installerPage(), &InstallerPage::installRequested, m_backend.get(), &DeviceBackend::runInstallWorkflow);
    QObject::connect(m_mainWindow->profilesPage(), &ProfilesPage::applyProfileRequested, m_backend.get(), &DeviceBackend::applyProfile);
    QObject::connect(m_mainWindow->devicePage(), &DevicePage::refreshRequested, m_backend.get(), &DeviceBackend::refreshStatus);
    QObject::connect(m_mainWindow->devicePage(), &DevicePage::exampleCommandRequested, m_backend.get(), &DeviceBackend::sendExampleCommand);
}

void ApplicationController::loadInitialState()
{
    QString errorMessage;
    const QVector<Profile> profiles = m_backend->availableProfiles(&errorMessage);
    m_mainWindow->profilesPage()->setProfiles(profiles);

    if (!errorMessage.isEmpty()) {
        m_mainWindow->eventLog()->appendResult(false, errorMessage);
    }

    const std::optional<Profile> active = m_backend->activeProfile(&errorMessage);
    if (active.has_value()) {
        m_mainWindow->overviewPage()->setActiveProfile(*active);
    }

    m_backend->refreshStatus();
}

} // namespace DeviceManager
