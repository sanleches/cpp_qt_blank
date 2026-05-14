#pragma once

#include <QWidget>

namespace DeviceManager {

class SettingsPage final : public QWidget {
    Q_OBJECT

public:
    explicit SettingsPage(QWidget *parent = nullptr);
};

} // namespace DeviceManager
