#pragma once

#include <DeviceManager/domain/DeviceCommand.hpp>
#include <DeviceManager/domain/DeviceStatus.hpp>
#include <DeviceManager/domain/OperationResult.hpp>

namespace DeviceManager {

class DriverInterface {
public:
    virtual ~DriverInterface() = default;

    virtual DeviceStatus readStatus() const = 0;
    virtual OperationResult sendCommand(const DeviceCommand &command) = 0;
    virtual OperationResult applyParameters(const QVariantMap &parameters) = 0;
};

} // namespace DeviceManager
