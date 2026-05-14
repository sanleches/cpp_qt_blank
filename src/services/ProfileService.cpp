#include <DeviceManager/services/ProfileService.hpp>

#include <DeviceManager/storage/PresetRepository.hpp>
#include <DeviceManager/storage/ProfileStore.hpp>

namespace DeviceManager {

ProfileService::ProfileService(PresetRepository &presetRepository, ProfileStore &profileStore)
    : m_presetRepository(presetRepository)
    , m_profileStore(profileStore)
{
}

QVector<Profile> ProfileService::availablePresets(QString *errorMessage) const
{
    return m_presetRepository.loadBundledPresets(errorMessage);
}

std::optional<Profile> ProfileService::activeProfile(QString *errorMessage) const
{
    return m_profileStore.readActiveProfile(errorMessage);
}

OperationResult ProfileService::applyPreset(const QString &profileId, Profile *appliedProfile) const
{
    QString errorMessage;
    const std::optional<Profile> profile = m_presetRepository.findBundledPreset(profileId, &errorMessage);
    if (!profile.has_value()) {
        return OperationResult::fail(errorMessage);
    }

    if (!m_profileStore.writeActiveProfile(*profile, &errorMessage)) {
        return OperationResult::fail(errorMessage);
    }

    if (appliedProfile) {
        *appliedProfile = *profile;
    }

    return OperationResult::ok(QStringLiteral("Applied profile '%1' to %2.").arg(profile->id, m_profileStore.activeProfilePath()));
}

} // namespace DeviceManager
