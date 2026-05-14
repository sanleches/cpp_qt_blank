#pragma once

#include <DeviceManager/storage/ProfileStore.hpp>

namespace DeviceManager {

class FileProfileStore final : public ProfileStore {
public:
    explicit FileProfileStore(QString activeProfilePath);

    QString activeProfilePath() const override;
    bool writeActiveProfile(const Profile &profile, QString *errorMessage = nullptr) override;
    std::optional<Profile> readActiveProfile(QString *errorMessage = nullptr) const override;

private:
    QString m_activeProfilePath;
};

} // namespace DeviceManager
