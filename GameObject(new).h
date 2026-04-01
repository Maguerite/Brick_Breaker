#pragma once
#include <raylib.h>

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