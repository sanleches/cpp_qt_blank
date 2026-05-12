#include <MyProject/DemoSections.hpp>

#include <MyProject/public.hpp>

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace MyProject {

DemoStatusSection::DemoStatusSection(QWidget *parent)
    : QGroupBox(QStringLiteral("Project Info"), parent)
{
    auto *layout = new QVBoxLayout(this);
    auto *nameLabel = new QLabel(QStringLiteral("App: %1").arg(applicationName()), this);
    auto *versionLabel = new QLabel(QStringLiteral("Version: %1").arg(applicationVersion()), this);
    auto *messageLabel = new QLabel(welcomeMessage(), this);

    nameLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    versionLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    messageLabel->setWordWrap(true);

    layout->addWidget(nameLabel);
    layout->addWidget(versionLabel);
    layout->addWidget(messageLabel);
}

DemoCounterSection::DemoCounterSection(QWidget *parent)
    : QGroupBox(QStringLiteral("Counter Demo"), parent)
    , m_valueLabel(new QLabel(this))
    , m_counterValue(0)
{
    auto *layout = new QVBoxLayout(this);
    auto *buttonRow = new QHBoxLayout();
    auto *incrementButton = new QPushButton(QStringLiteral("Increment"), this);
    auto *resetButton = new QPushButton(QStringLiteral("Reset"), this);

    m_valueLabel->setAlignment(Qt::AlignCenter);
    m_valueLabel->setMinimumHeight(32);
    updateCounterLabel();

    buttonRow->addWidget(incrementButton);
    buttonRow->addWidget(resetButton);

    layout->addWidget(m_valueLabel);
    layout->addLayout(buttonRow);

    QObject::connect(incrementButton, &QPushButton::clicked, this, [this]() {
        ++m_counterValue;
        updateCounterLabel();
    });

    QObject::connect(resetButton, &QPushButton::clicked, this, [this]() {
        m_counterValue = 0;
        updateCounterLabel();
    });
}

void DemoCounterSection::updateCounterLabel()
{
    m_valueLabel->setText(QStringLiteral("Current value: %1").arg(m_counterValue));
}

} // namespace MyProject
