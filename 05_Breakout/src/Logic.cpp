#include <vector>
#include "Logic.h"
#include "GameObjects.h"
#include "CreateBricks.h"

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