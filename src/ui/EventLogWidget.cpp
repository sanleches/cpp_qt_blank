#include <DeviceManager/ui/EventLogWidget.hpp>

#include <QDateTime>

namespace DeviceManager {

EventLogWidget::EventLogWidget(QWidget *parent)
    : QTextEdit(parent)
{
    setReadOnly(true);
    appendInfo(QStringLiteral("Event log ready."));
}

void EventLogWidget::appendInfo(const QString &message)
{
    append(QStringLiteral("[%1] %2")
               .arg(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")), message));
}

void EventLogWidget::appendResult(bool success, const QString &message)
{
    appendInfo(QStringLiteral("%1: %2").arg(success ? QStringLiteral("OK") : QStringLiteral("ERROR"), message));
}

} // namespace DeviceManager
