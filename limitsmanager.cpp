#include "limitsmanager.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QDebug>

LimitsManager::LimitsManager(QObject *parent)
    : QObject(parent)
{
}

QList<AppLimit> LimitsManager::getLimits()
{
    QList<AppLimit> limits;

    QSqlDatabase db =
        QSqlDatabase::database(
            "activity_connection");

    QSqlQuery query(db);

    QString sql =
        "SELECT process_name, limit_minutes "
        "FROM app_limits "
        "ORDER BY process_name ASC";

    if (!query.exec(sql))
    {
        qDebug()
        << "Failed to get limits:"
        << query.lastError().text();

        return limits;
    }

    while (query.next())
    {
        AppLimit item;

        item.processName =
            query.value(
                     "process_name")
                .toString();

        item.limitMinutes =
            query.value(
                     "limit_minutes")
                .toInt();

        limits.append(item);
    }

    return limits;
}

bool LimitsManager::addLimit(
    const QString &processName,
    int limitMinutes)
{
    QSqlDatabase db =
        QSqlDatabase::database(
            "activity_connection");

    QSqlQuery query(db);

    query.prepare(R"(

        INSERT OR REPLACE INTO app_limits (
            process_name,
            limit_minutes
        )

        VALUES (?, ?)

    )");

    query.addBindValue(processName);

    query.addBindValue(limitMinutes);

    if (!query.exec())
    {
        qDebug()
        << "Failed to add limit:"
        << query.lastError().text();

        return false;
    }

    return true;
}

bool LimitsManager::removeLimit(
    const QString &processName)
{
    QSqlDatabase db =
        QSqlDatabase::database(
            "activity_connection");

    QSqlQuery query(db);

    query.prepare(R"(

        DELETE FROM app_limits
        WHERE process_name = ?

    )");

    query.addBindValue(processName);

    if (!query.exec())
    {
        qDebug()
        << "Failed to remove limit:"
        << query.lastError().text();

        return false;
    }

    return true;
}
