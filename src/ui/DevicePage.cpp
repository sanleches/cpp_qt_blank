#include <DeviceManager/ui/DevicePage.hpp>

#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

namespace DeviceManager {

DevicePage::DevicePage(QWidget *parent)
    : QWidget(parent)
    , m_statusLabel(new QLabel(QStringLiteral("No device status yet."), this))
    , m_telemetryView(new QTextEdit(this))
{
    auto *layout = new QVBoxLayout(this);
    auto *buttonRow = new QHBoxLayout();
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh Status"), this);
    auto *commandButton = new QPushButton(QStringLiteral("Send Example Command"), this);

    m_statusLabel->setWordWrap(true);
    m_telemetryView->setReadOnly(true);

    buttonRow->addWidget(refreshButton);
    buttonRow->addWidget(commandButton);
    buttonRow->addStretch();

    layout->addWidget(m_statusLabel);
    layout->addLayout(buttonRow);
    layout->addWidget(m_telemetryView);

    connect(refreshButton, &QPushButton::clicked, this, &DevicePage::refreshRequested);
    connect(commandButton, &QPushButton::clicked, this, &DevicePage::exampleCommandRequested);
}

void DevicePage::setDeviceStatus(const DeviceStatus &status)
{
    m_statusLabel->setText(status.summary);
    m_telemetryView->setPlainText(QString::fromUtf8(QJsonDocument(QJsonObject::fromVariantMap(status.telemetry)).toJson(QJsonDocument::Indented)));
}

} // namespace DeviceManager
