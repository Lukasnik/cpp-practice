#include <iostream>
#include "raylib.h"

// S. Window
struct WindowInfo
{
    static constexpr const int width = 800;
    static constexpr const int height = 600;
    static constexpr const char *title = "Pong";
    static constexpr const int FPS = 60;
    static constexpr const Color backgroundColor = {32, 32, 32, 255};
};

// S. Bat
struct Bat
{
    int width;
    int height;
    int x;
    int y;
    Color color;
};

// S. BALL
struct Ball
{
    float speedX;
    float speedY;
    float centerX;
    float centerY;
    const int radius;
    Color color;
};

// S. Middle Line
struct MiddleLine
{
    static constexpr int startingX = WindowInfo::width / 2;
    static constexpr int startingY = 0;
    static constexpr int endingX = WindowInfo::width / 2;
    static constexpr int endingY = WindowInfo::height;
    static constexpr const Color color = {255, 255, 255, 255};
};

// F. DRAWS PLAYER'S BAT ON TO THE MAP
void DrawPlayerBat(Bat playerBat, Rectangle& playerBatRec)
{
    playerBatRec = {
        (float)playerBat.x,
        (float)playerBat.y,
        (float)playerBat.width,
        (float)playerBat.height
    };

    DrawRectangleRec(playerBatRec, playerBat.color);
}

// F. MOVE ENEMY BAT
void MoveEnemyBat(Bat& enemyBat, Ball ball)
{
    enemyBat.y = ball.centerY - (enemyBat.height / 2);
}

// F. DRAWS ENEMY'S BAT ON TO THE MAP
void DrawEnemyBat(Bat& enemyBat, Rectangle& enemyBatRec, Ball ball)
{
    MoveEnemyBat(enemyBat, ball);

    enemyBatRec = {
        (float)enemyBat.x - enemyBat.width,
        (float)enemyBat.y,
        (float)enemyBat.width,
        (float)enemyBat.height
    };

    DrawRectangleRec(enemyBatRec, enemyBat.color);
}

// F. DRAW MIDDLE LINE
void DrawMiddleLine()
{
    DrawLine(MiddleLine::startingX, MiddleLine::startingY, MiddleLine::endingX, MiddleLine::endingY, MiddleLine::color);
}

// F. MOVES BAT UP
void MoveBatUP(Bat &playerBat)
{
    if (playerBat.y > 0) {playerBat.y-=3;}
    //std::cout << playerBat.y << "\n";
}

// F. MOVES BAT DOWN
void MoveBatDOWN(Bat &playerBat)
{
    if (playerBat.y < (WindowInfo::height - playerBat.height)) {playerBat.y+=3;}
    //std::cout << playerBat.y << "\n";
}

// F. MOVE BALL
void MoveBall(Ball& ball)
{
    ball.centerX-=ball.speedX;
    ball.centerY-=ball.speedY;
}

// F. DRAW BALL
void DrawBall(Ball& ball, Vector2& ballCenter)
{
    MoveBall(ball);

    ballCenter = {(float)ball.centerX, (float)ball.centerY};
    DrawCircleV(ballCenter, (float)ball.radius, ball.color);
}

// F. CHECK COLLISION BETWEEN BATS AND BALL
void CheckCollisionBatBallBorders(Ball& ball, Rectangle playerBatRec, Rectangle enemyBatRec, Vector2& ballCenter)
{
    ballCenter = {(float)ball.centerX, (float)ball.centerY};
    float maxSpeedY = 6.0f;

    // Check collisions between player and ball
    if (CheckCollisionCircleRec(ballCenter, (float)ball.radius, playerBatRec))
    {
        float batMiddleY = playerBatRec.y + (playerBatRec.height / 2.0f);
        float normalizedHit = (ball.centerY - batMiddleY) / (playerBatRec.height / 2.0f);

        ball.speedX = ball.speedX * (-1); // Change ball direction
        ball.speedY = -(normalizedHit*maxSpeedY); // Change ball Y
    }

    // Check collisions between enemy and ball
    if (CheckCollisionCircleRec(ballCenter, (float)ball.radius, enemyBatRec))
    {
        float batMiddleY = enemyBatRec.y + (enemyBatRec.height / 2.0f);
        float normalizedHit = (ball.centerY - batMiddleY) / (enemyBatRec.height / 2.0f);

        ball.speedX = ball.speedX * (-1); // Change ball direction
        ball.speedY = -(normalizedHit*maxSpeedY); // Change ball Y
    }

    // Check collisions between ball and top and bottom walls
    if (ball.centerY < (0+ball.radius)) {ball.speedY*=(-1);}
    if (ball.centerY > WindowInfo::height - ball.radius) {ball.speedY*=(-1);}
}

// ----------------------- //

// MAIN
int main()
{
    // Player's bat
    Bat playerBat = {
        10,     // Width
        100,    // Height
        50,     // Starting X
        (WindowInfo::height - playerBat.height) / 2, // Starting Y
        {0, 255, 0, 255} // Color
    };

    // Enemy's bat
    Bat enemyBat = {
        10,
        100,
        750,
        (WindowInfo::height - playerBat.height) / 2, // Starting Y
        {0, 255, 0, 255} // Color
    };

    // Ball
    Ball ball = {
        5,
        0,
        (WindowInfo::width/2),
        (WindowInfo::height/2),
        10,
        BLUE
    };

    Rectangle playerBatRec = {};
    Rectangle enemyBatRec = {};
    Vector2 ballCenter = {};
    
    // Window
    InitWindow(WindowInfo::width, WindowInfo::height, WindowInfo::title);
    SetTargetFPS(WindowInfo::FPS);

    // GAME LOOP
    while (!WindowShouldClose())
    {
        // KEYS
        if (IsKeyDown(KEY_W)) {MoveBatUP(playerBat);}
        if (IsKeyDown(KEY_S)) {MoveBatDOWN(playerBat);}

        CheckCollisionBatBallBorders(ball, playerBatRec, enemyBatRec, ballCenter);

        BeginDrawing();
        ClearBackground(WindowInfo::backgroundColor);
        // ======================================== //

        DrawMiddleLine();
        DrawPlayerBat(playerBat, playerBatRec);
        DrawEnemyBat(enemyBat, enemyBatRec, ball);
        DrawBall(ball, ballCenter);

        // ======================================== //
        EndDrawing();
    }
    CloseWindow();
    return 0;
}