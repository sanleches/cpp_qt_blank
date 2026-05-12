#pragma once

#include <QGroupBox>

class QLabel;

namespace MyProject {

class DemoStatusSection final : public QGroupBox {
public:
    explicit DemoStatusSection(QWidget *parent = nullptr);
};

class DemoCounterSection final : public QGroupBox {
public:
    explicit DemoCounterSection(QWidget *parent = nullptr);

private:
    void updateCounterLabel();

    QLabel *m_valueLabel;
    int m_counterValue;
};

} // namespace MyProject
