#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTimer>
#include <QMainWindow>
#include <QTableWidget>
#include <QTabWidget>
#include <QChartView>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QCloseEvent>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include "limitsmanager.h"
#include "activewindowtracker.h"
#include "applicationcontroller.h"
#include "appusagelimiter.h"

class QLabel;
class QTextEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onWindowInfoUpdated(const WindowInfo &info);
    void onIdleInfoUpdated(quint64 idleSeconds, bool isIdle);
    void onStatusMessageChanged(const QString &message);

private:
    void setupUi();
    void setupTray();
    void loadStatistics();

private:
    ApplicationController *m_controller = nullptr;

    QLabel *m_processNameValue = nullptr;
    QLabel *m_processPathValue = nullptr;
    QLabel *m_windowTitleValue = nullptr;
    QLabel *m_processIdValue = nullptr;
    QLabel *m_idleSecondsValue = nullptr;
    QLabel *m_userStateValue = nullptr;
    QLabel *m_databasePathValue = nullptr;
    QTextEdit *m_logOutput = nullptr;
    QTableWidget *m_statisticsTable = nullptr;
    QChartView *m_chartView = nullptr;
    QTabWidget *m_tabWidget = nullptr;
    QLabel *m_totalTimeLabel = nullptr;
    QLabel *m_totalAppsLabel = nullptr;
    QSystemTrayIcon *m_trayIcon = nullptr;
    QMenu *m_trayMenu = nullptr;
    AppUsageLimiter *m_usageLimiter = nullptr;
    QTimer *m_limitTimer = nullptr;
    QTimer *m_statisticsTimer = nullptr;
    QTableWidget *m_limitsTable = nullptr;
    QLineEdit *m_processInput = nullptr;
    QSpinBox *m_limitInput = nullptr;
    QPushButton *m_addLimitButton = nullptr;
    QPushButton *m_removeLimitButton = nullptr;
    QPushButton *m_todayButton = nullptr;
    QPushButton *m_weekButton = nullptr;
    QPushButton *m_allButton = nullptr;
    QPushButton *m_reportButton = nullptr;
    QString m_currentPeriod = "all";

};

#endif // MAINWINDOW_H
