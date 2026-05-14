#pragma once

#include <DeviceManager/domain/Profile.hpp>

#include <optional>

namespace DeviceManager {

class ProfileStore {
public:
    virtual ~ProfileStore() = default;

    virtual QString activeProfilePath() const = 0;
    virtual bool writeActiveProfile(const Profile &profile, QString *errorMessage = nullptr) = 0;
    virtual std::optional<Profile> readActiveProfile(QString *errorMessage = nullptr) const = 0;
};

} // namespace DeviceManager
