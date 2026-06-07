#include "mainwindow.h"
#include "statisticsmanager.h"
#include "limitsmanager.h"
#include "appusagelimiter.h"

#include <QStyle>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPieSeries>
#include <QPushButton>
#include <QSpinBox>
#include <QSystemTrayIcon>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTabWidget>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();

    setupTray();

    m_controller =
        new ApplicationController(this);

    connect(m_controller,
            &ApplicationController::windowInfoUpdated,
            this,
            &MainWindow::onWindowInfoUpdated);

    connect(m_controller,
            &ApplicationController::idleInfoUpdated,
            this,
            &MainWindow::onIdleInfoUpdated);

    connect(m_controller,
            &ApplicationController::statusMessageChanged,
            this,
            &MainWindow::onStatusMessageChanged);

    const bool dbOk =
        m_controller->initialize();

    m_databasePathValue->setText(
        m_controller->databasePath());

    if (!dbOk)
    {
        m_logOutput->append(
            "Ошибка БД: "
            + m_controller->databaseError());
    }
    else
    {
        m_logOutput->append(
            "Приложение запущено");
    }

    // =========================
    // LOAD STATS
    // =========================

    loadStatistics();
    connect(
        m_todayButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            m_currentPeriod = "today";
            loadStatistics();
        });

    connect(
        m_weekButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            m_currentPeriod = "week";
            loadStatistics();
        });

    connect(
        m_allButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            m_currentPeriod = "all";
            loadStatistics();
        });

    connect(
        m_reportButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            StatisticsManager statsManager;

            QList<AppStats> stats;

            QString periodText;

            if (m_currentPeriod == "today")
            {
                stats =
                    statsManager.getTodayStatistics();

                periodText =
                    "Сегодня";
            }
            else if (m_currentPeriod == "week")
            {
                stats =
                    statsManager.getWeekStatistics();

                periodText =
                    "Неделя";
            }
            else
            {
                stats =
                    statsManager.getAppStatistics();

                periodText =
                    "Всё время";
            }

            QFile file(
                "activity_report.txt");

            if (!file.open(
                    QIODevice::WriteOnly
                    | QIODevice::Text))
            {
                return;
            }

            QTextStream out(&file);

            out << "ACTIVITY MONITOR REPORT\n\n";

            out << "Период: "
                << periodText
                << "\n\n";

            int totalSeconds = 0;

            for (const AppStats &item : stats)
            {
                totalSeconds +=
                    item.totalSeconds;
            }

            out << "Общее время: "
                << totalSeconds / 60.0
                << " мин\n";

            out << "Количество приложений: "
                << stats.size()
                << "\n\n";

            out << "=========================\n\n";

            for (const AppStats &item : stats)
            {
                out
                    << item.processName
                    << "   "
                    << item.totalSeconds / 60.0
                    << " мин\n";
            }

            file.close();

            m_logOutput->append(
                "Отчёт сохранён: activity_report.txt");
        });

    // =========================
    // REALTIME UPDATE
    // =========================

    m_statisticsTimer =
        new QTimer(this);

    connect(m_statisticsTimer,
            &QTimer::timeout,
            this,
            [this]()
            {
                loadStatistics();
            });

    m_statisticsTimer->start(5000);

    // =========================
    // LIMITER
    // =========================

    m_usageLimiter =
        new AppUsageLimiter(this);

    m_usageLimiter->setTrayIcon(
        m_trayIcon);

    m_limitTimer =
        new QTimer(this);

    connect(m_limitTimer,
            &QTimer::timeout,
            this,
            [this]()
            {
                m_usageLimiter->checkLimits();
            });

    m_limitTimer->start(10000);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUi()
{
    setWindowTitle("Activity Monitor");

    resize(1400, 900);

    QWidget *centralWidget =
        new QWidget(this);

    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout =
        new QVBoxLayout(centralWidget);

    // =========================
    // STATUS
    // =========================

    QGroupBox *infoGroup =
        new QGroupBox(
            "Текущий статус",
            this);

    QFormLayout *formLayout =
        new QFormLayout(infoGroup);

    m_processNameValue = new QLabel("-");
    m_processPathValue = new QLabel("-");
    m_windowTitleValue = new QLabel("-");
    m_processIdValue = new QLabel("-");
    m_idleSecondsValue = new QLabel("0");
    m_userStateValue = new QLabel("ACTIVE");
    m_databasePathValue = new QLabel("-");

    formLayout->addRow(
        "Имя процесса:",
        m_processNameValue);

    formLayout->addRow(
        "Путь процесса:",
        m_processPathValue);

    formLayout->addRow(
        "Заголовок окна:",
        m_windowTitleValue);

    formLayout->addRow(
        "PID:",
        m_processIdValue);

    formLayout->addRow(
        "Idle:",
        m_idleSecondsValue);

    formLayout->addRow(
        "Состояние:",
        m_userStateValue);

    formLayout->addRow(
        "База данных:",
        m_databasePathValue);

    mainLayout->addWidget(infoGroup);

    // =========================
    // TABS
    // =========================

    m_tabWidget =
        new QTabWidget(this);

    QWidget *analyticsTab =
        new QWidget();

    QWidget *logsTab =
        new QWidget();

    QWidget *limitsTab =
        new QWidget();

    m_tabWidget->addTab(
        analyticsTab,
        "Аналитика");

    m_tabWidget->addTab(
        logsTab,
        "Логи");

    m_tabWidget->addTab(
        limitsTab,
        "Лимиты");

    mainLayout->addWidget(
        m_tabWidget);

    // =========================
    // ANALYTICS TAB
    // =========================

    QVBoxLayout *analyticsMainLayout =
        new QVBoxLayout(
            analyticsTab);

    QHBoxLayout *periodLayout =
        new QHBoxLayout();

    m_todayButton =
        new QPushButton("Сегодня");

    m_weekButton =
        new QPushButton("Неделя");

    m_allButton =
        new QPushButton("Всё время");

    m_reportButton =
        new QPushButton(
            "Сформировать отчёт");

    periodLayout->addWidget(m_todayButton);
    periodLayout->addWidget(m_weekButton);
    periodLayout->addWidget(m_allButton);
    periodLayout->addWidget(m_reportButton);

    analyticsMainLayout->addLayout(periodLayout);

    QHBoxLayout *analyticsLayout =
        new QHBoxLayout();

    analyticsMainLayout->addLayout(
        analyticsLayout);

    // LEFT

    QVBoxLayout *leftLayout =
        new QVBoxLayout();

    m_chartView =
        new QChartView(this);

    m_chartView->setMinimumHeight(500);

    leftLayout->addWidget(
        m_chartView);

    m_totalTimeLabel =
        new QLabel(
            "Общее время: 0 мин");

    m_totalAppsLabel =
        new QLabel(
            "Количество приложений: 0");

    leftLayout->addWidget(
        m_totalTimeLabel);

    leftLayout->addWidget(
        m_totalAppsLabel);

    analyticsLayout->addLayout(
        leftLayout,
        2);

    // RIGHT

    m_statisticsTable =
        new QTableWidget(this);

    m_statisticsTable->setColumnCount(3);

    QStringList headers;

    headers
        << "Приложение"
        << "Время"
        << "Доля";

    m_statisticsTable
        ->setHorizontalHeaderLabels(
            headers);

    m_statisticsTable
        ->horizontalHeader()
        ->setStretchLastSection(true);

    analyticsLayout->addWidget(
        m_statisticsTable,
        1);

    // =========================
    // LOGS TAB
    // =========================

    QVBoxLayout *logsLayout =
        new QVBoxLayout(logsTab);

    m_logOutput =
        new QTextEdit(this);

    m_logOutput->setReadOnly(true);

    logsLayout->addWidget(
        m_logOutput);

    // =========================
    // LIMITS TAB
    // =========================

    QVBoxLayout *limitsLayout =
        new QVBoxLayout(
            limitsTab);

    m_limitsTable =
        new QTableWidget(this);

    m_limitsTable->setColumnCount(2);

    QStringList limitHeaders;

    limitHeaders
        << "Приложение"
        << "Лимит (мин)";

    m_limitsTable
        ->setHorizontalHeaderLabels(
            limitHeaders);

    m_limitsTable
        ->horizontalHeader()
        ->setStretchLastSection(true);

    limitsLayout->addWidget(
        m_limitsTable);

    QHBoxLayout *inputLayout =
        new QHBoxLayout();

    m_processInput =
        new QLineEdit(this);

    m_processInput
        ->setPlaceholderText(
            "chrome.exe");

    m_limitInput =
        new QSpinBox(this);

    m_limitInput->setRange(
        1,
        1440);

    m_limitInput->setValue(60);

    m_addLimitButton =
        new QPushButton(
            "Добавить",
            this);

    m_removeLimitButton =
        new QPushButton(
            "Удалить",
            this);

    inputLayout->addWidget(
        m_processInput);

    inputLayout->addWidget(
        m_limitInput);

    inputLayout->addWidget(
        m_addLimitButton);

    inputLayout->addWidget(
        m_removeLimitButton);

    limitsLayout->addLayout(
        inputLayout);

    LimitsManager limitsManager;

    QList<AppLimit> limits =
        limitsManager.getLimits();

    m_limitsTable->setRowCount(
        limits.size());

    int limitRow = 0;

    for (const AppLimit &item : limits)
    {
        m_limitsTable->setItem(
            limitRow,
            0,
            new QTableWidgetItem(
                item.processName));

        m_limitsTable->setItem(
            limitRow,
            1,
            new QTableWidgetItem(
                QString::number(
                    item.limitMinutes)));

        limitRow++;
    }

    connect(m_addLimitButton,
            &QPushButton::clicked,
            this,
            [this]()
            {
                QString processName =
                    m_processInput->text();

                int limitMinutes =
                    m_limitInput->value();

                if (processName.isEmpty())
                {
                    return;
                }

                LimitsManager manager;

                manager.addLimit(
                    processName,
                    limitMinutes);

                int row =
                    m_limitsTable->rowCount();

                m_limitsTable->insertRow(
                    row);

                m_limitsTable->setItem(
                    row,
                    0,
                    new QTableWidgetItem(
                        processName));

                m_limitsTable->setItem(
                    row,
                    1,
                    new QTableWidgetItem(
                        QString::number(
                            limitMinutes)));

                m_processInput->clear();
            });

    connect(m_removeLimitButton,
            &QPushButton::clicked,
            this,
            [this]()
            {
                int row =
                    m_limitsTable->currentRow();

                if (row < 0)
                {
                    return;
                }

                QString processName =
                    m_limitsTable
                        ->item(row, 0)
                        ->text();

                LimitsManager manager;

                manager.removeLimit(
                    processName);

                m_limitsTable->removeRow(
                    row);
            });
}

void MainWindow::loadStatistics()
{
    StatisticsManager statsManager;

    QList<AppStats> stats;

    if (m_currentPeriod == "today")
    {
        stats =
            statsManager.getTodayStatistics();
    }
    else if (m_currentPeriod == "week")
    {
        stats =
            statsManager.getWeekStatistics();
    }
    else
    {
        stats =
            statsManager.getAppStatistics();
    }

    m_statisticsTable->setRowCount(
        stats.size());

    int totalSeconds = 0;

    for (const AppStats &item : stats)
    {
        totalSeconds +=
            item.totalSeconds;
    }

    int row = 0;

    for (const AppStats &item : stats)
    {
        double percent = 0;

        if (totalSeconds > 0)
        {
            percent =
                (double)item.totalSeconds
                / totalSeconds
                * 100.0;
        }

        QString timeText =
            QString::number(
                item.totalSeconds / 60.0,
                'f',
                1)
            + " мин";

        QString percentText =
            QString::number(
                percent,
                'f',
                1)
            + "%";

        m_statisticsTable->setItem(
            row,
            0,
            new QTableWidgetItem(
                item.processName));

        m_statisticsTable->setItem(
            row,
            1,
            new QTableWidgetItem(
                timeText));

        m_statisticsTable->setItem(
            row,
            2,
            new QTableWidgetItem(
                percentText));

        row++;
    }

    QPieSeries *series =
        new QPieSeries();

    QStringList colors =
        {
            "#FF6B6B",
            "#4ECDC4",
            "#45B7D1",
            "#96CEB4",
            "#FFEAA7",
            "#DDA0DD",
            "#FF9F43",
            "#54A0FF"
        };

    int colorIndex = 0;

    for (const AppStats &item : stats)
    {
        double minutes =
            item.totalSeconds / 60.0;

        if (minutes <= 0)
        {
            continue;
        }

        QPieSlice *slice =
            series->append(
                item.processName,
                minutes);

        slice->setColor(
            QColor(
                colors[
                    colorIndex
                    % colors.size()]));

        double percent = 0;

        if (totalSeconds > 0)
        {
            percent =
                (double)item.totalSeconds
                / totalSeconds
                * 100.0;
        }

        if (percent >= 10.0)
        {
            slice->setLabelVisible(true);

            slice->setLabelColor(Qt::white);

            slice->setLabel(
                QString("%1\n%2%")
                    .arg(item.processName)
                    .arg(QString::number(percent, 'f', 1)));
        }
        else
        {
            slice->setLabelVisible(false);
        }

        colorIndex++;
    }

    QChart *chart =
        new QChart();

    chart->addSeries(series);

    chart->setTitle(
        "Аналитика использования приложений");

    chart->setBackgroundBrush(
        QColor(30, 30, 30));

    chart->setPlotAreaBackgroundBrush(
        QColor(30, 30, 30));

    chart->setTitleBrush(Qt::white);

    chart->legend()->setVisible(true);

    chart->legend()->setAlignment(
        Qt::AlignRight);

    chart->legend()->setLabelColor(
        Qt::white);

    m_chartView->setStyleSheet(
        "background: transparent;");

    m_chartView->setRenderHint(
        QPainter::Antialiasing);

    m_chartView->setChart(chart);

    m_totalTimeLabel->setText(
        "Общее время: "
        + QString::number(
            totalSeconds / 60.0,
            'f',
            1)
        + " мин");

    m_totalAppsLabel->setText(
        "Количество приложений: "
        + QString::number(
            stats.size()));
}

void MainWindow::setupTray()
{
    m_trayIcon =
        new QSystemTrayIcon(this);

    m_trayIcon->setIcon(
        style()->standardIcon(
            QStyle::SP_ComputerIcon));

    m_trayMenu =
        new QMenu(this);

    QAction *showAction =
        new QAction(
            "Открыть",
            this);

    QAction *quitAction =
        new QAction(
            "Выход",
            this);

    connect(showAction,
            &QAction::triggered,
            this,
            [this]()
            {
                showNormal();

                activateWindow();
            });

    connect(quitAction,
            &QAction::triggered,
            this,
            [this]()
            {
                qApp->quit();
            });

    m_trayMenu->addAction(
        showAction);

    m_trayMenu->addAction(
        quitAction);

    m_trayIcon->setContextMenu(
        m_trayMenu);

    m_trayIcon->show();
}

void MainWindow::closeEvent(
    QCloseEvent *event)
{
    hide();

    m_trayIcon->showMessage(
        "Activity Monitor",
        "Приложение продолжает работать в фоне");

    event->ignore();
}

void MainWindow::onWindowInfoUpdated(
    const WindowInfo &info)
{
    if (!info.isValid)
    {
        return;
    }

    m_processNameValue->setText(
        info.processName);

    m_processPathValue->setText(
        info.processPath);

    m_windowTitleValue->setText(
        info.windowTitle);

    m_processIdValue->setText(
        QString::number(
            info.processId));
}

void MainWindow::onIdleInfoUpdated(
    quint64 idleSeconds,
    bool isIdle)
{
    m_idleSecondsValue->setText(
        QString::number(
            idleSeconds));

    m_userStateValue->setText(
        isIdle
            ? "IDLE"
            : "ACTIVE");
}

void MainWindow::onStatusMessageChanged(
    const QString &message)
{
    m_logOutput->append(message);
}
