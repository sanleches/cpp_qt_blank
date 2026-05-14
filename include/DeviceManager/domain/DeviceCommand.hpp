#pragma once

#include <QString>
#include <QVariantMap>

namespace DeviceManager {

struct DeviceCommand {
    QString name;
    QVariantMap parameters;
};

} // namespace DeviceManager
