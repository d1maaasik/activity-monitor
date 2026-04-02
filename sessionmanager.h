#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include "activewindowtracker.h"

#include <QDateTime>

struct ActivitySession
{
    QString processName;
    QString processPath;
    QString windowTitle;
    QDateTime startTime;
    QDateTime endTime;

    qint64 durationSeconds() const
    {
        return startTime.secsTo(endTime);
    }

    bool isValid() const
    {
        return startTime.isValid() &&
               endTime.isValid() &&
               endTime >= startTime &&
               !processName.isEmpty();
    }
};

class SessionManager
{
public:
    SessionManager() = default;

    bool hasActiveSession() const;
    WindowInfo currentWindowInfo() const;

    void startSession(const WindowInfo &info);
    bool switchSessionIfNeeded(const WindowInfo &info, ActivitySession &finishedSession);
    bool finishSession(ActivitySession &finishedSession);
    void clear();

private:
    bool isSameWindow(const WindowInfo &left, const WindowInfo &right) const;

private:
    bool m_hasActiveSession = false;
    WindowInfo m_currentWindowInfo;
    QDateTime m_sessionStartTime;
};

#endif // SESSIONMANAGER_H
