#pragma once

#include <DeviceManager/services/InstallerService.hpp>

#include <QWidget>

class QCheckBox;
class QLineEdit;

namespace DeviceManager {

class InstallerPage final : public QWidget {
    Q_OBJECT

public:
    explicit InstallerPage(QWidget *parent = nullptr);

signals:
    void installRequested(DeviceManager::InstallRequest request);

private:
    QLineEdit *m_buildDirectoryEdit;
    QLineEdit *m_systemConfigPathEdit;
    QCheckBox *m_enableServiceCheck;
    QCheckBox *m_dryRunCheck;
};

} // namespace DeviceManager
