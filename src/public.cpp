#include <MyProject/public.hpp>

namespace MyProject {

QString applicationName()
{
    return QStringLiteral("Qt Starter App");
}

QString applicationVersion()
{
    return QStringLiteral("0.1.0");
}

QString welcomeMessage()
{
    return QStringLiteral("Welcome to %1 v%2.").arg(applicationName(), applicationVersion());
}

} // namespace MyProject
