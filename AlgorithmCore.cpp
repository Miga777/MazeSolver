#include "AlgorithmCore.h"
#include <QApplication>

// 统一求解接口
void AlgorithmCore::solveMaze(AlgorithmType type) {
    if (mazeData.getRows() < 3 || mazeData.getCols() < 3) {
        QMessageBox::warning(nullptr, "提示", "请先打开或生成迷宫");
        return;
    }
    mazeData.clearPaths(); // 先清空旧路径
    switch (type) {
    case DFS: dfsSearch(); break;
    case BFS: bfsSearch(); break;
    case A_STAR: aStarSearch(); break;
    }
    // 提示结果
    QString msg = mazeData.hasPath() ? "求解成功，找到通路！" : "求解失败，无有效通路！";
    QMessageBox::information(nullptr, "算法结果", msg);
}

// DFS深度优先搜索
void AlgorithmCore::dfsSearch() {
    int rows = mazeData.getRows();
    int cols = mazeData.getCols();
    QPoint start = mazeData.getStart();
    QPoint end = mazeData.getEnd();

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    QList<PathNode> currentPath;
    mazeData.setHasPath(false);

    // 递归DFS
    std::function<void(int, int)> dfs = [&](int x, int y) {
        // 终止条件：到达终点
        if (x == end.x() && y == end.y()) {
            PathNode node(QPoint(x, y), currentPath.isEmpty() ? nullptr : &currentPath.last(), false, true);
            currentPath.append(node);
            mazeData.addExploreNode(node);
            mazeData.addPath(currentPath);
            mazeData.setHasPath(true);
            currentPath.removeLast();
            return;
        }

        // 标记访问
        visited[x][y] = true;
        PathNode node(QPoint(x, y), currentPath.isEmpty() ? nullptr : &currentPath.last(), false, false);
        currentPath.append(node);
        mazeData.addExploreNode(node);

        // 四个方向：上下左右
        int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        for (auto& dir : dirs) {
            int nx = x + dir[0];
            int ny = y + dir[1];
            if (isVaildCell(nx, ny, visited)) {
                dfs(nx, ny);
            }
        }

        // 回溯：标记错误尝试
        if (!currentPath.isEmpty() && !currentPath.last().isSuccess) {
            PathNode wrongNode = currentPath.last();
            wrongNode.isWrong = true;
            mazeData.addExploreNode(wrongNode);
        }
        currentPath.removeLast();
        visited[x][y] = false;
    };

    dfs(start.x(), start.y());
}

// BFS广度优先搜
void AlgorithmCore::bfsSearch() {
    // 第一步：先彻底清空旧路径数据（跨算法调用关键）
    mazeData.clearPaths();
    int rows = mazeData.getRows();
    int cols = mazeData.getCols();
    QPoint start = mazeData.getStart();
    QPoint end = mazeData.getEnd();

    // 边界判断：无效迷宫直接返回，避免生成无效节点
    if (rows < 3 || cols < 3) {
        QMessageBox::warning(nullptr, "提示", "无效迷宫，无法执行BFS求解");
        return;
    }

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<PathNode*> q;
    mazeData.setHasPath(false);

    // 存储所有动态分配的节点，统一释放（核心优化：避免遗漏）
    std::vector<PathNode*> allAllocatedNodes;

    // 初始化起点
    PathNode* startNode = new PathNode(start);
    q.push(startNode);
    allAllocatedNodes.push_back(startNode); // 加入统一管理列表
    visited[start.x()][start.y()] = true;
    mazeData.addExploreNode(*startNode);

    int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    PathNode* targetNode = nullptr;

    while (!q.empty()) {
        PathNode* curr = q.front();
        q.pop();
        int x = curr->coord.x();
        int y = curr->coord.y();

        // 到达终点
        if (x == end.x() && y == end.y()) {
            curr->isSuccess = true;
            mazeData.addExploreNode(*curr);
            QList<PathNode> path = backtrackPath(curr);
            mazeData.addPath(path);
            mazeData.setHasPath(true);
            targetNode = curr;
            continue; //
        }

        // 探索四个方向
        for (auto& dir : dirs) {
            int nx = x + dir[0];
            int ny = y + dir[1];
            if (isVaildCell(nx, ny, visited)) {
                visited[nx][ny] = true;
                PathNode* nextNode = new PathNode(QPoint(nx, ny), curr);
                q.push(nextNode);
                allAllocatedNodes.push_back(nextNode); // 统一管理
                mazeData.addExploreNode(*nextNode);
            }
        }
    }

    // 核心：统一释放所有动态分配的节点（无遗漏）
    for (PathNode* node : allAllocatedNodes) {
        if (node != nullptr) {
            delete node;
            node = nullptr; // 避免野指针
        }
    }
    allAllocatedNodes.clear(); // 清空管理列表

    // 额外：释放队列中剩余节点（双重保障，避免遗漏）
    while (!q.empty()) {
        PathNode* node = q.front();
        q.pop();
        if (node != nullptr) {
            delete node;
        }
    }
}

// A* 算法
void AlgorithmCore::aStarSearch() {
    // 1. 清空旧数据（必做）
    mazeData.clearPaths();
    int rows = mazeData.getRows();
    int cols = mazeData.getCols();
    QPoint start = mazeData.getStart();
    QPoint end = mazeData.getEnd();

    // 2. 强化边界+有效性校验（拦截所有无效场景）
    if (rows < 3 || cols < 3 || start.x() < 0 || start.x() >= rows || start.y() < 0 || start.y() >= cols
        || end.x() < 0 || end.x() >= rows || end.y() < 0 || end.y() >= cols || start == end) {
        QMessageBox::warning(nullptr, "A*算法提示", "迷宫或起止点无效，无法求解！");
        return;
    }
    if (mazeData.getCell(start.x(), start.y()) != '.' || mazeData.getCell(end.x(), end.y()) != '.') {
        QMessageBox::warning(nullptr, "A*算法提示", "起止点为墙壁，无法求解！");
        return;
    }

    // 3. 初始化核心组件（简化内存管理）
    auto cmp = [](PathNode* a, PathNode* b) {
        return a->cost > b->cost;
    };
    std::priority_queue<PathNode*, std::vector<PathNode*>, decltype(cmp)> pq(cmp);

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::vector<std::vector<int>> gCost(rows, std::vector<int>(cols, INT_MAX));
    std::vector<PathNode*> allNodes; // 唯一节点管理列表，确保不重复释放
    mazeData.setHasPath(false);
    PathNode* targetNode = nullptr;

    // 4. 初始化起点（无隐患）
    PathNode* startNode = new PathNode(start);
    startNode->gCost = 0;
    startNode->hCost = calculateHCost(start, end);
    // 强化溢出防护：避免gCost+hCost溢出
    if (startNode->gCost > INT_MAX - startNode->hCost) {
        startNode->cost = INT_MAX;
    } else {
        startNode->cost = startNode->gCost + startNode->hCost;
    }
    gCost[start.x()][start.y()] = 0;
    pq.push(startNode);
    allNodes.push_back(startNode);
    mazeData.addExploreNode(*startNode); // 此时拷贝已无浅拷贝问题

    int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};

    // 5. 核心搜索逻辑
    while (!pq.empty()) {
        PathNode* curr = pq.top();
        pq.pop();
        int x = curr->coord.x();
        int y = curr->coord.y();

        // 跳过已访问节点
        if (visited[x][y]) {
            continue;
        }
        visited[x][y] = true;

        // 到达终点：立即终止
        if (x == end.x() && y == end.y()) {
            curr->isSuccess = true;
            mazeData.addExploreNode(*curr);
            QList<PathNode> path = backtrackPath(curr);
            if (!path.isEmpty()) {
                mazeData.addPath(path);
                mazeData.setShortestPath(path);
                mazeData.setHasPath(true);
            }
            targetNode = curr;
            break; // 找到最优路径，无需继续
        }

        // 探索四个方向
        for (int i = 0; i < 4; i++) {
            int nx = x + dirs[i][0];
            int ny = y + dirs[i][1];

            // 边界+墙壁校验
            if (nx < 0 || nx >= rows || ny < 0 || ny >= cols || mazeData.getCell(nx, ny) != '.') {
                continue;
            }

            // 强化溢出防护：避免gCost溢出
            if (curr->gCost == INT_MAX) {
                continue;
            }
            int newGCost = curr->gCost + 1;
            if (newGCost >= gCost[nx][ny] || newGCost < 0) { // newGCost<0说明溢出
                continue;
            }

            // 更新代价并创建新节点
            gCost[nx][ny] = newGCost;
            PathNode* nextNode = new PathNode(QPoint(nx, ny), curr);
            nextNode->gCost = newGCost;
            nextNode->hCost = calculateHCost(QPoint(nx, ny), end);
            // 再次防溢出
            if (nextNode->gCost > INT_MAX - nextNode->hCost) {
                nextNode->cost = INT_MAX;
            } else {
                nextNode->cost = nextNode->gCost + nextNode->hCost;
            }

            pq.push(nextNode);
            allNodes.push_back(nextNode);
            mazeData.addExploreNode(*nextNode);
        }
    }

    // 6. 唯一释放通道（无重复释放，无野指针）
    for (size_t i = 0; i < allNodes.size(); i++) {
        if (allNodes[i] != nullptr) {
            delete allNodes[i];
            allNodes[i] = nullptr;
        }
    }
    allNodes.clear();

    // 7. 结果提示
    QString msg = mazeData.hasPath() ? "A*算法求解成功，找到最优通路！" : "A*算法求解失败，无有效通路！";
    QMessageBox::information(nullptr, "A*算法结果", msg);
}

// 验证单元格是否有效
bool AlgorithmCore::isVaildCell(int x, int y, const std::vector<std::vector<bool>>& visited) {
    int rows = mazeData.getRows();
    int cols = mazeData.getCols();
    // 边界+未访问+是通路
    return x >= 0 && x < rows && y >= 0 && y < cols
           && !visited[x][y] && mazeData.getCell(x, y) == '.';
}

// 曼哈顿距离（启发函数）
int AlgorithmCore::calculateHCost(const QPoint& curr, const QPoint& end) {
    return abs(curr.x() - end.x()) + abs(curr.y() - end.y());
}

// 路径回溯
QList<PathNode> AlgorithmCore::backtrackPath(PathNode* node) {
    QList<PathNode> path;
    if (node == nullptr) {
        return path;
    }

    int maxStep = mazeData.getRows() * mazeData.getCols();
    int step = 0;
    PathNode* currNode = node;

    // 仅回溯原始节点链（拷贝对象的prev为nullptr，不会参与回溯）
    while (currNode != nullptr && step < maxStep) {
        path.prepend(*currNode);
        // 安全获取prev：仅追溯原始节点的前驱
        PathNode* prevNode = currNode->prev;
        if (prevNode != nullptr && (prevNode->coord.x() < 0 || prevNode->coord.x() >= mazeData.getRows()
                                    || prevNode->coord.y() < 0 || prevNode->coord.y() >= mazeData.getCols())) {
            break; // 前驱节点越界，终止回溯
        }
        currNode = prevNode;
        step++;
    }

    return path;
}
