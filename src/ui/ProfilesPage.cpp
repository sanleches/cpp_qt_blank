#include <DeviceManager/ui/ProfilesPage.hpp>

#include <QHBoxLayout>
#include <QJsonDocument>
#include <QListWidget>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

namespace DeviceManager {

ProfilesPage::ProfilesPage(QWidget *parent)
    : QWidget(parent)
    , m_profileList(new QListWidget(this))
    , m_preview(new QTextEdit(this))
{
    auto *layout = new QHBoxLayout(this);
    auto *left = new QVBoxLayout();
    auto *applyButton = new QPushButton(QStringLiteral("Apply Selected Profile"), this);

    m_preview->setReadOnly(true);
    left->addWidget(m_profileList);
    left->addWidget(applyButton);
    layout->addLayout(left, 1);
    layout->addWidget(m_preview, 2);

    connect(m_profileList, &QListWidget::currentRowChanged, this, &ProfilesPage::updatePreview);
    connect(applyButton, &QPushButton::clicked, this, [this]() {
        const int row = m_profileList->currentRow();
        if (row >= 0 && row < m_profiles.size()) {
            emit applyProfileRequested(m_profiles.at(row).id);
        }
    });
}

void ProfilesPage::setProfiles(const QVector<Profile> &profiles)
{
    m_profiles = profiles;
    m_profileList->clear();
    for (const Profile &profile : m_profiles) {
        m_profileList->addItem(profile.displayName);
    }

    if (!m_profiles.isEmpty()) {
        m_profileList->setCurrentRow(0);
    }
}

void ProfilesPage::updatePreview(int row)
{
    if (row < 0 || row >= m_profiles.size()) {
        m_preview->clear();
        return;
    }

    m_preview->setPlainText(QString::fromUtf8(QJsonDocument(profileToJson(m_profiles.at(row))).toJson(QJsonDocument::Indented)));
}

} // namespace DeviceManager
