#ifndef MAZEDATA_H
#define MAZEDATA_H

#include <vector>
#include <QPoint>
#include <QList>
#include <QString>
#include <QMessageBox>

// 路径节点结构体
struct PathNode {
    QPoint coord;       // 坐标（x行y列）
    PathNode* prev;     // 前驱节点（回溯用）
    bool isWrong;       // 是否为错误尝试
    bool isSuccess;     // 是否为有效路径
    int cost;           // A*算法代价（g+h）
    int gCost;          // 起点到当前节点代价
    int hCost;          // 当前节点到终点预估代价

    PathNode(QPoint p, PathNode* pre = nullptr, bool wrong = false, bool success = false)
        : coord(p), prev(pre), isWrong(wrong), isSuccess(success), cost(0), gCost(0), hCost(0) {}

    // 显式拷贝构造函数（关键修复：拷贝时不复制prev指针，避免共享）
    PathNode(const PathNode& other) {
        this->coord = other.coord;
        this->prev = nullptr; // 拷贝对象的前驱节点置空，不与原对象共享
        this->isWrong = other.isWrong;
        this->isSuccess = other.isSuccess;
        this->cost = other.cost;
        this->gCost = other.gCost;
        this->hCost = other.hCost;
    }
};

// 迷宫数据管理类（单例模式）
class MazeData {
public:
    // 单例获取接口
    static MazeData& getInstance() {
        static MazeData instance;
        return instance;
    }

    // 迷宫数据操作
    bool readFromFile(const QString& filePath); // 从文件读取迷宫
    void generateMaze(int rows, int cols, int wallLayers = 2); // 生成随机迷宫
    void resetMaze(); // 重置迷宫

    // 路径数据操作
    void clearPaths(); // 清空所有路径数据
    void addExploreNode(const PathNode& node); // 添加探索节点
    void addPath(const QList<PathNode>& path); // 添加有效路径
    void setShortestPath(const QList<PathNode>& path); // 设置最短路径
    void setHasPath(bool flag) { hasPathFlag = flag; }

    // 新增：起止点设置接口（核心配套修复）
    void setStart(const QPoint& s) { start = s; }
    void setEnd(const QPoint& e) { end = e; }

    // 访问接口
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    QPoint getStart() const { return start; }
    QPoint getEnd() const { return end; }
    char getCell(int x, int y) const {
        if (x >= 0 && x < rows && y >= 0 && y < cols) return mazeGrid[x][y];
        return '|'; // 越界返回墙壁
    }
    bool hasPath() const { return hasPathFlag; }
    QList<PathNode> getExploreLog() const { return exploreLog; }
    QList<QList<PathNode>> getAllPaths() const { return allPaths; }
    QList<PathNode> getShortestPath() const { return shortestPath; }
    std::vector<std::vector<char>>& getMazeGrid() { return mazeGrid; }

private:
    // 单例：私有构造/析构
    MazeData() : rows(0), cols(0), hasPathFlag(false) {}
    ~MazeData() = default;
    MazeData(const MazeData&) = delete;
    MazeData& operator=(const MazeData&) = delete;

    // 成员变量
    int rows;                  // 迷宫行数
    int cols;                  // 迷宫列数
    QPoint start;              // 起点
    QPoint end;                // 终点
    std::vector<std::vector<char>> mazeGrid; // 迷宫网格
    QList<PathNode> exploreLog;              // 探索日志
    QList<QList<PathNode>> allPaths;         // 所有有效路径
    QList<PathNode> shortestPath;            // 最短路径
    bool hasPathFlag;                        // 是否有通路
};

#endif // MAZEDATA_H
