#pragma once

#include <DeviceManager/domain/DeviceCommand.hpp>
#include <DeviceManager/domain/DeviceStatus.hpp>
#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/domain/Profile.hpp>
#include <DeviceManager/domain/ServiceStatus.hpp>
#include <DeviceManager/services/InstallerService.hpp>

#include <QObject>
#include <QVector>

#include <optional>

namespace DeviceManager {

class DeviceBackend : public QObject {
    Q_OBJECT

public:
    explicit DeviceBackend(QObject *parent = nullptr) : QObject(parent) {}
    ~DeviceBackend() override = default;

    virtual QVector<Profile> availableProfiles(QString *errorMessage = nullptr) const = 0;
    virtual std::optional<Profile> activeProfile(QString *errorMessage = nullptr) const = 0;
    virtual void refreshStatus() = 0;
    virtual void applyProfile(const QString &profileId) = 0;
    virtual void runInstallWorkflow(const InstallRequest &request) = 0;
    virtual void enableService() = 0;
    virtual void disableService() = 0;
    virtual void restartService() = 0;
    virtual void sendExampleCommand() = 0;

signals:
    void statusChanged(DeviceManager::DeviceStatus status);
    void serviceStatusChanged(DeviceManager::ServiceStatus status);
    void profileApplied(DeviceManager::Profile profile);
    void operationStarted(QString name);
    void operationProgress(QString message);
    void operationFinished(DeviceManager::OperationResult result);
    void backendEvent(QString type, QVariantMap payload);
};

} // namespace DeviceManager
