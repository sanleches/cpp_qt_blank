#pragma once

#include <QMainWindow>
#include <QListWidget>
#include <QStackedWidget>
#include <QTextEdit>

namespace MyProject {

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void displayObjectDetails(const QString &objectName, const QString &info);

private:
    QListWidget *m_sidebar;
    QStackedWidget *m_mainView;
    QTextEdit *m_detailsView;

    void setupMenuBar();
    void setupStatusBar();
    void setupSidebar();
    void setupMainView();
    void setupDetailsView();
    void updateStatusForPage(int index);
};

} // namespace MyProject
