#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTableWidget>
#include "activewindowtracker.h"
#include "applicationcontroller.h"

#include <QMainWindow>

class QLabel;
class QTextEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onWindowInfoUpdated(const WindowInfo &info);
    void onIdleInfoUpdated(quint64 idleSeconds, bool isIdle);
    void onStatusMessageChanged(const QString &message);

private:
    void setupUi();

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
    QTableWidget *m_statisticsTable;
};

#endif // MAINWINDOW_H
