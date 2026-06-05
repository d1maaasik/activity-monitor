#ifndef LIMITSMANAGER_H
#define LIMITSMANAGER_H

#include <QObject>
#include <QList>

struct AppLimit
{
    QString processName;

    int limitMinutes;
};

class LimitsManager : public QObject
{
    Q_OBJECT

public:
    explicit LimitsManager(QObject *parent = nullptr);

    QList<AppLimit> getLimits();

    bool addLimit(
        const QString &processName,
        int limitMinutes);

    bool removeLimit(
        const QString &processName);
};

#endif // LIMITSMANAGER_H
