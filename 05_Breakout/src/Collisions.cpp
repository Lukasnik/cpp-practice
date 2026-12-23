#include "raylib.h"
#include "Collisions.h"
#include "GameObjects.h"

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