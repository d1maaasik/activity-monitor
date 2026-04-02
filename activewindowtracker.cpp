#include "activewindowtracker.h"

#ifdef Q_OS_WIN
#include <windows.h>
#include <psapi.h>
#include <QStringList>
#endif

WindowInfo ActiveWindowTracker::getActiveWindowInfo() const
{
    WindowInfo info;

#ifdef Q_OS_WIN
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) {
        return info;
    }

    wchar_t titleBuffer[512];
    int titleLength = GetWindowTextW(hwnd, titleBuffer, 512);
    QString windowTitle = (titleLength > 0)
                              ? QString::fromWCharArray(titleBuffer, titleLength)
                              : QString();

    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (processId == 0) {
        return info;
    }

    HANDLE processHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    QString processPath;
    QString processName;

    if (processHandle) {
        wchar_t processBuffer[MAX_PATH];
        DWORD size = MAX_PATH;

        if (QueryFullProcessImageNameW(processHandle, 0, processBuffer, &size)) {
            processPath = QString::fromWCharArray(processBuffer, static_cast<int>(size));

            QString normalized = processPath;
            normalized.replace("\\", "/");
            QStringList parts = normalized.split("/", Qt::SkipEmptyParts);
            if (!parts.isEmpty()) {
                processName = parts.last();
            }
        }

        CloseHandle(processHandle);
    }

    info.windowTitle = windowTitle;
    info.processPath = processPath;
    info.processName = processName;
    info.processId = static_cast<qint64>(processId);
    info.isValid = true;
#endif

    return info;
}
