#pragma once

#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/domain/Profile.hpp>

namespace DeviceManager {

class SystemConfigService {
public:
    explicit SystemConfigService(bool dryRun = true);

    bool dryRun() const;
    void setDryRun(bool dryRun);

    OperationResult stageProfileForSystem(const Profile &profile, const QString &systemPath) const;

private:
    bool m_dryRun;
};

} // namespace DeviceManager
