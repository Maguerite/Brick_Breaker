#pragma once
#include <raylib.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define BALL_SPEED_X 200
#define BALL_SPEED_Y -200
#define BALL_RADIUS 8
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 15
#define PADDLE_SPEED 450
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 60
#define BRICK_HEIGHT 20
#define BRICK_OFFSET_LEFT 35
#define BRICK_OFFSET_TOP 40
#define BRICK_PADDING 5

struct Brick {
    Rectangle rect;
    bool active;
    Color color;
};

class Ball {
public:
    Vector2 position;
    Vector2 velocity;
    float radius;

    Ball(float x, float y);
    void Update();
    void Draw();
    void Reset();
};

class Paddle {
public:
    Vector2 position;
    float width, height;
    float speed;

    Paddle();
    void Update();
    void Draw();
    void Reset();
    Rectangle GetRect();
};