#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QPainter>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
    initUI(); // 初始化UI
}

MainWindow::~MainWindow() {
    delete ui;
}

// 初始化UI
void MainWindow::initUI() {
    // 初始化定时器
    demoTimer.setInterval(demoSpeed);
    connect(&demoTimer, &QTimer::timeout, this, &MainWindow::updateDemoFrame);

    // 状态栏初始化
    showStatusMessage("就绪 - 请打开/生成迷宫");

    // 绑定速度滑块
    ui->speedSlider->setRange(50, 1000);
    ui->speedSlider->setValue(demoSpeed);

    // 默认隐藏路径标记
    showShortest = false;
    showAll = false;
}

// 状态栏提示
void MainWindow::showStatusMessage(const QString& msg) {
    ui->statusbar->showMessage(msg);
}

// 重写绘图事件
void MainWindow::paintEvent(QPaintEvent *event) {
    QMainWindow::paintEvent(event);
    MazeData& mazeData = MazeData::getInstance();
    if (mazeData.getRows() == 0 || mazeData.getCols() == 0) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 计算单元格大小（自适应）
    int w = ui->mazeWidget->width();
    int h = ui->mazeWidget->height();
    int cellW = w / mazeData.getCols();
    int cellH = h / mazeData.getRows();
    int cellSize = qMin(cellW, cellH);

    painter.translate(ui->mazeWidget->mapTo(this, QPoint(0, 0)));
    painter.translate((w - cellSize * mazeData.getCols()) / 2, (h - cellSize * mazeData.getRows()) / 2);
    // 绘制迷宫网格
    for (int i = 0; i < mazeData.getRows(); i++) {
        for (int j = 0; j < mazeData.getCols(); j++) {
            QRect rect(j*cellSize, i*cellSize, cellSize, cellSize);
            if (mazeData.getCell(i, j) == '|') {
                painter.setBrush(Qt::black); // 墙壁
            } else {
                painter.setBrush(Qt::white); // 通路
            }
            painter.setPen(Qt::gray);
            painter.drawRect(rect);
        }
    }

    // 绘制起点终点
    QPoint start = mazeData.getStart();
    QPoint end = mazeData.getEnd();
    QRect startRect(start.y()*cellSize, start.x()*cellSize, cellSize, cellSize);
    QRect endRect(end.y()*cellSize, end.x()*cellSize, cellSize, cellSize);
    painter.setBrush(Qt::green); painter.drawRect(startRect); // 起点绿
    painter.setBrush(Qt::red); painter.drawRect(endRect);     // 终点红

    // 绘制探索过程（动态演示）
    QList<PathNode> exploreLog = mazeData.getExploreLog();
    for (int k = 0; k <= demoCurrentStep && k < exploreLog.size(); k++) {
        PathNode node = exploreLog[k];
        QPoint p = node.coord;
        QRect rect(p.y()*cellSize, p.x()*cellSize, cellSize, cellSize);
        if (node.isWrong) {
            painter.setBrush(QColor(255,160,122)); // 错误尝试：浅橙
        } else if (node.isSuccess) {
            painter.setBrush(QColor(144,238,144)); // 有效路径：浅绿
        } else {
            painter.setBrush(QColor(173,216,230)); // 探索中：浅蓝
        }
        painter.setPen(Qt::transparent);
        painter.drawRect(rect);
    }

    // 绘制最短路径
    if (showShortest && mazeData.hasPath()) {
        QList<PathNode> shortest = mazeData.getShortestPath();
        painter.setPen(QPen(Qt::red, 3));
        painter.setBrush(Qt::transparent);
        for (int k = 1; k < shortest.size(); k++) {
            QPoint p1 = shortest[k-1].coord;
            QPoint p2 = shortest[k].coord;
            int x1 = p1.y()*cellSize + cellSize/2;
            int y1 = p1.x()*cellSize + cellSize/2;
            int x2 = p2.y()*cellSize + cellSize/2;
            int y2 = p2.x()*cellSize + cellSize/2;
            painter.drawLine(x1, y1, x2, y2);
        }
    }

    // 绘制所有路径
    if (showAll && mazeData.hasPath()) {
        QList<QList<PathNode>> allPaths = mazeData.getAllPaths();
        painter.setPen(QPen(Qt::blue, 1));
        painter.setBrush(Qt::transparent);
        for (auto& path : allPaths) {
            for (int k = 1; k < path.size(); k++) {
                QPoint p1 = path[k-1].coord;
                QPoint p2 = path[k].coord;
                int x1 = p1.y()*cellSize + cellSize/2;
                int y1 = p1.x()*cellSize + cellSize/2;
                int x2 = p2.y()*cellSize + cellSize/2;
                int y2 = p2.x()*cellSize + cellSize/2;
                painter.drawLine(x1, y1, x2, y2);
            }
        }
    }
}

// ==================== 菜单槽函数 ====================
// 打开迷宫文件
void MainWindow::on_actionOpen_Maze_triggered() {
    QString filePath = QFileDialog::getOpenFileName(this, "选择迷宫文件", "", "文本文件 (*.txt)");
    if (!filePath.isEmpty()) {
        MazeData::getInstance().readFromFile(filePath);
        update(); // 刷新界面
    }
}

// 生成迷宫
void MainWindow::on_actionGenerate_Maze_triggered() {
    bool ok;
    int rows = QInputDialog::getInt(this, "生成迷宫", "行数（≥3）：", 15, 3, 50, 1, &ok);
    if (!ok) return;
    int cols = QInputDialog::getInt(this, "生成迷宫", "列数（≥3）：", 15, 3, 50, 1, &ok);
    if (!ok) return;
    int layers = QInputDialog::getInt(this, "生成迷宫", "墙壁层数：", 2, 1, 5, 1, &ok);
    if (!ok) return;

    mazeGenerator.generate(rows, cols, layers);
    update();
}

// 退出
void MainWindow::on_actionExit_triggered() {
    close();
}

// DFS求解
void MainWindow::on_actionDFS_Solve_triggered() {
    algorithmCore.solveMaze(AlgorithmCore::DFS);
    demoCurrentStep = 0; // 重置演示步骤
    update();
}

// BFS求解
void MainWindow::on_actionBFS_Solve_triggered() {
    algorithmCore.solveMaze(AlgorithmCore::BFS);
    demoCurrentStep = 0;
    update();
}

// A*求解
void MainWindow::on_actionAStar_Solve_triggered() {
    algorithmCore.solveMaze(AlgorithmCore::A_STAR);
    demoCurrentStep = 0;
    update();
}

// 显示最短路径
void MainWindow::on_actionShow_Shortest_Path_triggered() {
    showShortest = !showShortest;
    ui->actionShow_Shortest_Path->setChecked(showShortest);
    update();
}

// 显示所有路径
void MainWindow::on_actionShow_All_Paths_triggered() {
    showAll = !showAll;
    ui->actionShow_All_Paths->setChecked(showAll);
    update();
}

// 清空
void MainWindow::on_actionClear_triggered() {
    MazeData::getInstance().resetMaze(); // 重置迷宫基础数据
    MazeData::getInstance().clearPaths(); // 清空路径数据
    demoCurrentStep = 0;
    isDemoPaused = false;
    showShortest = false;
    showAll = false;
    ui->actionShow_Shortest_Path->setChecked(false);
    ui->actionShow_All_Paths->setChecked(false);
    demoTimer.stop(); // 停止定时器
    ui->startDemoBtn->setText("开始"); // 重置按钮文本
    update(); // 刷新界面
}

// ==================== 控制按钮槽函数 ====================
// 开始演示
void MainWindow::on_startDemoBtn_clicked() {
    MazeData& mazeData = MazeData::getInstance();
    if (mazeData.getExploreLog().isEmpty()) {
        QMessageBox::warning(this, "警告", "请先执行求解算法！");
        return;
    }

    if (isDemoPaused) {
        demoTimer.start();
        isDemoPaused = false;
        ui->startDemoBtn->setText("暂停");
    } else {
        if (demoCurrentStep >= mazeData.getExploreLog().size()-1) {
            demoCurrentStep = 0;
        }
        demoTimer.start();
        ui->startDemoBtn->setText("暂停");
    }
}

// 暂停演示
void MainWindow::on_pauseDemoBtn_clicked() {
    demoTimer.stop();
    isDemoPaused = true;
    ui->startDemoBtn->setText("继续");
}

// 停止演示
void MainWindow::on_stopDemoBtn_clicked() {
    demoTimer.stop();
    isDemoPaused = false;
    demoCurrentStep = 0;
    ui->startDemoBtn->setText("开始");
    update();
}

// 调整演示速度
void MainWindow::on_speedSlider_valueChanged(int value) {
    demoSpeed = value;
    demoTimer.setInterval(demoSpeed);
    showStatusMessage(QString("演示速度：%1 ms/帧").arg(demoSpeed));
}

// 更新演示帧
void MainWindow::updateDemoFrame() {
    MazeData& mazeData = MazeData::getInstance();
    if (demoCurrentStep < mazeData.getExploreLog().size()-1) {
        demoCurrentStep++;
        update();
    } else {
        demoTimer.stop();
        ui->startDemoBtn->setText("重新开始");
        showStatusMessage("演示完成！");
    }
}
