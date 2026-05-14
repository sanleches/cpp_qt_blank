#pragma once

#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/domain/ServiceStatus.hpp>

namespace DeviceManager {

class ServiceControlService {
public:
    ServiceStatus currentStatus() const;
    OperationResult enableService() const;
    OperationResult disableService() const;
    OperationResult restartService() const;
};

} // namespace DeviceManager
