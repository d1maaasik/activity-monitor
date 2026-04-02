#include "idledetector.h"

#ifdef Q_OS_WIN
#include <windows.h>
#endif

quint64 IdleDetector::getIdleMilliseconds() const
{
#ifdef Q_OS_WIN
    LASTINPUTINFO lastInputInfo;
    lastInputInfo.cbSize = sizeof(LASTINPUTINFO);

    if (!GetLastInputInfo(&lastInputInfo)) {
        return 0;
    }

    DWORD currentTick = GetTickCount();
    DWORD idleTime = currentTick - lastInputInfo.dwTime;
    return static_cast<quint64>(idleTime);
#else
    return 0;
#endif
}

quint64 IdleDetector::getIdleSeconds() const
{
    return getIdleMilliseconds() / 1000;
}

bool IdleDetector::isUserIdle(quint64 thresholdSeconds) const
{
    return getIdleSeconds() >= thresholdSeconds;
}
