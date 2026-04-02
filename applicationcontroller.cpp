#include "applicationcontroller.h"

ApplicationController::ApplicationController(QObject *parent)
    : QObject(parent)
{
    m_timer.setInterval(1000);
    connect(&m_timer, &QTimer::timeout, this, &ApplicationController::updateState);
}

ApplicationController::~ApplicationController()
{
    ActivitySession finishedSession;
    if (m_sessionManager.finishSession(finishedSession)) {
        saveFinishedSession(finishedSession);
    }
}

bool ApplicationController::initialize()
{
    const bool dbOk = m_databaseManager.initialize();

    if (dbOk) {
        emit statusMessageChanged("База данных успешно инициализирована.");
    } else {
        emit statusMessageChanged("Ошибка БД: " + m_databaseManager.lastErrorText());
    }

    m_timer.start();
    updateState();

    return dbOk;
}

QString ApplicationController::databasePath() const
{
    return m_databaseManager.databasePath();
}

QString ApplicationController::databaseError() const
{
    return m_databaseManager.lastErrorText();
}

void ApplicationController::updateState()
{
    const quint64 idleSeconds = m_idleDetector.getIdleSeconds();
    const bool isIdle = m_idleDetector.isUserIdle(m_idleThresholdSeconds);

    emit idleInfoUpdated(idleSeconds, isIdle);

    if (isIdle) {
        ActivitySession finishedSession;
        if (m_sessionManager.finishSession(finishedSession)) {
            saveFinishedSession(finishedSession);
            emit statusMessageChanged(
                "Сессия завершена по IDLE: " +
                finishedSession.processName + " | " +
                QString::number(finishedSession.durationSeconds()) + " сек."
                );
        }
        return;
    }

    const WindowInfo info = m_windowTracker.getActiveWindowInfo();
    emit windowInfoUpdated(info);

    if (!info.isValid) {
        return;
    }

    ActivitySession finishedSession;
    if (m_sessionManager.switchSessionIfNeeded(info, finishedSession)) {
        saveFinishedSession(finishedSession);
        emit statusMessageChanged(
            "Сохранена сессия: " +
            finishedSession.processName + " | " +
            QString::number(finishedSession.durationSeconds()) + " сек."
            );
        return;
    }

    if (!m_sessionManager.hasActiveSession()) {
        m_sessionManager.startSession(info);
        emit statusMessageChanged("Новая сессия: " + info.processName);
    }
}

void ApplicationController::saveFinishedSession(const ActivitySession &session)
{
    if (!m_databaseManager.insertSession(session)) {
        emit statusMessageChanged("Ошибка сохранения сессии: " + m_databaseManager.lastErrorText());
    }
}
