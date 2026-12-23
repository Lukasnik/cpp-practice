#pragma once
#include "raylib.h"

// =========== Game States =========== //
enum class GameState
{
    MENU,
    PLAYING,
    GAME_OVER,
    WIN
};

// ============== Window ============== //
struct Window
{
    static constexpr const int width = 800;
    static constexpr const int height = 600;
    static constexpr const int FPS = 60;
    static constexpr const char *title = "Breakout";
    static constexpr const Color backgroundColor = BLUE;
};

// ============== Bricks ============== //
struct Brick
{
    Rectangle rect;
    Color color;
    bool isDestroyed;
};

// ============== Paddle ============== //
struct Paddle
{
    float width;
    float height;
    float x;
    float y;
    Color color;
};

// =============== Ball =============== //
struct Ball
{
    float x;
    float y;
    float radius;
    float speedX;
    float speedY;
    Color color;
};