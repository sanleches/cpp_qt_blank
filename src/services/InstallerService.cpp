#include <DeviceManager/services/InstallerService.hpp>

namespace DeviceManager {

InstallerService::InstallerService(QObject *parent)
    : QObject(parent)
{
}

void InstallerService::runTemplateWorkflow(const InstallRequest &request)
{
    const QVector<InstallStep> steps = {
        {InstallStepId::DependencyCheck, QStringLiteral("Check dependencies")},
        {InstallStepId::ConfigureBuild, QStringLiteral("Configure build")},
        {InstallStepId::CompileDriver, QStringLiteral("Compile driver")},
        {InstallStepId::InstallArtifacts, QStringLiteral("Install artifacts")},
        {InstallStepId::WriteConfig, QStringLiteral("Write system config")},
        {InstallStepId::EnableService, QStringLiteral("Enable service")},
        {InstallStepId::StartService, QStringLiteral("Start service")},
    };

    for (const InstallStep &step : steps) {
        if (!request.enableService && (step.id == InstallStepId::EnableService || step.id == InstallStepId::StartService)) {
            continue;
        }

        emit stepStarted(step.displayName);
        emit stepProgress(QStringLiteral("Dry-run=%1, buildDir=%2, systemConfig=%3")
                              .arg(request.dryRun ? QStringLiteral("true") : QStringLiteral("false"),
                                   request.buildDirectory,
                                   request.systemConfigPath));
        emit stepFinished(step.displayName, OperationResult::ok(QStringLiteral("Template completed: %1").arg(step.displayName)));
    }

    emit workflowFinished(OperationResult::ok(QStringLiteral("Template install workflow finished.")));
}

} // namespace DeviceManager
