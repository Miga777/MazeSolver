#ifndef ALGORITHMCORE_H
#define ALGORITHMCORE_H

#include "MazeData.h"
#include <queue>
#include <stack>
#include <set>
#include <climits>
#include <functional>

class AlgorithmCore {
public:
    enum AlgorithmType {
        DFS,    // 深度优先
        BFS,    // 广度优先
        A_STAR  // A*算法
    };

    // 求解迷宫（统一接口）
    void solveMaze(AlgorithmType type);

private:
    MazeData& mazeData = MazeData::getInstance();

    // 核心算法
    void dfsSearch();          // DFS
    void bfsSearch();          // BFS
    void aStarSearch();        // A*

    // 辅助函数
    bool isVaildCell(int x, int y, const std::vector<std::vector<bool>>& visited);
    int calculateHCost(const QPoint& curr, const QPoint& end); // 曼哈顿距离
    QList<PathNode> backtrackPath(PathNode* node); // 回溯路径
    void collectAllPaths(int x, int y, std::vector<std::vector<bool>> visited, QList<PathNode> currentPath);
};

#endif // ALGORITHMCORE_H
