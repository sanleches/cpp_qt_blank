#pragma once

#include <DeviceManager/backend/DriverInterface.hpp>

namespace DeviceManager {

class MockDriverInterface final : public DriverInterface {
public:
    DeviceStatus readStatus() const override;
    OperationResult sendCommand(const DeviceCommand &command) override;
    OperationResult applyParameters(const QVariantMap &parameters) override;

private:
    QString m_activeProfileId = QStringLiteral("balanced");
};

} // namespace DeviceManager
