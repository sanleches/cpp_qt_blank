#pragma once

#include <DeviceManager/domain/Profile.hpp>

#include <QWidget>
#include <QVector>

class QListWidget;
class QTextEdit;

namespace DeviceManager {

class ProfilesPage final : public QWidget {
    Q_OBJECT

public:
    explicit ProfilesPage(QWidget *parent = nullptr);

    void setProfiles(const QVector<Profile> &profiles);

signals:
    void applyProfileRequested(QString profileId);

private:
    void updatePreview(int row);

    QVector<Profile> m_profiles;
    QListWidget *m_profileList;
    QTextEdit *m_preview;
};

} // namespace DeviceManager
