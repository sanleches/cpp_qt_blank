#include <DeviceManager/ui/OverviewPage.hpp>

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>

namespace DeviceManager {

OverviewPage::OverviewPage(QWidget *parent)
    : QWidget(parent)
    , m_driverLabel(new QLabel(QStringLiteral("Unknown"), this))
    , m_deviceLabel(new QLabel(QStringLiteral("Unknown"), this))
    , m_serviceLabel(new QLabel(QStringLiteral("Unknown"), this))
    , m_profileLabel(new QLabel(QStringLiteral("None"), this))
    , m_summaryLabel(new QLabel(QStringLiteral("Refresh status to query the backend."), this))
{
    auto *layout = new QVBoxLayout(this);
    auto *statusBox = new QGroupBox(QStringLiteral("Current State"), this);
    auto *form = new QFormLayout(statusBox);

    m_summaryLabel->setWordWrap(true);
    form->addRow(QStringLiteral("Driver"), m_driverLabel);
    form->addRow(QStringLiteral("Device"), m_deviceLabel);
    form->addRow(QStringLiteral("Service"), m_serviceLabel);
    form->addRow(QStringLiteral("Active profile"), m_profileLabel);

    layout->addWidget(statusBox);
    layout->addWidget(m_summaryLabel);
    layout->addStretch();
}

void OverviewPage::setDeviceStatus(const DeviceStatus &status)
{
    m_driverLabel->setText(status.driverLoaded ? QStringLiteral("Loaded") : QStringLiteral("Not loaded"));
    m_deviceLabel->setText(status.deviceDetected ? QStringLiteral("Detected") : QStringLiteral("Not detected"));
    if (!status.activeProfileId.isEmpty()) {
        m_profileLabel->setText(status.activeProfileId);
    }
    m_summaryLabel->setText(status.summary);
}

void OverviewPage::setServiceStatus(const ServiceStatus &status)
{
    m_serviceLabel->setText(QStringLiteral("%1 / %2 / %3")
                                .arg(status.installed ? QStringLiteral("installed") : QStringLiteral("not installed"),
                                     status.enabled ? QStringLiteral("enabled") : QStringLiteral("disabled"),
                                     status.running ? QStringLiteral("running") : QStringLiteral("stopped")));
}

void OverviewPage::setActiveProfile(const Profile &profile)
{
    m_profileLabel->setText(profile.displayName);
}

} // namespace DeviceManager
