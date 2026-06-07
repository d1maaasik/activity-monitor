#include "appusagelimiter.h"

#include "statisticsmanager.h"
#include "limitsmanager.h"

#include <QDebug>
#include <QSystemTrayIcon>

AppUsageLimiter::AppUsageLimiter(QObject *parent)
    : QObject(parent)
{
}

void AppUsageLimiter::setTrayIcon(
    QSystemTrayIcon *trayIcon)
{
    m_trayIcon = trayIcon;
}

void AppUsageLimiter::checkLimits()
{
    qDebug() << "===== CHECK LIMITS =====";

    StatisticsManager statsManager;

    QList<AppStats> stats =
        statsManager.getAppStatistics();

    LimitsManager limitsManager;

    QList<AppLimit> limits =
        limitsManager.getLimits();

    qDebug() << "LIMITS COUNT:"
             << limits.size();

    for (const AppLimit &limit : limits)
    {
        qDebug()
        << "LIMIT:"
        << limit.processName
        << limit.limitMinutes;
    }

    QMap<QString, int> limitsMap;

    for (const AppLimit &limit : limits)
    {
        limitsMap[
            limit.processName] =
            limit.limitMinutes;
    }

    for (const AppStats &item : stats)
    {
        qDebug()
        << "APP:"
        << item.processName
        << "SECONDS:"
        << item.totalSeconds;

        if (!limitsMap.contains(
                item.processName))
        {
            continue;
        }

        int usedMinutes =
            item.totalSeconds / 60;

        int limitMinutes =
            limitsMap[
                item.processName];

        qDebug()
            << "COMPARE:"
            << item.processName
            << usedMinutes
            << limitMinutes;

        if (usedMinutes >= limitMinutes)
        {
            qDebug()
            << "LIMIT EXCEEDED!";

            if (m_notifiedApps.contains(
                    item.processName))
            {
                continue;
            }

            QString message =
                item.processName
                + " превысил лимит ("
                + QString::number(
                    limitMinutes)
                + " мин)";

            qDebug() << message;
            qDebug() << "Tray icon pointer:" << m_trayIcon;
            if (m_trayIcon)
            {
                qDebug()
                << "SHOWING NOTIFICATION";

                m_trayIcon->showMessage(
                    "Лимит превышен",
                    message,
                    QSystemTrayIcon::Warning,
                    10000);
            }

            m_notifiedApps.append(
                item.processName);
        }
    }
}
