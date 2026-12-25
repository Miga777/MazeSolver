#ifndef MAZEGENERATOR_H
#define MAZEGENERATOR_H

#include "MazeData.h"
#include <random>
#include <vector>
#include <stack>

class MazeGenerator {
public:
    // 构造函数：初始化随机数生成器
    MazeGenerator() : rng(rd()) {}
    // 对外暴露的迷宫生成接口（美观+必可解）
    void generate(int rows, int cols, int wallLayers = 1);

private:
    // 迷宫数据单例引用
    MazeData& mazeData = MazeData::getInstance();
    // 随机数生成器
    std::random_device rd;
    std::mt19937 rng;

    // 私有辅助函数
    void initRegularGrid(int rows, int cols);                          // 初始化规整网格（单元格+墙壁）
    void dfsRecursiveBacktrack(int rows, int cols);                    // DFS递归回溯生成核心迷宫（美观核心）
    void optimizeWallDisplay(int rows, int cols);                      // 优化墙壁显示，去除零散方块
    void addModerateWalls(int rows, int cols, int wallLayers);         // 适度添加墙壁（不破坏美观与可解性）
    bool isMazeConnected();                                             // 连通性校验（保底）
};

#endif // MAZEGENERATOR_H
