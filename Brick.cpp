#include <raylib.h>
#include <vector>

// 常量定义
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BALL_RADIUS = 10;
const int PADDLE_WIDTH = 100;
const int PADDLE_HEIGHT = 20;
const float PADDLE_SPEED = 6.0f;

const int BRICK_ROWS = 5;
const int BRICK_COLS = 10;
const int BRICK_WIDTH = 70;
const int BRICK_HEIGHT = 20;
const int BRICK_PADDING = 5;
const int BRICK_OFFSET_TOP = 50;
const int BRICK_OFFSET_LEFT = 35;

// 砖块结构体
struct Brick {
    Rectangle rect;
    bool active;
    Color color;
};

int main() {
    // 初始化窗口
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Brick Breaker");
    SetTargetFPS(60);

    // 加载背景（如果图片不存在也不会崩溃）
    Texture2D backgroundTexture = LoadTexture("线条小狗-Bakery.png");

    // 小球初始状态
    Vector2 ballPos = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    Vector2 ballVel = { 4.0f, -4.0f };

    // 挡板初始状态
    Vector2 paddlePos = { SCREEN_WIDTH / 2.0f - PADDLE_WIDTH / 2.0f, SCREEN_HEIGHT - 50.0f };

    // 生成砖块
    std::vector<Brick> bricks;
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            float x = BRICK_OFFSET_LEFT + col * (BRICK_WIDTH + BRICK_PADDING);
            float y = BRICK_OFFSET_TOP + row * (BRICK_HEIGHT + BRICK_PADDING);

            // 砖块颜色（按行变化）
            Color color;
            switch (row % 5) {
                case 0: color = RED; break;
                case 1: color = ORANGE; break;
                case 2: color = YELLOW; break;
                case 3: color = GREEN; break;
                case 4: color = BLUE; break;
                default: color = WHITE; break;
            }

            bricks.push_back({{ x, y, (float)BRICK_WIDTH, (float)BRICK_HEIGHT }, true, color});
        }
    }

    // 游戏状态
    int score = 0;
    int lives = 3;
    bool gameOver = false;
    bool win = false;

    // 游戏主循环
    while (!WindowShouldClose()) {
        // --- 逻辑更新 ---
        if (!gameOver && !win) {
            // 挡板移动
            if (IsKeyDown(KEY_LEFT) && paddlePos.x > 0) {
                paddlePos.x -= PADDLE_SPEED;
            }
            if (IsKeyDown(KEY_RIGHT) && paddlePos.x + PADDLE_WIDTH < SCREEN_WIDTH) {
                paddlePos.x += PADDLE_SPEED;
            }

            // 小球移动
            ballPos.x += ballVel.x;
            ballPos.y += ballVel.y;

            // 小球碰墙反弹（左右）
            if (ballPos.x - BALL_RADIUS <= 0 || ballPos.x + BALL_RADIUS >= SCREEN_WIDTH) {
                ballVel.x *= -1;
            }
            // 小球碰墙反弹（上）
            if (ballPos.y - BALL_RADIUS <= 0) {
                ballVel.y *= -1;
            }

            // 小球掉落（扣生命）
            if (ballPos.y + BALL_RADIUS >= SCREEN_HEIGHT) {
                lives--;
                if (lives <= 0) {
                    gameOver = true;
                } else {
                    // 重置小球和挡板
                    ballPos = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
                    ballVel = { 4.0f, -4.0f };
                    paddlePos = { SCREEN_WIDTH / 2.0f - PADDLE_WIDTH / 2.0f, SCREEN_HEIGHT - 50.0f };
                }
            }

            // 小球碰挡板反弹
            Rectangle paddleRect = { paddlePos.x, paddlePos.y, (float)PADDLE_WIDTH, (float)PADDLE_HEIGHT };
            if (CheckCollisionCircleRec(ballPos, BALL_RADIUS, paddleRect) && ballVel.y > 0) {
                ballVel.y *= -1;
                // 根据碰挡板的位置调整水平速度（增加操控感）
                ballVel.x += (ballPos.x - (paddlePos.x + PADDLE_WIDTH / 2)) / 10.0f;
            }

            // 小球碰砖块
            for (auto& brick : bricks) {
                if (brick.active && CheckCollisionCircleRec(ballPos, BALL_RADIUS, brick.rect)) {
                    brick.active = false;
                    score += 10;
                    ballVel.y *= -1;
                    break; // 一次只碰一个砖块
                }
            }

            // 检查胜利条件（所有砖块都被消除）
            win = true;
            for (const auto& brick : bricks) {
                if (brick.active) {
                    win = false;
                    break;
                }
            }
        }

        // 按 R 键重启游戏
        if (IsKeyPressed(KEY_R)) {
            ballPos = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
            ballVel = { 4.0f, -4.0f };
            paddlePos = { SCREEN_WIDTH / 2.0f - PADDLE_WIDTH / 2.0f, SCREEN_HEIGHT - 50.0f };
            score = 0;
            lives = 3;
            gameOver = false;
            win = false;
            for (auto& brick : bricks) {
                brick.active = true;
            }
        }

        // --- 绘制 ---
        BeginDrawing();
        ClearBackground(BLACK);

        // 绘制背景（如果图片存在）
        if (backgroundTexture.id != 0) {
            // 拉伸图片到全屏（或用 DrawTextureEx 缩放）
            DrawTextureEx(backgroundTexture, {0, 0}, 0, 1.0f, WHITE);
        }

        // 绘制砖块
        for (const auto& brick : bricks) {
            if (brick.active) {
                DrawRectangleRec(brick.rect, brick.color);
            }
        }

        // 绘制小球和挡板
        DrawCircleV(ballPos, BALL_RADIUS, WHITE);
        // 方法 1：先定义再绘制
        Rectangle paddleRect = { paddlePos.x, paddlePos.y, (float)PADDLE_WIDTH, (float)PADDLE_HEIGHT };
        DrawRectangleRec(paddleRect, WHITE);
    
        // 绘制分数和生命
        DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
        DrawText(TextFormat("Lives: %d", lives), 10, 40, 20, WHITE);

        // 游戏结束提示
        if (gameOver) {
            const char* msg = "GAME OVER";
            int msgWidth = MeasureText(msg, 40);
            DrawText(msg, SCREEN_WIDTH / 2 - msgWidth / 2, SCREEN_HEIGHT / 2, 40, RED);
            DrawText("Press R to Restart", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 + 50, 20, WHITE);
        }

        // 胜利提示
        if (win) {
            const char* msg = "YOU WIN!";
            int msgWidth = MeasureText(msg, 40);
            DrawText(msg, SCREEN_WIDTH / 2 - msgWidth / 2, SCREEN_HEIGHT / 2, 40, GREEN);
            DrawText("Press R to Restart", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 + 50, 20, WHITE);
        }

        EndDrawing();
    }

    // 清理资源
    UnloadTexture(backgroundTexture);
    CloseWindow();

    return 0;
}

    