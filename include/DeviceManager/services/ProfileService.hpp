#pragma once

#include <DeviceManager/domain/OperationResult.hpp>
#include <DeviceManager/domain/Profile.hpp>

#include <QVector>

#include <optional>

namespace DeviceManager {

class PresetRepository;
class ProfileStore;

class ProfileService {
public:
    ProfileService(PresetRepository &presetRepository, ProfileStore &profileStore);

    QVector<Profile> availablePresets(QString *errorMessage = nullptr) const;
    std::optional<Profile> activeProfile(QString *errorMessage = nullptr) const;
    OperationResult applyPreset(const QString &profileId, Profile *appliedProfile = nullptr) const;

private:
    PresetRepository &m_presetRepository;
    ProfileStore &m_profileStore;
};

} // namespace DeviceManager
