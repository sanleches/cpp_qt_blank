#pragma once

#include <QJsonObject>
#include <QMetaType>
#include <QString>
#include <QVariantMap>

namespace DeviceManager {

struct Profile {
    QString id;
    QString displayName;
    QString description;
    QVariantMap parameters;
};

QJsonObject profileToJson(const Profile &profile);
Profile profileFromJson(const QJsonObject &json);
bool isValidProfile(const Profile &profile, QString *errorMessage = nullptr);

} // namespace DeviceManager

Q_DECLARE_METATYPE(DeviceManager::Profile)
