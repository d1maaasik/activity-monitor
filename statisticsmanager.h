#pragma once

#include <QObject>
#include <QList>
#include <QString>

struct AppStats
{
    QString processName;
    int totalSeconds;
};

struct DailyStats
{
    QString day;
    int totalSeconds;
};

struct WeeklyStats
{
    QString week;
    int totalSeconds;
};

class StatisticsManager : public QObject
{
    Q_OBJECT

public:
    explicit StatisticsManager(QObject *parent = nullptr);

    QList<AppStats> getAppStatistics();
    QList<DailyStats> getDailyStatistics();
    QList<WeeklyStats> getWeeklyStatistics();
};
