#pragma once
#include "raylib.h"

class Canvas
{
    public:
        int width;
        int height;

    Canvas(int width, int height);

    // Fucntions
    RenderTexture2D Create();
    void Show();
};