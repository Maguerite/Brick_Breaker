#include "Game.h"
#include "GameObject.h" // 全局常量
#include <fstream>
#include <string>

Game::Game() 
    : ball(nullptr), paddle(nullptr), score(0), lives(3), gameTime(0), currentState(PLAYING) {}

Game::~Game() {
    Shutdown();
}

void Game::Init() {
    // 读取 config.json
    std::ifstream file("config.json"); 
    std::string content;

    if (file.is_open()) {
        content = std::string(std::istreambuf_iterator<char>(file),
                              std::istreambuf_iterator<char>());
        }
    // 初始化小球
    ball = new Ball(SCREEN_WIDTH/2.0f, SCREEN_HEIGHT/2.0f);
    // 初始化挡板
    paddle = new Paddle();
    // 初始化砖块
    bricks.clear();
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            float x = BRICK_OFFSET_LEFT + col * (BRICK_WIDTH + BRICK_PADDING);
            float y = BRICK_OFFSET_TOP + row * (BRICK_HEIGHT + BRICK_PADDING);
            Color color;
            switch (row % 5) {
                case 0: color = RED; break;
                case 1: color = ORANGE; break;
                case 2: color = YELLOW; break;
                case 3: color = GREEN; break;
                case 4: color = BLUE; break;
                default: color = WHITE; break;
            }
            bricks.push_back({{x, y, (float)BRICK_WIDTH, (float)BRICK_HEIGHT}, true, color});
        }
    }
    // 加载背景
    background = LoadTexture("Bakery.png");
    SetTargetFPS(60);
}

void Game::Update() {
    switch (currentState) {

        // ==========================================
        // 状态 1：正在玩
        // ==========================================
        case PLAYING:{
            gameTime += GetFrameTime();
            paddle->Update();
            ball->Update();

            // 左右墙反弹
            if (ball->position.x - ball->radius <= 0 || ball->position.x + ball->radius >= SCREEN_WIDTH)
                ball->velocity.x *= -1;

            // 天花板反弹
            if (ball->position.y - ball->radius <= 0)
                ball->velocity.y *= -1;

            // 小球掉下去 → 减命
            if (ball->position.y + ball->radius >= SCREEN_HEIGHT) {
                lives--;
                if (lives <= 0) {
                    currentState = GAME_OVER;  // 切换到失败状态
                } else {
                    ball->Reset();
                    paddle->Reset();
                }
            }

            // 挡板碰撞
            Rectangle paddleRect = paddle->GetRect();
            if (CheckCollisionCircleRec(ball->position, ball->radius, paddleRect) && ball->velocity.y > 0) {
                ball->velocity.y *= -1;
                ball->velocity.x += (ball->position.x - (paddle->position.x + paddle->width/2)) / 10.0f;
            }

            // 砖块碰撞
            for (auto& brick : bricks) {
                if (brick.active && CheckCollisionCircleRec(ball->position, ball->radius, brick.rect)) {
                    brick.active = false;
                    score += 10;
                    ball->velocity.y *= -1;
                    break;
                }
            }

            // 判断是否赢了
            bool allBrickGone = true;
            for (auto& brick : bricks) {
                if (brick.active) {
                    allBrickGone = false;
                    break;
                }
            }
            if (allBrickGone) {
                currentState = WIN;  // 切换到胜利状态
            }
            break;
        }

        // ==========================================
        // 状态 2：游戏结束 / 赢了 → 只监听 R 重启
        // ==========================================
        case GAME_OVER:
        case WIN:
            if (IsKeyPressed(KEY_R)) {
                Shutdown();
                Init();
                currentState = PLAYING;  // 回到游戏状态
            }
            break;
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(BLACK);

    if (background.id != 0)
        DrawTextureEx(background, {0,0}, 0, 1.0f, WHITE);

    for (const auto& brick : bricks)
        if (brick.active)
            DrawRectangleRec(brick.rect, brick.color);

    ball->Draw();
    paddle->Draw();

    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
    DrawText(TextFormat("Lives: %d", lives), 10, 40, 20, WHITE);

    // ==========================================
    // 根据不同状态画不同文字
    // ==========================================
    switch (currentState) {
        case GAME_OVER:
            DrawText("GAME OVER", SCREEN_WIDTH/2 - MeasureText("GAME OVER",40)/2, SCREEN_HEIGHT/2, 40, RED);
            DrawText("Press R to Restart", SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 + 50, 20, WHITE);
            break;

        case WIN:
            DrawText("YOU WIN!", SCREEN_WIDTH/2 - MeasureText("YOU WIN!",40)/2, SCREEN_HEIGHT/2, 40, GREEN);
            DrawText("Press R to Restart", SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 + 50, 20, WHITE);
            break;

        case PLAYING:
            break;
    }

    EndDrawing();
}

void Game::Shutdown() {
    delete ball;
    delete paddle;
    UnloadTexture(background);
    ball = nullptr;
    paddle = nullptr;
}