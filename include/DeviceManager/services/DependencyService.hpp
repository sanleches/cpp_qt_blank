#pragma once

#include <DeviceManager/domain/Dependency.hpp>

#include <QVector>

namespace DeviceManager {

class DependencyService {
public:
    QVector<Dependency> checkTemplateDependencies() const;
};

QString dependencyStateText(DependencyState state);

} // namespace DeviceManager
