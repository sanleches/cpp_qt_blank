#include <DeviceManager/ui/SettingsPage.hpp>

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

namespace DeviceManager {

SettingsPage::SettingsPage(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    auto *note = new QLabel(QStringLiteral("These are template paths. Real /etc writes should go through a privileged helper."), this);

    note->setWordWrap(true);
    form->addRow(QStringLiteral("Backend mode"), new QLineEdit(QStringLiteral("In-process mock C++ backend"), this));
    form->addRow(QStringLiteral("User active profile"), new QLineEdit(QStringLiteral("QStandardPaths::AppConfigLocation/profiles/active.json"), this));
    form->addRow(QStringLiteral("Future system profile"), new QLineEdit(QStringLiteral("/etc/device-manager-client/profiles/active.json"), this));
    form->addRow(QStringLiteral("Service name"), new QLineEdit(QStringLiteral("example-device.service"), this));

    layout->addWidget(note);
    layout->addLayout(form);
    layout->addStretch();
}

} // namespace DeviceManager
