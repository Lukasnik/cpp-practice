#include <vector>
#include "MovePaddle.h"
#include "GameObjects.h"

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