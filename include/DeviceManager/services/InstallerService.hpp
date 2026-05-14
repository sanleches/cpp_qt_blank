#pragma once

#include <DeviceManager/domain/InstallStep.hpp>
#include <DeviceManager/domain/OperationResult.hpp>

#include <QObject>

namespace DeviceManager {

struct InstallRequest {
    QString buildDirectory;
    QString systemConfigPath;
    bool enableService = true;
    bool dryRun = true;
};

class InstallerService final : public QObject {
    Q_OBJECT

public:
    explicit InstallerService(QObject *parent = nullptr);

    void runTemplateWorkflow(const InstallRequest &request);

signals:
    void stepStarted(QString stepName);
    void stepProgress(QString message);
    void stepFinished(QString stepName, DeviceManager::OperationResult result);
    void workflowFinished(DeviceManager::OperationResult result);
};

} // namespace DeviceManager
