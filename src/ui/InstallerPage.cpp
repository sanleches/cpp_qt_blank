#include <DeviceManager/ui/InstallerPage.hpp>

#include <QCheckBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace DeviceManager {

InstallerPage::InstallerPage(QWidget *parent)
    : QWidget(parent)
    , m_buildDirectoryEdit(new QLineEdit(QStringLiteral("/tmp/device-driver-build"), this))
    , m_systemConfigPathEdit(new QLineEdit(QStringLiteral("/etc/device-manager-client/config.json"), this))
    , m_enableServiceCheck(new QCheckBox(QStringLiteral("Enable service after install"), this))
    , m_dryRunCheck(new QCheckBox(QStringLiteral("Dry-run mode (safe template default)"), this))
{
    auto *layout = new QVBoxLayout(this);
    auto *intro = new QLabel(QStringLiteral("Template installer workflow. Replace services with real privileged helpers later."), this);
    auto *form = new QFormLayout();
    auto *runButton = new QPushButton(QStringLiteral("Run Template Install Workflow"), this);

    intro->setWordWrap(true);
    m_enableServiceCheck->setChecked(true);
    m_dryRunCheck->setChecked(true);

    form->addRow(QStringLiteral("Build directory"), m_buildDirectoryEdit);
    form->addRow(QStringLiteral("System config path"), m_systemConfigPathEdit);
    form->addRow(QString(), m_enableServiceCheck);
    form->addRow(QString(), m_dryRunCheck);

    layout->addWidget(intro);
    layout->addLayout(form);
    layout->addWidget(runButton);
    layout->addStretch();

    connect(runButton, &QPushButton::clicked, this, [this]() {
        emit installRequested({m_buildDirectoryEdit->text(), m_systemConfigPathEdit->text(), m_enableServiceCheck->isChecked(), m_dryRunCheck->isChecked()});
    });
}

} // namespace DeviceManager
