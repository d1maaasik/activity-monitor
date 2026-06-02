#include "mainwindow.h"

#include <QApplication>
#include <QSqlDatabase>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qDebug() << "Available SQL drivers:";
    qDebug() << QSqlDatabase::drivers();

    MainWindow w;
    w.show();

    return a.exec();
}
