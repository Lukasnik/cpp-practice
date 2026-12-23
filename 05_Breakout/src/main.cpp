#include <iostream>
#include <vector>
#include "raylib.h"

// Other files
#include "MovePaddle.h"
#include "GameObjects.h"
#include "CreateBricks.h"
#include "Collisions.h"
#include "UI.h"
#include "Logic.h"

// F. DRAW BRICKS
void DrawBricks(Texture2D brickTexture, std::vector<Brick> bricks)
{
    for (const Brick& i : bricks) {
        DrawRectangleRec(i.rect, i.color);

        if (i.isDestroyed == false)
        {
            DrawTexture(brickTexture, i.rect.x, i.rect.y, WHITE);
        }
    }
}

// F. MOVE BALL
void MoveBall(Ball& bl, Paddle p, Rectangle player, GameState& state)
{
    // Move ball
    float maxSpeedX = 3;
    bl.y+=bl.speedY;
    bl.x+=bl.speedX;
    Vector2 ballCenter = {bl.x, bl.y};

    // Paddle - Ball collision
    if (CheckCollisionCircleRec(ballCenter, bl.radius, player))
    {
        // Calculate point of collision
        float paddleCenterX = p.x + (p.width / 2);
        float normalizedHit = (bl.x - paddleCenterX) / (p.width / 2);

        bl.speedY *= (-1);
        bl.speedX = normalizedHit*maxSpeedX;
    }

    // Ball - Walls collision
    if (bl.x >= (Window::width - bl.radius/2)) {bl.speedX *= (-1);}
    if (bl.x <= 0 + bl.radius/2) {bl.speedX *= (-1);}
    if (bl.y <= 0 + bl.radius/2) {bl.speedY *= (-1);}
    if (bl.y >= Window::height + 100) {state = GameState::GAME_OVER;}
}

// --------------------- //

int main()
{
    // Configure Window
    InitWindow(Window::width, Window::height, Window::title);
    SetTargetFPS(Window::FPS);

    // Set GameState as 'MENU'
    GameState state = GameState::MENU;

    // Ball
    Ball bl = {
        (Window::width / 2),
        (Window::height / 2),
        10,
        0,
        8,
        RED
    };

    // Paddle
    Paddle p = {
        100,                            // Width
        20,                             // Height
        (Window::width - p.width) / 2,  // X
        (Window::height - 50),          // Y
        BLACK                           // Color
    };
    Rectangle player = {p.x, p.y, p.width, p.height};

    // Bricks
    Brick b;                            // Define brick
    std::vector<Brick> bricks;          // Define vector of bricks

    // Texture
    Texture2D brickTexture = LoadTexture("textures/Brick Texture.png");

    // Create bricks
    CreateBricks(b, bricks);

    // MAIN GAME LOOP
    while (!WindowShouldClose())
    {
        // ============ CALCULATIONS ============ //
        switch (state)
        {
            case GameState::MENU:
            {
                /*
                    Ball and Paddle doesn't move.
                    No need to check collisions.
                    Game is dimmed and 'PLAY' button is showed.
                */
                break;
            }

            case GameState::PLAYING:
            {
                MovePaddle(p, player);                  // Move player's paddle
                CheckCollisionBrickBall(bricks, bl);    // Check collision between bricks and mouse
                MoveBall(bl, p, player, state);         // Move ball

                // Check if player should win
                int d = 0;
                for (const Brick& b : bricks)
                {
                    if (b.isDestroyed == false)
                    {
                        d++;
                    }
                }

                if (d == 0)
                {
                    state = GameState::WIN;
                }

                break;
            }

            case GameState::GAME_OVER:
            {
                /*
                    Ball and Paddle doesn't move.
                    No need to check collisions.
                */
                break;
            }

            case GameState::WIN:
            {
                /*
                    Ball and Paddle doesn't move.
                    No need to check collisions.
                */
                break;
            }
        }

        // ============ DRAWING ============ //
        BeginDrawing();
        ClearBackground(Window::backgroundColor);
        // --------------------------------- //

        DrawRectangleRec(player, p.color);              // Draw paddle
        DrawBricks(brickTexture, bricks);               // Draw bricks
        DrawCircle(bl.x, bl.y, bl.radius, bl.color);    // Draw ball

        switch (state)
        {
            case GameState::MENU:
            {
                ShowMenu(state);
                break;
            }

            case GameState::PLAYING:
            {
                break;
            }

            case GameState::GAME_OVER:
            {
                ShowGameOver(state, bl, p, player, bricks, b);
                break;
            }

            case GameState::WIN:
            {
                ShowWin(state, bl, p, player, bricks, b);
                break;
            }
        }

        // --------------------------------- //
        EndDrawing();
    }
    UnloadTexture(brickTexture);
    CloseWindow();
    return 0;
}