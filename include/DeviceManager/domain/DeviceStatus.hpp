#pragma once

#include <QMetaType>
#include <QString>
#include <QVariantMap>

namespace DeviceManager {

struct DeviceStatus {
    bool driverLoaded = false;
    bool deviceDetected = false;
    QString activeProfileId;
    QString summary;
    QVariantMap telemetry;
};

} // namespace DeviceManager

Q_DECLARE_METATYPE(DeviceManager::DeviceStatus)
