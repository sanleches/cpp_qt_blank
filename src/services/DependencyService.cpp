#include <DeviceManager/services/DependencyService.hpp>

namespace DeviceManager {

QVector<Dependency> DependencyService::checkTemplateDependencies() const
{
    return {
        {QStringLiteral("qt6"), QStringLiteral("Qt 6 runtime"), DependencyState::Present, QStringLiteral("Required by the client UI.")},
        {QStringLiteral("compiler"), QStringLiteral("C++ compiler"), DependencyState::Present, QStringLiteral("Needed when building a driver from source.")},
        {QStringLiteral("kernel_headers"), QStringLiteral("Kernel headers"), DependencyState::Unknown, QStringLiteral("Real implementation should check the active kernel headers.")},
        {QStringLiteral("system_config"), QStringLiteral("System config access"), DependencyState::Unknown, QStringLiteral("Real implementation should use a privileged helper for /etc writes.")},
        {QStringLiteral("service_manager"), QStringLiteral("Service manager"), DependencyState::Unknown, QStringLiteral("Real implementation should check systemd or the target init system.")},
    };
}

QString dependencyStateText(DependencyState state)
{
    switch (state) {
    case DependencyState::Present:
        return QStringLiteral("Present");
    case DependencyState::Missing:
        return QStringLiteral("Missing");
    case DependencyState::Unknown:
        return QStringLiteral("Template placeholder");
    }

    return QStringLiteral("Unknown");
}

} // namespace DeviceManager
