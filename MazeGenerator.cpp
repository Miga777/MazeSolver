#include "MazeGenerator.h"
#include <queue>
#include <algorithm>
#include <stack>

// 迷宫生成主函数
void MazeGenerator::generate(int rows, int cols, int wallLayers) {
    // 1. 强制修正为「偶数+最小尺寸」（适配规整网格）
    if (rows % 2 == 1) rows++;
    if (cols % 2 == 1) cols++;
    if (rows < 6) rows = 6;
    if (cols < 6) cols = 6;
    wallLayers = wallLayers > 2 ? 2 : wallLayers;

    // 2. 计算规整迷宫网格尺寸（单元格数→网格数：rows*2+1, cols*2+1）
    int gridRows = rows * 2 + 1;
    int gridCols = cols * 2 + 1;

    // 3. 初始化迷宫基础数据（先设置网格尺寸，再初始化）
    mazeData.generateMaze(gridRows, gridCols, wallLayers);
    auto& grid = mazeData.getMazeGrid();
    initRegularGrid(gridRows, gridCols); // 初始化规整全墙壁网格

    // 4. DFS递归回溯生成核心美观迷宫
    dfsRecursiveBacktrack(rows, cols);

    // 5. 优化墙壁显示，去除零散方块
    optimizeWallDisplay(gridRows, gridCols);

    // 6. 适度添加墙壁（增加复杂度，不破坏美观）
    addModerateWalls(gridRows, gridCols, wallLayers);

    // 7. 关键修复：明确有效起止点，并同步更新到MazeData（算法求解的核心前提）
    QPoint validStart(1, 1); // 迷宫实际有效起点（网格坐标，确保是通路）
    QPoint validEnd(gridRows - 2, gridCols - 2); // 迷宫实际有效终点（网格坐标）
    // 强制设置起止点为通路（双重保障）
    grid[validStart.x()][validStart.y()] = '.';
    grid[validEnd.x()][validEnd.y()] = '.';
    // 手动更新MazeData的start和end（核心修复：让算法获取正确的起止点）
    // 注意：由于MazeData的start/end是私有成员，需通过修改MazeData添加设置接口，或直接在MazeData中开放赋值
    mazeData.setStart(validStart);
    mazeData.setEnd(validEnd);
}

// 初始化规整全墙壁网格
void MazeGenerator::initRegularGrid(int rows, int cols) {
    auto& grid = mazeData.getMazeGrid();
    grid.clear();
    grid.resize(rows, std::vector<char>(cols, '|')); // 全墙壁初始化
}

// DFS递归回溯法
void MazeGenerator::dfsRecursiveBacktrack(int cellRows, int cellCols) {
    auto& grid = mazeData.getMazeGrid();
    std::vector<std::vector<bool>> visited(cellRows, std::vector<bool>(cellCols, false));
    std::stack<std::pair<int, int>> dfsStack;

    // 随机选择起始单元格（单元格坐标）
    int startCellX = rng() % cellRows;
    int startCellY = rng() % cellCols;
    dfsStack.push({startCellX, startCellY});
    visited[startCellX][startCellY] = true;

    // 四个移动方向：上、右、下、左
    int dirs[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    while (!dfsStack.empty()) {
        auto [currX, currY] = dfsStack.top();
        // 单元格坐标→网格坐标：x*2+1, y*2+1
        int gridX = currX * 2 + 1;
        int gridY = currY * 2 + 1;
        grid[gridX][gridY] = '.'; // 标记当前单元格为通路

        // 收集未访问的相邻单元格
        std::vector<std::pair<int, int>> unvisitedNeighbors;
        for (auto& dir : dirs) {
            int nx = currX + dir[0];
            int ny = currY + dir[1];
            if (nx >= 0 && nx < cellRows && ny >= 0 && ny < cellCols && !visited[nx][ny]) {
                unvisitedNeighbors.push_back({nx, ny});
            }
        }

        if (!unvisitedNeighbors.empty()) {
            // 随机选择一个未访问邻居
            int randIdx = rng() % unvisitedNeighbors.size();
            auto [nextX, nextY] = unvisitedNeighbors[randIdx];

            visited[nextX][nextY] = true;
            dfsStack.push({nextX, nextY});

            // 打通当前单元格与邻居之间的墙壁（视觉连贯关键）
            int wallX = (gridX + (nextX * 2 + 1)) / 2;
            int wallY = (gridY + (nextY * 2 + 1)) / 2;
            grid[wallX][wallY] = '.';
        } else {
            // 无未访问邻居，回溯
            dfsStack.pop();
        }
    }
}

// 优化墙壁显示（去除零散白色方块）
void MazeGenerator::optimizeWallDisplay(int rows, int cols) {
    auto& grid = mazeData.getMazeGrid();
    // 遍历网格（跳过边界，避免破坏整体结构）
    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            // 判定零散通路方块：上下左右均为墙壁，当前为通路
            int wallCount = 0;
            if (grid[i-1][j] == '|') wallCount++;
            if (grid[i+1][j] == '|') wallCount++;
            if (grid[i][j-1] == '|') wallCount++;
            if (grid[i][j+1] == '|') wallCount++;

            // 清理零散方块
            if (wallCount == 4 && grid[i][j] == '.') {
                grid[i][j] = '|';
            }
        }
    }
}

// 适度添加墙壁（增加复杂度，不破坏美观与可解性）
void MazeGenerator::addModerateWalls(int rows, int cols, int wallLayers) {
    auto& grid = mazeData.getMazeGrid();
    QPoint start(1, 1);
    QPoint end(rows - 2, cols - 2);

    // 每层墙壁添加概率（低概率，避免破坏美观）
    float layerProb[] = {0.08f, 0.05f};

    for (int layer = 0; layer < wallLayers; layer++) {
        float currProb = layer < 2 ? layerProb[layer] : 0.05f;
        QList<QPoint> candidateWalls;

        // 仅收集「非关键通路」的候选
        for (int i = 2; i < rows - 2; i += 2) {
            for (int j = 2; j < cols - 2; j += 2) {
                if (grid[i][j] == '.'
                    && (i != start.x() || j != start.y())
                    && (i != end.x() || j != end.y())
                    && (grid[i-1][j] == '.' || grid[i+1][j] == '.' || grid[i][j-1] == '.' || grid[i][j+1] == '.')) {
                    candidateWalls.append(QPoint(i, j));
                }
            }
        }

        // 随机打乱
        std::shuffle(candidateWalls.begin(), candidateWalls.end(), rng);

        // 按比例添加
        int maxAdd = (int)(candidateWalls.size() * currProb);
        int added = 0;

        for (auto& wall : candidateWalls) {
            if (added >= maxAdd) break;
            int x = wall.x();
            int y = wall.y();

            // 临时添加墙壁
            grid[x][y] = '|';
            // 校验连通性，破坏则回滚
            if (!isMazeConnected()) {
                grid[x][y] = '.';
            } else {
                added++;
            }
        }
    }
}

// 连通性校验（BFS，快速高效，保底可解性）
bool MazeGenerator::isMazeConnected() {
    auto& grid = mazeData.getMazeGrid();
    int rows = mazeData.getRows();
    int cols = mazeData.getCols();
    QPoint start = mazeData.getStart(); // 此时已同步为有效起点
    QPoint end = mazeData.getEnd();     // 此时已同步为有效终点

    // 前置校验：起止点为墙壁，直接返回不连通
    if (grid[start.x()][start.y()] != '.' || grid[end.x()][end.y()] != '.') {
        return false;
    }

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<QPoint> q;
    q.push(start);
    visited[start.x()][start.y()] = true;

    int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};

    while (!q.empty()) {
        QPoint curr = q.front();
        q.pop();

        // 到达终点，说明连通
        if (curr == end) {
            return true;
        }

        for (auto& dir : dirs) {
            int nx = curr.x() + dir[0];
            int ny = curr.y() + dir[1];
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols
                && !visited[nx][ny] && grid[nx][ny] == '.') {
                visited[nx][ny] = true;
                q.push(QPoint(nx, ny));
            }
        }
    }

    // 遍历完毕未找到终点，不连通
    return false;
}
