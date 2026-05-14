#pragma once

#include <DeviceManager/domain/DeviceStatus.hpp>

#include <QWidget>

class QLabel;
class QTextEdit;

namespace DeviceManager {

class DevicePage final : public QWidget {
    Q_OBJECT

public:
    explicit DevicePage(QWidget *parent = nullptr);

public slots:
    void setDeviceStatus(const DeviceStatus &status);

signals:
    void refreshRequested();
    void exampleCommandRequested();

private:
    QLabel *m_statusLabel;
    QTextEdit *m_telemetryView;
};

} // namespace DeviceManager
