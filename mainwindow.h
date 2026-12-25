#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "MazeData.h"
#include "AlgorithmCore.h"
#include "MazeGenerator.h"
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 菜单槽函数
    void on_actionOpen_Maze_triggered();
    void on_actionGenerate_Maze_triggered();
    void on_actionExit_triggered();
    void on_actionDFS_Solve_triggered();
    void on_actionBFS_Solve_triggered();
    void on_actionAStar_Solve_triggered();
    void on_actionShow_Shortest_Path_triggered();
    void on_actionShow_All_Paths_triggered();
    void on_actionClear_triggered();

    // 控制按钮槽函数
    void on_startDemoBtn_clicked();
    void on_pauseDemoBtn_clicked();
    void on_stopDemoBtn_clicked();
    void on_speedSlider_valueChanged(int value);

    // 演示定时器
    void updateDemoFrame();

protected:
    // 重写绘图事件
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::MainWindow *ui;
    AlgorithmCore algorithmCore;
    MazeGenerator mazeGenerator;
    QTimer demoTimer;          // 演示定时器
    int demoCurrentStep = 0;   // 当前演示步骤
    int demoSpeed = 300;       // 演示速度（ms/帧）
    bool isDemoPaused = false; // 暂停标记
    bool showShortest = false; // 显示最短路径标记
    bool showAll = false;      // 显示所有路径标记

    // 辅助函数
    void initUI(); // 初始化UI
    void showStatusMessage(const QString& msg); // 状态栏提示
};

#endif // MAINWINDOW_H
