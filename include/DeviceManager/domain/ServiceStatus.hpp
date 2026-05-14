#pragma once

#include <QMetaType>
#include <QString>

namespace DeviceManager {

struct ServiceStatus {
    bool installed = false;
    bool enabled = false;
    bool running = false;
    QString serviceName;
    QString detail;
};

} // namespace DeviceManager

Q_DECLARE_METATYPE(DeviceManager::ServiceStatus)
