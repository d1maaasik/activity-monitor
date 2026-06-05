#include "databasemanager.h"

#include <QCoreApplication>
#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

DatabaseManager::DatabaseManager()
{
    QString appDir = QCoreApplication::applicationDirPath();
    QDir dir(appDir);

    if (!dir.exists("data")) {
        dir.mkdir("data");
    }

    m_databasePath = dir.filePath("data/activity_monitor.db");
}

bool DatabaseManager::initialize()
{
    if (!openDatabase()) {
        return false;
    }

    return createTables();
}

bool DatabaseManager::openDatabase()
{
    if (QSqlDatabase::contains("activity_connection")) {
        m_database = QSqlDatabase::database("activity_connection");
    } else {
        m_database = QSqlDatabase::addDatabase("QSQLITE", "activity_connection");
        m_database.setDatabaseName(m_databasePath);
    }

    if (!m_database.open()) {
        m_lastErrorText = m_database.lastError().text();
        return false;
    }

    return true;
}

bool DatabaseManager::createTables()
{
    QSqlQuery query(m_database);

    // =========================
    // activity_sessions
    // =========================

    const QString createSessionsTable = R"(

        CREATE TABLE IF NOT EXISTS activity_sessions (

            id INTEGER PRIMARY KEY AUTOINCREMENT,

            process_name TEXT NOT NULL,

            process_path TEXT,

            window_title TEXT,

            start_time TEXT NOT NULL,

            end_time TEXT NOT NULL,

            duration_seconds INTEGER NOT NULL
        )

    )";

    if (!query.exec(createSessionsTable))
    {
        m_lastErrorText =
            query.lastError().text();

        return false;
    }

    // =========================
    // app_limits
    // =========================

    const QString createLimitsTable = R"(

        CREATE TABLE IF NOT EXISTS app_limits (

            id INTEGER PRIMARY KEY AUTOINCREMENT,

            process_name TEXT UNIQUE NOT NULL,

            limit_minutes INTEGER NOT NULL
        )

    )";

    if (!query.exec(createLimitsTable))
    {
        m_lastErrorText =
            query.lastError().text();

        return false;
    }

    return true;
}

bool DatabaseManager::insertSession(const ActivitySession &session)
{
    if (!session.isValid()) {
        m_lastErrorText = "Попытка сохранить невалидную сессию.";
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(R"(
        INSERT INTO activity_sessions (
            process_name,
            process_path,
            window_title,
            start_time,
            end_time,
            duration_seconds
        ) VALUES (?, ?, ?, ?, ?, ?)
    )");

    query.addBindValue(session.processName);
    query.addBindValue(session.processPath);
    query.addBindValue(session.windowTitle);
    query.addBindValue(session.startTime.toString(Qt::ISODate));
    query.addBindValue(session.endTime.toString(Qt::ISODate));
    query.addBindValue(session.durationSeconds());

    if (!query.exec()) {
        m_lastErrorText = query.lastError().text();
        return false;
    }

    return true;
}

QString DatabaseManager::lastErrorText() const
{
    return m_lastErrorText;
}

QString DatabaseManager::databasePath() const
{
    return m_databasePath;
}
