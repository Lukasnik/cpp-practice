#include "raylib.h"
#include "UI.h"
#include "GameObjects.h"
#include "Logic.h"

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