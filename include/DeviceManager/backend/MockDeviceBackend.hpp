#pragma once

#include <DeviceManager/backend/DeviceBackend.hpp>
#include <DeviceManager/backend/MockDriverInterface.hpp>
#include <DeviceManager/services/DependencyService.hpp>
#include <DeviceManager/services/ProfileService.hpp>
#include <DeviceManager/services/ServiceControlService.hpp>
#include <DeviceManager/services/SystemConfigService.hpp>
#include <DeviceManager/storage/FileProfileStore.hpp>
#include <DeviceManager/storage/PresetRepository.hpp>

#include <QStandardPaths>

namespace DeviceManager {

class MockDeviceBackend final : public DeviceBackend {
    Q_OBJECT

public:
    explicit MockDeviceBackend(QObject *parent = nullptr);

    QVector<Profile> availableProfiles(QString *errorMessage = nullptr) const override;
    std::optional<Profile> activeProfile(QString *errorMessage = nullptr) const override;
    void refreshStatus() override;
    void applyProfile(const QString &profileId) override;
    void runInstallWorkflow(const InstallRequest &request) override;
    void enableService() override;
    void disableService() override;
    void restartService() override;
    void sendExampleCommand() override;

private:
    QString defaultActiveProfilePath() const;
    void emitServiceStatus();

    PresetRepository m_presetRepository;
    FileProfileStore m_profileStore;
    ProfileService m_profileService;
    DependencyService m_dependencyService;
    SystemConfigService m_systemConfigService;
    ServiceControlService m_serviceControlService;
    InstallerService m_installerService;
    MockDriverInterface m_driverInterface;
};

} // namespace DeviceManager
