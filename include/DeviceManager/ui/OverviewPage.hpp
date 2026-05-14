#pragma once

#include <DeviceManager/domain/DeviceStatus.hpp>
#include <DeviceManager/domain/Profile.hpp>
#include <DeviceManager/domain/ServiceStatus.hpp>

#include <QWidget>

class QLabel;

namespace DeviceManager {

class OverviewPage final : public QWidget {
    Q_OBJECT

public:
    explicit OverviewPage(QWidget *parent = nullptr);

public slots:
    void setDeviceStatus(const DeviceStatus &status);
    void setServiceStatus(const ServiceStatus &status);
    void setActiveProfile(const Profile &profile);

private:
    QLabel *m_driverLabel;
    QLabel *m_deviceLabel;
    QLabel *m_serviceLabel;
    QLabel *m_profileLabel;
    QLabel *m_summaryLabel;
};

} // namespace DeviceManager
