#pragma once
#include <raylib.h>
#include <vector>

// 提前声明依赖类（或直接包含对应头文件）
class Ball;
class Paddle;
struct Brick;

// 1. 先定义游戏有哪几种状态
enum GameState {
    PLAYING,    // 正在玩
    GAME_OVER,  // 输了
    WIN         // 赢了
};

class Game {
private:
    // 私有成员：核心数据
    Ball* ball;
    Paddle* paddle;
    std::vector<Brick> bricks;
    int score;
    int lives;
    float gameTime;
    Texture2D background;
    GameState currentState;

public:
    Game();
    ~Game();

    // 核心生命周期方法
    void Init();    // 初始化资源、对象
    void Update();  // 更新游戏逻辑
    void Draw();    // 绘制所有元素
    void Shutdown();// 释放资源
};