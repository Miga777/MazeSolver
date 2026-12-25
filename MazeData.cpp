#include "MazeData.h"
#include <QFile>
#include <QTextStream>

// 从文件读取迷宫
bool MazeData::readFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "错误", "无法打开文件：" + filePath);
        return false;
    }

    QTextStream in(&file);
    // 读取行列数并校验
    if (!(in >> rows >> cols) || rows < 3 || cols < 3) {
        QMessageBox::warning(nullptr, "错误", "迷宫行列数不合法（需≥3）：" + filePath);
        file.close();
        return false;
    }
    in.readLine(); // 跳过换行

    // 初始化网格
    mazeGrid.assign(rows, std::vector<char>(cols));
    bool startFound = false, endFound = false;

    for (int i = 0; i < rows; ++i) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() && i < rows - 1) {
            QMessageBox::warning(nullptr, "错误", "文件行数不足：" + filePath);
            file.close();
            return false;
        }

        for (int j = 0; j < cols; ++j) {
            // 填充网格
            if (j < line.length()) {
                mazeGrid[i][j] = line.at(j).toLatin1();
            } else {
                mazeGrid[i][j] = '|';
            }

            // 识别起点（第一行）
            if (i == 0 && mazeGrid[i][j] == '.') {
                if (j == 1) { // 优先j=1
                    start = QPoint(i, j);
                    startFound = true;
                } else if (!startFound) { // 否则选第一个
                    start = QPoint(i, j);
                    startFound = true;
                }
            }

            // 识别终点（最后一行）
            if (i == rows - 1 && mazeGrid[i][j] == '.') {
                if (j == cols - 2) { // 优先j=cols-2
                    end = QPoint(i, j);
                    endFound = true;
                } else if (!endFound) { // 否则选最后一个
                    end = QPoint(i, j);
                    endFound = true;
                }
            }
        }
    }

    file.close();

    // 校验起点终点
    if (!startFound || !endFound) {
        QMessageBox::warning(nullptr, "错误", startFound ? "终点未找到" : "起点未找到");
        return false;
    }

    clearPaths(); // 清空旧路径
    return true;
}

// 生成随机迷宫
void MazeData::generateMaze(int rows, int cols, int wallLayers) {
    // 保证行列数为奇数
    if (rows % 2 == 0) rows++;
    if (cols % 2 == 0) cols++;
    this->rows = rows;
    this->cols = cols;

    // 初始化全墙壁
    mazeGrid.assign(rows, std::vector<char>(cols, '|'));

    // 生成逻辑交给MazeGenerator（后续实现）
    clearPaths();
    start = QPoint(0, 1);
    end = QPoint(rows - 1, cols - 2);
}

// 重置迷宫
void MazeData::resetMaze() {
    rows = 0;
    cols = 0;
    mazeGrid.clear();
    clearPaths();
}

// 清空路径数据（核心：增强健壮性，确保彻底清空）
void MazeData::clearPaths() {
    // 强制清空，避免残留数据
    exploreLog.clear();
    allPaths.clear();
    shortestPath.clear();
    hasPathFlag = false;

    // 额外：释放可能的隐式内存（Qt容器clear()已做内存释放，此处增强容错）
    QList<PathNode>().swap(exploreLog);
    QList<QList<PathNode>>().swap(allPaths);
    QList<PathNode>().swap(shortestPath);
}

// 添加探索节点
void MazeData::addExploreNode(const PathNode& node) {
    exploreLog.append(node);
}

// 添加有效路径
void MazeData::addPath(const QList<PathNode>& path) {
    allPaths.append(path);
    // 更新最短路径
    if (shortestPath.isEmpty() || path.size() < shortestPath.size()) {
        shortestPath = path;
    }
}

// 设置最短路径
void MazeData::setShortestPath(const QList<PathNode>& path) {
    shortestPath = path;
}

// 状态栏提示（辅助函数）
void showStatusMessage(const QString& msg) {
    // 这里后续在MainWindow中实现，先占位
}
