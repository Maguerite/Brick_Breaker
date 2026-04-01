#include "GameObject.h"

Ball::Ball(float x, float y) {
    position.x = x;
    position.y = y;
    velocity.x = BALL_SPEED_X;
    velocity.y = BALL_SPEED_Y;
    radius = BALL_RADIUS;
}

void Ball::Update() {
    position.x += velocity.x * GetFrameTime();
    position.y += velocity.y * GetFrameTime();
}

void Ball::Draw() {
    DrawCircleV(position, radius, WHITE);
}

void Ball::Reset() {
    position.x = SCREEN_WIDTH / 2.0f;
    position.y = SCREEN_HEIGHT / 2.0f;
    velocity.x = BALL_SPEED_X;
    velocity.y = BALL_SPEED_Y;
}

Paddle::Paddle() {
    width = PADDLE_WIDTH;
    height = PADDLE_HEIGHT;
    speed = PADDLE_SPEED;
    Reset();
}

void Paddle::Update() {
    if (IsKeyDown(KEY_LEFT)) position.x -= speed * GetFrameTime();
    if (IsKeyDown(KEY_RIGHT)) position.x += speed * GetFrameTime();

    if (position.x < 0) position.x = 0;
    if (position.x + width > SCREEN_WIDTH) position.x = SCREEN_WIDTH - width;
}

void Paddle::Draw() {
    DrawRectangleRec(GetRect(), WHITE);
}

void Paddle::Reset() {
    position.x = (SCREEN_WIDTH - width) / 2.0f;
    position.y = SCREEN_HEIGHT - height - 10;
}

Rectangle Paddle::GetRect() {
    return { position.x, position.y, width, height };
}