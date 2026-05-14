#pragma once

#include <QMetaType>
#include <QString>

namespace DeviceManager {

struct OperationResult {
    bool success = false;
    QString message;

    static OperationResult ok(const QString &message)
    {
        return {true, message};
    }

    static OperationResult fail(const QString &message)
    {
        return {false, message};
    }
};

} // namespace DeviceManager

Q_DECLARE_METATYPE(DeviceManager::OperationResult)
