#include "MovePaddle.h"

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