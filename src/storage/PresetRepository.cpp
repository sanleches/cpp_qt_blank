#include <DeviceManager/storage/PresetRepository.hpp>

#include <QFile>
#include <QJsonDocument>
#include <QJsonParseError>

namespace DeviceManager {

namespace {
const QStringList presetPaths()
{
    return {
        QStringLiteral(":/presets/balanced.json"),
        QStringLiteral(":/presets/performance.json"),
        QStringLiteral(":/presets/quiet.json"),
    };
}
} // namespace

QVector<Profile> PresetRepository::loadBundledPresets(QString *errorMessage) const
{
    QVector<Profile> profiles;

    for (const QString &path : presetPaths()) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Could not open preset %1: %2").arg(path, file.errorString());
            }
            return {};
        }

        QJsonParseError parseError;
        const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Invalid preset %1: %2").arg(path, parseError.errorString());
            }
            return {};
        }

        Profile profile = profileFromJson(document.object());
        QString validationError;
        if (!isValidProfile(profile, &validationError)) {
            if (errorMessage) {
                *errorMessage = QStringLiteral("Invalid preset %1: %2").arg(path, validationError);
            }
            return {};
        }

        profiles.append(profile);
    }

    return profiles;
}

std::optional<Profile> PresetRepository::findBundledPreset(const QString &id, QString *errorMessage) const
{
    const QVector<Profile> profiles = loadBundledPresets(errorMessage);
    for (const Profile &profile : profiles) {
        if (profile.id == id) {
            return profile;
        }
    }

    if (errorMessage) {
        *errorMessage = QStringLiteral("No bundled preset named '%1'.").arg(id);
    }
    return std::nullopt;
}

} // namespace DeviceManager
