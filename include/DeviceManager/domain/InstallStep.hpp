#pragma once

#include <QString>

namespace DeviceManager {

enum class InstallStepId {
    DependencyCheck,
    ConfigureBuild,
    CompileDriver,
    InstallArtifacts,
    WriteConfig,
    EnableService,
    StartService
};

struct InstallStep {
    InstallStepId id;
    QString displayName;
};

} // namespace DeviceManager
