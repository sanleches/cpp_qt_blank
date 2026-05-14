#include <DeviceManager/backend/MockDeviceBackend.hpp>

#include <QDir>

namespace DeviceManager {

MockDeviceBackend::MockDeviceBackend(QObject *parent)
    : DeviceBackend(parent)
    , m_profileStore(defaultActiveProfilePath())
    , m_profileService(m_presetRepository, m_profileStore)
    , m_systemConfigService(true)
    , m_installerService(this)
{
    connect(&m_installerService, &InstallerService::stepStarted, this, &DeviceBackend::operationStarted);
    connect(&m_installerService, &InstallerService::stepProgress, this, &DeviceBackend::operationProgress);
    connect(&m_installerService, &InstallerService::stepFinished, this, [this](const QString &stepName, const OperationResult &result) {
        emit operationProgress(QStringLiteral("%1: %2").arg(stepName, result.message));
    });
    connect(&m_installerService, &InstallerService::workflowFinished, this, &DeviceBackend::operationFinished);
}

QVector<Profile> MockDeviceBackend::availableProfiles(QString *errorMessage) const
{
    return m_profileService.availablePresets(errorMessage);
}

std::optional<Profile> MockDeviceBackend::activeProfile(QString *errorMessage) const
{
    return m_profileService.activeProfile(errorMessage);
}

void MockDeviceBackend::refreshStatus()
{
    emit operationProgress(QStringLiteral("Refreshing mock backend status."));
    emit statusChanged(m_driverInterface.readStatus());
    emitServiceStatus();
}

void MockDeviceBackend::applyProfile(const QString &profileId)
{
    emit operationStarted(QStringLiteral("Apply profile"));

    Profile appliedProfile;
    OperationResult result = m_profileService.applyPreset(profileId, &appliedProfile);
    if (!result.success) {
        emit operationFinished(result);
        return;
    }

    emit operationProgress(result.message);
    emit operationProgress(m_systemConfigService.stageProfileForSystem(appliedProfile, QStringLiteral("/etc/device-manager-client/profiles/active.json")).message);
    result = m_driverInterface.applyParameters(appliedProfile.parameters);
    emit profileApplied(appliedProfile);
    emit statusChanged(m_driverInterface.readStatus());
    emit operationFinished(result);
}

void MockDeviceBackend::runInstallWorkflow(const InstallRequest &request)
{
    emit backendEvent(QStringLiteral("dependencies"), {{QStringLiteral("count"), m_dependencyService.checkTemplateDependencies().size()}});
    m_installerService.runTemplateWorkflow(request);
    emitServiceStatus();
}

void MockDeviceBackend::enableService()
{
    emit operationFinished(m_serviceControlService.enableService());
    emitServiceStatus();
}

void MockDeviceBackend::disableService()
{
    emit operationFinished(m_serviceControlService.disableService());
    emitServiceStatus();
}

void MockDeviceBackend::restartService()
{
    emit operationFinished(m_serviceControlService.restartService());
    emitServiceStatus();
}

void MockDeviceBackend::sendExampleCommand()
{
    emit operationStarted(QStringLiteral("Send example command"));
    emit operationFinished(m_driverInterface.sendCommand({QStringLiteral("example.refresh-calibration"), {}}));
}

QString MockDeviceBackend::defaultActiveProfilePath() const
{
    const QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    return QDir(baseDir).filePath(QStringLiteral("profiles/active.json"));
}

void MockDeviceBackend::emitServiceStatus()
{
    emit serviceStatusChanged(m_serviceControlService.currentStatus());
}

} // namespace DeviceManager
