#include "Window.h" // Window Settings
#include "Canvas.h"

int main()
{
    // Window
    InitWindow(Window::width, Window::height, Window::title);
    SetTargetFPS(Window::FPS);

    // Canvas
    Canvas canvas(Window::width, Window::height);
    RenderTexture2D board = canvas.Create();

    Vector2 prevMousePos = {-1, -1};

    // GAME LOOP
    while (!WindowShouldClose())
    {
        // DRAW ON CANVAS
        Vector2 mousePos = GetMousePosition();

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        {
            if (prevMousePos.x == -1) {prevMousePos = mousePos;}

            BeginTextureMode(board);
            DrawLineEx(prevMousePos, mousePos, 5, RED);
            EndTextureMode();

            prevMousePos = mousePos;
        }
        else {prevMousePos = {-1, -1};}

        BeginDrawing();
        ClearBackground(WHITE);
        // DRAWING ====================== //

        DrawTextureRec(board.texture, {0, 0, (float)board.texture.width, -(float)board.texture.height,}, {0, 0}, WHITE);
        
        // ============================== //
        EndDrawing();
    }
    UnloadRenderTexture(board);
    CloseWindow();
    return 0;
}