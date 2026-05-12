#include <MyProject/MainWindow.hpp>
#include <MyProject/DemoSections.hpp>
#include <MyProject/public.hpp>

#include <QAction>
#include <QLabel>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTextEdit>
#include <QVBoxLayout>

namespace MyProject {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_sidebar(new QListWidget(this)),
      m_mainView(new QStackedWidget(this)),
      m_detailsView(new QTextEdit(this))
{
    setWindowTitle(applicationName());
    resize(980, 640);

    setupMenuBar();
    setupStatusBar();
    setupSidebar();
    setupMainView();
    setupDetailsView();

    auto *splitter = new QSplitter(this);
    splitter->addWidget(m_sidebar);
    splitter->addWidget(m_mainView);
    splitter->addWidget(m_detailsView);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setStretchFactor(2, 1);
    splitter->setSizes({180, 520, 280});
    setCentralWidget(splitter);

    connect(m_sidebar, &QListWidget::currentRowChanged, m_mainView, &QStackedWidget::setCurrentIndex);
    connect(m_sidebar, &QListWidget::currentRowChanged, this, &MainWindow::updateStatusForPage);
    m_sidebar->setCurrentRow(0);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupMenuBar() {
    auto *fileMenu = menuBar()->addMenu("&File");
    auto *exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    auto *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("&About", this, [this]() {
        QMessageBox::information(
            this,
            QStringLiteral("About"),
            QStringLiteral("%1\nVersion %2\n\nStarter Qt Widgets template.")
                .arg(applicationName(), applicationVersion()));
    });
}

void MainWindow::setupStatusBar() {
    statusBar()->showMessage(QStringLiteral("Ready"));
}

void MainWindow::setupSidebar() {
    m_sidebar->setMinimumWidth(160);
    m_sidebar->addItem(QStringLiteral("Welcome"));
    m_sidebar->addItem(QStringLiteral("Counter Demo"));
    m_sidebar->addItem(QStringLiteral("Project Info"));
}

void MainWindow::setupMainView() {
    auto *welcomePage = new QWidget(this);
    auto *welcomeLayout = new QVBoxLayout(welcomePage);
    auto *title = new QLabel(QStringLiteral("%1").arg(applicationName()), welcomePage);
    auto *subtitle = new QLabel(
        QStringLiteral("Simple Qt Widgets starter app with a clean structure."), welcomePage);

    title->setObjectName(QStringLiteral("welcomeTitle"));
    title->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    subtitle->setWordWrap(true);

    welcomeLayout->addWidget(title);
    welcomeLayout->addWidget(subtitle);
    welcomeLayout->addStretch();

    m_mainView->addWidget(welcomePage);
    m_mainView->addWidget(new DemoCounterSection(this));
    m_mainView->addWidget(new DemoStatusSection(this));
}

void MainWindow::setupDetailsView() {
    m_detailsView->setReadOnly(true);
    m_detailsView->setPlainText(
        QStringLiteral("Details panel\n\nUse this for logs, selected object details, or context help."));
}

void MainWindow::displayObjectDetails(const QString &objectName, const QString &info) {
    m_detailsView->setHtml(QStringLiteral("<b>%1</b><br>%2").arg(objectName, info));
}

void MainWindow::updateStatusForPage(int index)
{
    if (index < 0 || index >= m_sidebar->count()) {
        statusBar()->showMessage(QStringLiteral("Ready"));
        return;
    }

    statusBar()->showMessage(QStringLiteral("Viewing: %1").arg(m_sidebar->item(index)->text()));
}

} // namespace MyProject
