#include <DeviceManager/backend/MockDriverInterface.hpp>

namespace DeviceManager {

DeviceStatus MockDriverInterface::readStatus() const
{
    return {
        true,
        true,
        m_activeProfileId,
        QStringLiteral("Mock device online. Replace MockDriverInterface with the real ioctl/sysfs/device-node adapter."),
        {
            {QStringLiteral("temperatureC"), 42},
            {QStringLiteral("sampleRateHz"), 1000},
            {QStringLiteral("backend"), QStringLiteral("mock")},
        },
    };
}

OperationResult MockDriverInterface::sendCommand(const DeviceCommand &command)
{
    return OperationResult::ok(QStringLiteral("Dry-run command sent: %1").arg(command.name));
}

OperationResult MockDriverInterface::applyParameters(const QVariantMap &parameters)
{
    if (parameters.contains(QStringLiteral("mode"))) {
        m_activeProfileId = parameters.value(QStringLiteral("mode")).toString();
    }

    return OperationResult::ok(QStringLiteral("Dry-run parameters applied to mock driver."));
}

} // namespace DeviceManager
