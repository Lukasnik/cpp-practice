#include <iostream>
#include <vector>
#include "raylib.h"

// Game States
enum class GameState
{
    MENU,
    PLAYING,
    GAME_OVER,
    WIN
};

// S.Window
struct Window
{
    static constexpr const int width = 800;
    static constexpr const int height = 600;
    static constexpr const int FPS = 60;
    static constexpr const char *title = "Breakout";
    static constexpr const Color backgroundColor = BLUE;
};

// S.Bricks
struct Brick
{
    Rectangle rect;
    Color color;
    bool isDestroyed;
};

// S.Paddle
struct Paddle
{
    float width;
    float height;
    float x;
    float y;
    Color color;
};

// S.BALL
struct Ball
{
    float x;
    float y;
    float radius;
    float speedX;
    float speedY;
    Color color;
};

// F. CREATE ALL BRICKS
void CreateBricks(Brick& b, std::vector<Brick>& bricks)
{
    // Create all bricks
    for (int y = 0; y < 5; y++)
    {
        for (int x = 0; x < (Window::width / 50); x++)
        {
            float newX = x * 50;
            float newY = y * 20;
            float width = 50;
            float height = 20;

            // Assign random color
            int randColNum = GetRandomValue(1, 4);
            switch (randColNum)
            {
                case 1:
                b.color = {220, 137, 41, 255};
                break;

                case 2:
                b.color = {190, 118, 34, 255};
                break;

                case 3:
                b.color = {214, 150, 76, 255};
                break;

                case 4:
                b.color = ORANGE;
                break;
            }
            b.isDestroyed = false;
            b.rect = {newX, newY, width, height};
            bricks.push_back(b);
        }
    }

    /*
    // Debug info
    for (int i = 0; i < bricks.size(); i++)
    {
        std::cout << i << ":\n";
        std::cout << "X: " << bricks[i].rect.x << "\n";
        std::cout << "Y: " << bricks[i].rect.y << "\n";
        std::cout << "W: " << bricks[i].rect.width << "\n";
        std::cout << "H: " << bricks[i].rect.height << "\n";
        std::cout << "\n";
    }
    */
}

// F. CHECK IF BRICK SHOULD BE DESTROYED
void CheckCollisionBrickBall(std::vector<Brick>& bricks, Ball& bl)
{
    for (Brick& j : bricks)
    {
        Vector2 ballCenter = {bl.x, bl.y};
        if (CheckCollisionCircleRec(ballCenter, bl.radius, j.rect))
        {
            if (j.isDestroyed == false)
            {
                bl.speedY*=(-1);
                j.color = BLANK;
                j.isDestroyed = true;
                break;
            }
        }
    }
}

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

// F. MOVE PADDLE
void MovePaddle(Paddle& p, Rectangle& player)
{
    // KEYS
    if (IsKeyDown(KEY_A))
    {
        if (p.x >= 0)
        {
            p.x-=4;
        }
    }
    if (IsKeyDown(KEY_D))
    {
        if (p.x <= (Window::width - p.width))
        {
            p.x+=4;
        }
    }

    player = {p.x, p.y, p.width, p.height};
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

// F. SHOW MENU
void ShowMenu(GameState& state)
{
    // 'BREAKOUT' text
    int titleFont = 50;
    const char *titleText = "BREAKOUT";
    Color titleColor = RAYWHITE;
    int textPosX = (Window::width - MeasureText(titleText, titleFont)) / 2;
    int textPosY = (Window::height - titleFont) * 1/3;
    Rectangle bgDim = {0, 0, Window::width, Window::height};

    // 'PLAY' button text
    int playFont = 40;
    const char *playText = "PLAY";
    Color playColor = BLACK;
    Color recColor = RED;
    int playTextPosX = (Window::width - MeasureText(playText, playFont)) / 2;
    int playTextPosY = (Window::height - playFont) * 2/3;
    Rectangle playButton = {(Window::width - 200) / 2, (Window::height - 75) *2/3, 200, 75};

    // Draw 'BREAKOUT' text and dim background
    DrawRectangleRec(bgDim, Fade(BLACK, 0.85f));                            // Dim background
    DrawText(titleText, textPosX, textPosY, titleFont, titleColor);         // Print 'BREAKOUT' text

    // Mouse position
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, playButton);

    // If 'PLAY' button is being hovered by mouse
    if (isHovered)
    {
        recColor = GRAY;
    }

    // If 'PLAY' button is hovered and pressed
    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        state = GameState::PLAYING;
    }

    // Draw 'PLAY' button and it's text
    DrawRectangleRec(playButton, recColor);                                 // Draw 'PLAY' button
    DrawText(playText, playTextPosX, playTextPosY, playFont, playColor);    // Draw 'PLAY' text
}

// F. RESTART GAME
void RestartGame(Ball &bl, Paddle& p, Rectangle& player, std::vector<Brick>& bricks, Brick& b)
{
    // Ball
    bl.x = (Window::width / 2);
    bl.y = (Window::height / 2);
    bl.speedX = 0;
    bl.speedY = 8;

    // Paddle
    p.x = ((Window::width - p.width) / 2);
    p.y = (Window::height - 50);
    player = {p.x, p.y, p.width, p.height};

    bricks.clear();
    CreateBricks(b, bricks);
}

// F. SHOW 'GAME OVER'
void ShowGameOver(GameState& state, Ball& bl, Paddle& p, Rectangle& player, std::vector<Brick>& bricks, Brick& b)
{
    // 'GAME OVER' text
    int GOFont = 50;
    const char *GOText = "GAME OVER";
    Color GOColor = RAYWHITE;
    int GOPosX = (Window::width - MeasureText(GOText, GOFont)) / 2;
    int GOPosY = (Window::height - GOFont) * 1/3;
    Rectangle bgDim = {0, 0, Window::width, Window::height};

    // Draw 'GAME OVER' text and dim background
    DrawRectangleRec(bgDim, Fade(BLACK, 0.85f));                            // Dim background
    DrawText(GOText, GOPosX, GOPosY, GOFont, GOColor);                      // Print 'GAME OVER' text

    // 'PLAY AGAIN' button text
    int PAFont = 40;
    const char *PAText = "PLAY AGAIN";
    Color PAColor = BLACK;
    Color PARecColor = RED;
    int PATextPosX = (Window::width - MeasureText(PAText, PAFont)) / 2;
    int PATextPosY = (Window::height - PAFont) * 2/3;

    Rectangle PAButton = {(Window::width - 300) / 2, (Window::height - 75) *2/3, 300, 75};

    // Mouse position
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, PAButton);

    // If 'PLAY AGAIN' button is being hovered by mouse
    if (isHovered)
    {
        PARecColor = GRAY;
    }

    // If 'PLAY AGAIN' button is hovered and pressed
    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        RestartGame(bl, p, player, bricks, b);
        state = GameState::PLAYING;
    }

    // 'PLAY AGAIN' button
    DrawRectangleRec(PAButton, PARecColor);
    DrawText(PAText, PATextPosX, PATextPosY, PAFont, PAColor);              // Draw 'PLAY' text
}

// F. SHOW 'WIN'
void ShowWin(GameState& state, Ball& bl, Paddle& p, Rectangle& player, std::vector<Brick>& bricks, Brick& b)
{
    // 'WIN' text
    int winFont = 50;
    const char *winText = "YOU WON!";
    Color winColor = {252, 255, 39, 255};
    int winPosX = (Window::width - MeasureText(winText, winFont)) / 2;
    int winPosY = (Window::height - winFont) * 1/3;
    Rectangle bgDim = {0, 0, Window::width, Window::height};

    // Draw 'WIN' text and dim background
    DrawRectangleRec(bgDim, Fade(BLACK, 0.85f));                                 // Dim background
    DrawText(winText, winPosX, winPosY, winFont, winColor);                      // Print 'GAME OVER' text

    // 'PLAY AGAIN' button text
    int PAFont = 40;
    const char *PAText = "PLAY AGAIN";
    Color PAColor = BLACK;
    Color PARecColor = RED;
    int PATextPosX = (Window::width - MeasureText(PAText, PAFont)) / 2;
    int PATextPosY = (Window::height - PAFont) * 2/3;

    Rectangle PAButton = {(Window::width - 300) / 2, (Window::height - 75) *2/3, 300, 75};

    // Mouse position
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, PAButton);

    // If 'PLAY AGAIN' button is being hovered by mouse
    if (isHovered)
    {
        PARecColor = GRAY;
    }

    // If 'PLAY AGAIN' button is hovered and pressed
    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        RestartGame(bl, p, player, bricks, b);
        state = GameState::PLAYING;
    }

    // 'PLAY AGAIN' button
    DrawRectangleRec(PAButton, PARecColor);
    DrawText(PAText, PATextPosX, PATextPosY, PAFont, PAColor);              // Draw 'PLAY' text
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