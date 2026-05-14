#pragma once

#include <QTextEdit>

namespace DeviceManager {

class EventLogWidget final : public QTextEdit {
    Q_OBJECT

public:
    explicit EventLogWidget(QWidget *parent = nullptr);

public slots:
    void appendInfo(const QString &message);
    void appendResult(bool success, const QString &message);
};

} // namespace DeviceManager
