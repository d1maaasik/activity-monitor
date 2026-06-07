#include "statisticsmanager.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

StatisticsManager::StatisticsManager(QObject *parent)
    : QObject(parent)
{
}

QList<AppStats> StatisticsManager::getAppStatistics()
{
    qDebug() << "=== APP STATISTICS ===";

    QSqlDatabase db =
        QSqlDatabase::database("activity_connection");

    qDebug() << "Database open:" << db.isOpen();

    qDebug() << "Tables:" << db.tables();

    QList<AppStats> stats;

    QSqlQuery query(db);

    QString sql =
        "SELECT process_name, "
        "SUM(duration_seconds) as total_time "
        "FROM activity_sessions "
        "GROUP BY process_name "
        "ORDER BY total_time DESC";

    qDebug() << "Executing query...";
    qDebug() << sql;

    if (!query.exec(sql))
    {
        qDebug() << "Failed to get app statistics:"
                 << query.lastError().text();

        return stats;
    }

    int counter = 0;

    while (query.next())
    {
        counter++;

        qDebug() << "ROW FOUND";

        qDebug() << query.value("process_name").toString();
        qDebug() << query.value("total_time").toInt();

        AppStats item;

        item.processName =
            query.value("process_name").toString();

        item.totalSeconds =
            query.value("total_time").toInt();

        stats.append(item);
    }

    qDebug() << "Total rows:" << counter;

    return stats;
}

QList<DailyStats> StatisticsManager::getDailyStatistics()
{
    QList<DailyStats> stats;

    QSqlDatabase db =
        QSqlDatabase::database("activity_connection");

    QSqlQuery query(db);

    QString sql =
        "SELECT DATE(start_time) as day, "
        "SUM(duration_seconds) as total_time "
        "FROM activity_sessions "
        "GROUP BY day "
        "ORDER BY day ASC";

    if (!query.exec(sql))
    {
        qDebug() << "Failed to get daily statistics:"
                 << query.lastError().text();

        return stats;
    }

    while (query.next())
    {
        DailyStats item;

        item.day =
            query.value("day").toString();

        item.totalSeconds =
            query.value("total_time").toInt();

        stats.append(item);
    }

    return stats;
}

QList<WeeklyStats> StatisticsManager::getWeeklyStatistics()
{
    QList<WeeklyStats> stats;

    QSqlDatabase db =
        QSqlDatabase::database("activity_connection");

    QSqlQuery query(db);

    QString sql =
        "SELECT STRFTIME('%Y-%W', start_time) as week, "
        "SUM(duration_seconds) as total_time "
        "FROM activity_sessions "
        "GROUP BY week "
        "ORDER BY week ASC";

    if (!query.exec(sql))
    {
        qDebug() << "Failed to get weekly statistics:"
                 << query.lastError().text();

        return stats;
    }

    while (query.next())
    {
        WeeklyStats item;

        item.week =
            query.value("week").toString();

        item.totalSeconds =
            query.value("total_time").toInt();

        stats.append(item);
    }

    return stats;
}
QList<AppStats> StatisticsManager::getTodayStatistics()
{
    QList<AppStats> stats;

    QSqlDatabase db =
        QSqlDatabase::database("activity_connection");

    QSqlQuery query(db);

    QString sql =
        "SELECT process_name, "
        "SUM(duration_seconds) as total_time "
        "FROM activity_sessions "
        "WHERE DATE(start_time) = DATE('now') "
        "GROUP BY process_name "
        "ORDER BY total_time DESC";

    if (!query.exec(sql))
    {
        qDebug() << "Failed to get today statistics:"
                 << query.lastError().text();

        return stats;
    }

    while (query.next())
    {
        AppStats item;

        item.processName =
            query.value("process_name").toString();

        item.totalSeconds =
            query.value("total_time").toInt();

        stats.append(item);
    }

    return stats;
}

QList<AppStats> StatisticsManager::getWeekStatistics()
{
    QList<AppStats> stats;

    QSqlDatabase db =
        QSqlDatabase::database("activity_connection");

    QSqlQuery query(db);

    QString sql =
        "SELECT process_name, "
        "SUM(duration_seconds) as total_time "
        "FROM activity_sessions "
        "WHERE start_time >= datetime('now', '-7 day') "
        "GROUP BY process_name "
        "ORDER BY total_time DESC";

    if (!query.exec(sql))
    {
        qDebug() << "Failed to get week statistics:"
                 << query.lastError().text();

        return stats;
    }

    while (query.next())
    {
        AppStats item;

        item.processName =
            query.value("process_name").toString();

        item.totalSeconds =
            query.value("total_time").toInt();

        stats.append(item);
    }

    return stats;
}
