#ifndef ACTIVEWINDOWTRACKER_H
#define ACTIVEWINDOWTRACKER_H

#include <QString>

struct WindowInfo
{
    QString windowTitle;
    QString processPath;
    QString processName;
    qint64 processId = 0;
    bool isValid = false;
};

class ActiveWindowTracker
{
public:
    WindowInfo getActiveWindowInfo() const;
};

#endif // ACTIVEWINDOWTRACKER_H
