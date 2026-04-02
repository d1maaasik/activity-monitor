#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "sessionmanager.h"

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager();

    bool initialize();
    bool insertSession(const ActivitySession &session);

    QString lastErrorText() const;
    QString databasePath() const;

private:
    bool openDatabase();
    bool createTables();

private:
    QSqlDatabase m_database;
    QString m_databasePath;
    QString m_lastErrorText;
};

#endif // DATABASEMANAGER_H
