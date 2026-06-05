#ifndef APPUSAGELIMITER_H
#define APPUSAGELIMITER_H

#include <QObject>
#include <QMap>
#include <QStringList>

class QSystemTrayIcon;

class AppUsageLimiter : public QObject
{
    Q_OBJECT

public:
    explicit AppUsageLimiter(QObject *parent = nullptr);

    void setTrayIcon(
        QSystemTrayIcon *trayIcon);

    void checkLimits();

private:
    QStringList m_notifiedApps;

    QSystemTrayIcon *m_trayIcon = nullptr;
};

#endif // APPUSAGELIMITER_H
