#include "sessionmanager.h"

bool SessionManager::hasActiveSession() const
{
    return m_hasActiveSession;
}

WindowInfo SessionManager::currentWindowInfo() const
{
    return m_currentWindowInfo;
}

void SessionManager::startSession(const WindowInfo &info)
{
    if (!info.isValid) {
        return;
    }

    m_currentWindowInfo = info;
    m_sessionStartTime = QDateTime::currentDateTime();
    m_hasActiveSession = true;
}

bool SessionManager::switchSessionIfNeeded(const WindowInfo &info, ActivitySession &finishedSession)
{
    if (!info.isValid) {
        return false;
    }

    if (!m_hasActiveSession) {
        startSession(info);
        return false;
    }

    if (isSameWindow(m_currentWindowInfo, info)) {
        return false;
    }

    finishedSession.processName = m_currentWindowInfo.processName;
    finishedSession.processPath = m_currentWindowInfo.processPath;
    finishedSession.windowTitle = m_currentWindowInfo.windowTitle;
    finishedSession.startTime = m_sessionStartTime;
    finishedSession.endTime = QDateTime::currentDateTime();

    m_currentWindowInfo = info;
    m_sessionStartTime = QDateTime::currentDateTime();

    return finishedSession.isValid();
}

bool SessionManager::finishSession(ActivitySession &finishedSession)
{
    if (!m_hasActiveSession) {
        return false;
    }

    finishedSession.processName = m_currentWindowInfo.processName;
    finishedSession.processPath = m_currentWindowInfo.processPath;
    finishedSession.windowTitle = m_currentWindowInfo.windowTitle;
    finishedSession.startTime = m_sessionStartTime;
    finishedSession.endTime = QDateTime::currentDateTime();

    clear();

    return finishedSession.isValid();
}

void SessionManager::clear()
{
    m_hasActiveSession = false;
    m_currentWindowInfo = WindowInfo{};
    m_sessionStartTime = QDateTime{};
}

bool SessionManager::isSameWindow(const WindowInfo &left, const WindowInfo &right) const
{
    return left.processId == right.processId &&
           left.processName == right.processName &&
           left.windowTitle == right.windowTitle;
}
