#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowTitle("迷宫求解系统 - 课程设计");
    w.resize(800, 600); // 设置默认窗口大小
    w.show();
    return a.exec();
}
