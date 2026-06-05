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
    StatisticsManager statsManager;

    QList<AppStats> stats =
        statsManager.getAppStatistics();

    LimitsManager limitsManager;

    QList<AppLimit> limits =
        limitsManager.getLimits();

    QMap<QString, int> limitsMap;

    for (const AppLimit &limit : limits)
    {
        limitsMap[
            limit.processName] =
            limit.limitMinutes;
    }

    for (const AppStats &item : stats)
    {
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

        if (usedMinutes >= limitMinutes)
        {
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

            if (m_trayIcon)
            {
                m_trayIcon->showMessage(
                    "Лимит превышен",
                    message,
                    QSystemTrayIcon::Warning);
            }

            m_notifiedApps.append(
                item.processName);
        }
    }
}
