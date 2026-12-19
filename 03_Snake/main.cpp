/*
    ./build.bat
*/

#include <iostream>
#include <vector>
#include "raylib.h"

// GENERATE AND DRAW APPLE AT RANDOM x, y COORDS
void generateApple(int mapX, int mapY, int& appleX, int& appleY) {

    // Map info
    int minValue = 1;
    int maxValue = (mapX * mapY);

    // Generate new apple
    int applePlace = GetRandomValue(minValue, maxValue);
    appleX = (applePlace - 1) % mapX;
    appleY = (applePlace - 1) / mapX;
}

// GENERATE RANDOM SNAKE STARTING POSITION
void generateSnakeStartingPosition(int mapX, int mapY, int& snakeX, int& snakeY, int& snakePlace) {

    // Map info
    int minValue = 1;
    int maxValue = (mapX * mapY);

    // Generate new apple
    snakePlace = GetRandomValue(minValue, maxValue);

    snakeX = (snakePlace - 1) % mapX;
    snakeY = (snakePlace - 1) / mapX;
}

// CHECK WHAT KEY IS PLAYER PRESSING
void checkKeyInputs(char& lastPressedKey, int& snakeX, int& snakeY, int mapX, std::vector<int>& bodyParts, int maxParts) {

    // Log snake's head index
    int headPosition = 0;
    
    // KEY INPUTS
    if (IsKeyPressed(KEY_W)) {          // W
        //std::cout << "W\n";
        snakeY--; 

        bodyParts.pop_back();
        headPosition = (snakeY * mapX + snakeX);
        bodyParts.insert(bodyParts.begin(), headPosition);
        
        //bodyParts[0] = headPosition;
        lastPressedKey = 'W';
    } else if (IsKeyPressed(KEY_A)) {   // A
        //std::cout << "A\n";
        snakeX--;

        bodyParts.pop_back();
        headPosition = (snakeY * mapX + snakeX);
        bodyParts.insert(bodyParts.begin(), headPosition);

        // bodyParts[0] = headPosition;
        lastPressedKey = 'A';
    } else if (IsKeyPressed(KEY_S)) {   // S
        //std::cout << "S\n";
        snakeY++;

        bodyParts.pop_back();
        headPosition = (snakeY * mapX + snakeX);
        bodyParts.insert(bodyParts.begin(), headPosition);

        // bodyParts[0] = headPosition;
        lastPressedKey = 'S';
    } else if (IsKeyPressed(KEY_D)) {   // D
        //std::cout << "D\n";
        snakeX++;

        bodyParts.pop_back();
        headPosition = (snakeY * mapX + snakeX);
        bodyParts.insert(bodyParts.begin(), headPosition);

        // bodyParts[0] = headPosition;
        lastPressedKey = 'D';
    }
}

// MAIN GAME LOOP
int main() {

    // Window info
    const int screenWidth = 800;
    const int screenHeight = 600;
    const int FPS = 60;
    const char *windowName = "Snake";

    // Window settings
    InitWindow(screenWidth, screenHeight, windowName);
    SetTargetFPS(FPS);

    // 2D Map
    const int mapX = 16;
    const int mapY = 12;

    // Snake
    const int snakeWidth = 50;
    const int snakeHeight = 50;
    int snakeX = 0;
    int snakeY = 0;
    char lastPressedKey;
    double lastMoved = 0;
    int maxParts = 0;
    int snakePlace;
    std::vector<int> bodyParts = {0};
    generateSnakeStartingPosition(mapX, mapY, snakeX, snakeY, snakePlace);
    Rectangle snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};
    bodyParts[0] = snakePlace;

    // Apple
    int appleX;
    int appleY;
    generateApple(mapX, mapY, appleX, appleY); // Generate first apple
    const int appleWidth = 50;
    const int appleHeight = 50;
    Rectangle apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight};

    while (!WindowShouldClose()) {

        // Check what KEY is player pressing
        checkKeyInputs(lastPressedKey, snakeX, snakeY, mapX, bodyParts, maxParts);

        // Snake moving on it's own
        if ((GetTime() - lastMoved) >= 1) {
            lastMoved = GetTime();

                std::cout << "\nSNAKE BODY (" << bodyParts.size() << ")\n";

                for (int i : bodyParts) {
                    std::cout << i << std::endl;
                }
        }

        snakeHead = { (float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight };

        // Check if snake ate apple
        if (CheckCollisionRecs(snakeHead, apple)) {

            maxParts++;

            int headPosition = snakeY*mapX+snakeX;
            bodyParts.insert(bodyParts.begin(), headPosition);

            // Gen new apple
            generateApple(mapX, mapY, appleX, appleY);
            apple = { (float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight };
        }

        // ====================================== //
        BeginDrawing();
        ClearBackground(BLACK);
        // -------------------------------------- //

        // Body
        int partX;
        int partY;

        for (int part : bodyParts) {
            partX = (part) % mapX;
            partY = (part) / mapX;
            DrawRectangle(partX*50, partY*50, 50, 50, DARKGREEN);
        }

        // Snake
        DrawRectangleRec(snakeHead, GREEN);

        // Apple
        DrawRectangleRec(apple, RED);

        // -------------------------------------- //
        EndDrawing();
    }
    CloseWindow();
    return 0;
}