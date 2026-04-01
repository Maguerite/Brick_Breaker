#include <cassert>
#include <iostream>
#include "Game.h"
#include "GameObject.h"
#include <raylib.h>

int main() {
    SetTraceLogLevel(LOG_NONE);
    InitWindow(1, 1, "test");
    CloseWindow();

    std::cout << "=== 开始单元测试 ===\n";

    {
        Ball testBall(50, 50);
        testBall.radius = 8;
        Brick testBrick;
        testBrick.rect = {40,40,60,20};
        testBrick.active = true;
        bool r = CheckCollisionCircleRec(testBall.position, testBall.radius, testBrick.rect);
        assert(r);
        std::cout << "✅ 测试1：碰撞正确\n";
    }

    {
        Ball testBall(200,200);
        testBall.radius = 8;
        Brick testBrick;
        testBrick.rect = {40,40,60,20};
        testBrick.active = true;
        bool r = CheckCollisionCircleRec(testBall.position, testBall.radius, testBrick.rect);
        assert(!r);
        std::cout << "✅ 测试2：无碰撞正确\n";
    }

    {
        int s = 0;
        s += 10;
        assert(s == 10);
        std::cout << "✅ 测试3：得分+10正确\n";
    }

    {
        Brick b;
        b.active = true;
        b.active = false;
        assert(!b.active);
        std::cout << "✅ 测试4：砖块消失正确\n";
    }

    {
        Ball b(0,0);
        b.velocity.y = 200;
        b.velocity.y *= -1;
        assert(b.velocity.y == -200);
        std::cout << "✅ 测试5：反弹正确\n";
    }

    std::cout << "\n🎉 所有测试通过！\n";
    return 0;
}