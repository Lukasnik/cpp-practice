#include "Canvas.h"
#include "raylib.h"

// Constructor
Canvas::Canvas(int width, int height)
{
    this->width = width;
    this->height = height;
}

// FUNCTIONS =================== //

// Create Canvas
RenderTexture2D Canvas::Create()
{
    RenderTexture2D canvas = LoadRenderTexture(width, height);  // Create canvas
    BeginTextureMode(canvas);                                   
    ClearBackground(WHITE);                                     // Set WHITE background
    EndTextureMode();

    return canvas;
}