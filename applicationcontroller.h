#ifndef APPLICATIONCONTROLLER_H
#define APPLICATIONCONTROLLER_H

#include "activewindowtracker.h"
#include "databasemanager.h"
#include "idledetector.h"
#include "sessionmanager.h"

#include <QObject>
#include <QTimer>

class ApplicationController : public QObject
{
    Q_OBJECT

public:
    explicit ApplicationController(QObject *parent = nullptr);
    ~ApplicationController();

    bool initialize();

    QString databasePath() const;
    QString databaseError() const;

signals:
    void windowInfoUpdated(const WindowInfo &info);
    void idleInfoUpdated(quint64 idleSeconds, bool isIdle);
    void statusMessageChanged(const QString &message);

private slots:
    void updateState();

private:
    void saveFinishedSession(const ActivitySession &session);

private:
    ActiveWindowTracker m_windowTracker;
    IdleDetector m_idleDetector;
    DatabaseManager m_databaseManager;
    SessionManager m_sessionManager;
    QTimer m_timer;
    quint64 m_idleThresholdSeconds = 60;
};

#endif // APPLICATIONCONTROLLER_H
