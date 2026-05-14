#include <DeviceManager/services/ServiceControlService.hpp>

namespace DeviceManager {

ServiceStatus ServiceControlService::currentStatus() const
{
    return {
        true,
        false,
        false,
        QStringLiteral("example-device.service"),
        QStringLiteral("Template status only. Real service control belongs behind a privileged helper."),
    };
}

OperationResult ServiceControlService::enableService() const
{
    return OperationResult::ok(QStringLiteral("Dry-run: would enable example-device.service."));
}

OperationResult ServiceControlService::disableService() const
{
    return OperationResult::ok(QStringLiteral("Dry-run: would disable example-device.service."));
}

OperationResult ServiceControlService::restartService() const
{
    return OperationResult::ok(QStringLiteral("Dry-run: would restart example-device.service."));
}

} // namespace DeviceManager
