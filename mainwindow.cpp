#include "mainwindow.h"
#include <QTableWidgetItem>
#include "statisticsmanager.h"
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QHeaderView>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();

    m_controller = new ApplicationController(this);

    connect(m_controller, &ApplicationController::windowInfoUpdated,
            this, &MainWindow::onWindowInfoUpdated);

    connect(m_controller, &ApplicationController::idleInfoUpdated,
            this, &MainWindow::onIdleInfoUpdated);

    connect(m_controller, &ApplicationController::statusMessageChanged,
            this, &MainWindow::onStatusMessageChanged);

    const bool dbOk = m_controller->initialize();

    m_databasePathValue->setText(m_controller->databasePath());

    if (!dbOk) {
        m_logOutput->append("Ошибка инициализации БД: " + m_controller->databaseError());
    } else {
        m_logOutput->append("Приложение запущено.");
    }
    StatisticsManager statsManager;

    QList<AppStats> stats =
        statsManager.getAppStatistics();

    m_statisticsTable->setRowCount(stats.size());

    int row = 0;

    for (const AppStats &item : stats)
    {
        auto *nameItem =
            new QTableWidgetItem(item.processName);

        auto *timeItem =
            new QTableWidgetItem(
                QString::number(item.totalSeconds));

        m_statisticsTable->setItem(row, 0, nameItem);
        m_statisticsTable->setItem(row, 1, timeItem);

        row++;
    }
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUi()
{
    setWindowTitle("Activity Monitor");
    resize(800, 500);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);

    auto *infoGroup = new QGroupBox("Текущий статус", this);
    auto *formLayout = new QFormLayout(infoGroup);

    m_processNameValue = new QLabel("-");
    m_processPathValue = new QLabel("-");
    m_windowTitleValue = new QLabel("-");
    m_processIdValue = new QLabel("-");
    m_idleSecondsValue = new QLabel("0");
    m_userStateValue = new QLabel("ACTIVE");
    m_databasePathValue = new QLabel("-");

    m_processPathValue->setWordWrap(true);
    m_windowTitleValue->setWordWrap(true);
    m_databasePathValue->setWordWrap(true);

    formLayout->addRow("Имя процесса:", m_processNameValue);
    formLayout->addRow("Путь процесса:", m_processPathValue);
    formLayout->addRow("Заголовок окна:", m_windowTitleValue);
    formLayout->addRow("PID:", m_processIdValue);
    formLayout->addRow("Idle (сек):", m_idleSecondsValue);
    formLayout->addRow("Состояние пользователя:", m_userStateValue);
    formLayout->addRow("Путь к БД:", m_databasePathValue);

    m_logOutput = new QTextEdit(this);
    m_statisticsTable = new QTableWidget(this);

    m_statisticsTable->setColumnCount(2);

    QStringList headers;
    headers << "Приложение"
            << "Время (сек)";

    m_statisticsTable->setHorizontalHeaderLabels(headers);

    m_statisticsTable->horizontalHeader()->setStretchLastSection(true);
    m_logOutput->setReadOnly(true);

    auto *logGroup = new QGroupBox("Лог", this);
    auto *logLayout = new QVBoxLayout(logGroup);
    logLayout->addWidget(m_logOutput);

    mainLayout->addWidget(infoGroup);
    auto *statsGroup = new QGroupBox("Статистика", this);

    auto *statsLayout = new QVBoxLayout(statsGroup);

    statsLayout->addWidget(m_statisticsTable);

    mainLayout->addWidget(statsGroup);
    mainLayout->addWidget(logGroup);
}

void MainWindow::onWindowInfoUpdated(const WindowInfo &info)
{
    if (!info.isValid) {
        m_processNameValue->setText("-");
        m_processPathValue->setText("-");
        m_windowTitleValue->setText("-");
        m_processIdValue->setText("-");
        return;
    }

    m_processNameValue->setText(info.processName.isEmpty() ? "-" : info.processName);
    m_processPathValue->setText(info.processPath.isEmpty() ? "-" : info.processPath);
    m_windowTitleValue->setText(info.windowTitle.isEmpty() ? "(без заголовка)" : info.windowTitle);
    m_processIdValue->setText(QString::number(info.processId));
}

void MainWindow::onIdleInfoUpdated(quint64 idleSeconds, bool isIdle)
{
    m_idleSecondsValue->setText(QString::number(idleSeconds));
    m_userStateValue->setText(isIdle ? "IDLE" : "ACTIVE");
}

void MainWindow::onStatusMessageChanged(const QString &message)
{
    m_logOutput->append(message);
}
