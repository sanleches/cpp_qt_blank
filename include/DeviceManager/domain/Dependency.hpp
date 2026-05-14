#pragma once

#include <QString>

namespace DeviceManager {

enum class DependencyState {
    Present,
    Missing,
    Unknown
};

struct Dependency {
    QString id;
    QString displayName;
    DependencyState state = DependencyState::Unknown;
    QString detail;
};

} // namespace DeviceManager
