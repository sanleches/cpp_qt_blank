#pragma once

#include <DeviceManager/domain/Profile.hpp>

#include <QVector>

#include <optional>

namespace DeviceManager {

class PresetRepository {
public:
    QVector<Profile> loadBundledPresets(QString *errorMessage = nullptr) const;
    std::optional<Profile> findBundledPreset(const QString &id, QString *errorMessage = nullptr) const;
};

} // namespace DeviceManager
