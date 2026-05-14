#include <DeviceManager/services/SystemConfigService.hpp>

namespace DeviceManager {

SystemConfigService::SystemConfigService(bool dryRun)
    : m_dryRun(dryRun)
{
}

bool SystemConfigService::dryRun() const
{
    return m_dryRun;
}

void SystemConfigService::setDryRun(bool dryRun)
{
    m_dryRun = dryRun;
}

OperationResult SystemConfigService::stageProfileForSystem(const Profile &profile, const QString &systemPath) const
{
    QString validationError;
    if (!isValidProfile(profile, &validationError)) {
        return OperationResult::fail(validationError);
    }

    if (m_dryRun) {
        return OperationResult::ok(QStringLiteral("Dry-run: would stage profile '%1' to %2.").arg(profile.id, systemPath));
    }

    return OperationResult::fail(QStringLiteral("Real /etc writes are intentionally not implemented in the template."));
}

} // namespace DeviceManager
