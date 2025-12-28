// #include "mainwindow.h"

// #include <QApplication>

// int main(int argc, char *argv[])
// {
//     QApplication a(argc, argv);
//     MainWindow w;
//     w.show();
//     return a.exec();
// }
#include "mainwindow.h"
#include <QApplication>
#include "SqlManager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 初始化数据库
    SqlManager* dbManager = SqlManager::getInstance();
    if (dbManager->isConnected()) {
        qDebug() << "数据库连接成功！";
    } else {
        qDebug() << "数据库连接失败！";
        return -1;
    }

    MainWindow w;
    w.show();

    return a.exec();
}
