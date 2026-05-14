#include <DeviceManager/storage/FileProfileStore.hpp>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonParseError>

#include <utility>

namespace DeviceManager {

FileProfileStore::FileProfileStore(QString activeProfilePath)
    : m_activeProfilePath(std::move(activeProfilePath))
{
}

QString FileProfileStore::activeProfilePath() const
{
    return m_activeProfilePath;
}

bool FileProfileStore::writeActiveProfile(const Profile &profile, QString *errorMessage)
{
    QString validationError;
    if (!isValidProfile(profile, &validationError)) {
        if (errorMessage) {
            *errorMessage = validationError;
        }
        return false;
    }

    const QFileInfo fileInfo(m_activeProfilePath);
    if (!QDir().mkpath(fileInfo.absolutePath())) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Could not create profile directory: %1").arg(fileInfo.absolutePath());
        }
        return false;
    }

    QFile file(m_activeProfilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Could not write active profile: %1").arg(file.errorString());
        }
        return false;
    }

    file.write(QJsonDocument(profileToJson(profile)).toJson(QJsonDocument::Indented));
    return true;
}

std::optional<Profile> FileProfileStore::readActiveProfile(QString *errorMessage) const
{
    QFile file(m_activeProfilePath);
    if (!file.exists()) {
        return std::nullopt;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Could not read active profile: %1").arg(file.errorString());
        }
        return std::nullopt;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Invalid active profile JSON: %1").arg(parseError.errorString());
        }
        return std::nullopt;
    }

    Profile profile = profileFromJson(document.object());
    QString validationError;
    if (!isValidProfile(profile, &validationError)) {
        if (errorMessage) {
            *errorMessage = validationError;
        }
        return std::nullopt;
    }

    return profile;
}

} // namespace DeviceManager
