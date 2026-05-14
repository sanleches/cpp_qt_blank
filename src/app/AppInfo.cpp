#include <DeviceManager/app/AppInfo.hpp>

namespace DeviceManager {

QString applicationName()
{
    return QStringLiteral("Device Manager Client");
}

QString applicationVersion()
{
    return QStringLiteral("0.1.0");
}

QString applicationDescription()
{
    return QStringLiteral("Qt client template for managing a Linux device driver.");
}

} // namespace DeviceManager
