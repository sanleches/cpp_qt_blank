#include <DeviceManager/domain/Profile.hpp>

#include <QJsonValue>

namespace DeviceManager {

QJsonObject profileToJson(const Profile &profile)
{
    return {
        {QStringLiteral("id"), profile.id},
        {QStringLiteral("displayName"), profile.displayName},
        {QStringLiteral("description"), profile.description},
        {QStringLiteral("parameters"), QJsonObject::fromVariantMap(profile.parameters)},
    };
}

Profile profileFromJson(const QJsonObject &json)
{
    Profile profile;
    profile.id = json.value(QStringLiteral("id")).toString();
    profile.displayName = json.value(QStringLiteral("displayName")).toString();
    profile.description = json.value(QStringLiteral("description")).toString();
    profile.parameters = json.value(QStringLiteral("parameters")).toObject().toVariantMap();
    return profile;
}

bool isValidProfile(const Profile &profile, QString *errorMessage)
{
    if (profile.id.trimmed().isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Profile id is required.");
        }
        return false;
    }

    if (profile.displayName.trimmed().isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Profile display name is required.");
        }
        return false;
    }

    return true;
}

} // namespace DeviceManager
