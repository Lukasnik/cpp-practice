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
void generateSnakeStartingPosition(int mapX, int mapY, int& snakeX, int& snakeY) {

    // Map info
    int minValue = 1;
    int maxValue = (mapX * mapY);

    // Generate new apple
    int snakePlace = GetRandomValue(minValue, maxValue);

    snakeX = (snakePlace - 1) % mapX;
    snakeY = (snakePlace - 1) / mapX;
}

// GENERATE SNAKE BODY
void generateSnakeBody() {

}

// CHECK WHAT KEY IS PLAYER PRESSING
void checkKeyInputs(char& lastPressedKey, int& snakeX, int& snakeY) {
    
    // KEY INPUTS
    if (IsKeyPressed(KEY_W)) {          // W
        //std::cout << "W\n";
        snakeY--;
        lastPressedKey = 'W';

    } else if (IsKeyPressed(KEY_A)) {   // A
        //std::cout << "A\n";
        snakeX--;
        lastPressedKey = 'A';
    } else if (IsKeyPressed(KEY_S)) {   // S
        //std::cout << "S\n";
        snakeY++;
        lastPressedKey = 'S';
    } else if (IsKeyPressed(KEY_D)) {   // D
        //std::cout << "D\n";
        snakeX++;
        lastPressedKey = 'D';
    }
}

// CREATE SNAKE BODY PARTS
void createSnakeBody(char lastPressedKey, int snakeX, int snakeY, int mapX) {

    int bodyPlace = (snakeY * mapX + snakeX);

    int nextPieceX;
    int nextPieceY;

    // Draw body
    // Check last pressed key
    if (lastPressedKey == 'W') { // Bottom
        nextPieceX = ((bodyPlace - 1) % mapX) + 1;
        nextPieceY = ((bodyPlace - 1) / mapX) + 1;
    }
    if (lastPressedKey == 'A') { // Top
        nextPieceX = ((bodyPlace - 1) % mapX) + 1;
        nextPieceY = ((bodyPlace - 1) / mapX);
    }
    if (lastPressedKey == 'S') { // Left
        nextPieceX = ((bodyPlace - 1) % mapX) + 1;
        nextPieceY = ((bodyPlace - 1) / mapX) - 1;
    }
    if (lastPressedKey == 'D') { // Right
        nextPieceX = ((bodyPlace - 1) % mapX) - 1;
        nextPieceY = ((bodyPlace - 1) / mapX);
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
    int mapGrid[mapY][mapX];

    // Snake
    const int snakeWidth = 50;
    const int snakeHeight = 50;
    int snakeX = 0;
    int snakeY = 0;
    double lastMoved = 0;
    char lastPressedKey;
    char lastDirection;
    int nextPieceX;
    int nextPieceY;
    std::vector<int> bodyParts;
    generateSnakeStartingPosition(mapX, mapY, snakeX, snakeY);
    Rectangle snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};
    Rectangle snakeBody; //= {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};

    // Apple
    int appleX;
    int appleY;
    generateApple(mapX, mapY, appleX, appleY); // Generate first apple
    const int appleWidth = 50;
    const int appleHeight = 50;
    Rectangle apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight};

    while (!WindowShouldClose()) {

        // Check what KEY is player pressing
        checkKeyInputs(lastPressedKey, snakeX, snakeY);

        // // Snake moving on it's own
        // if ((GetTime() - lastMoved) >= 0.2) {
        //     lastMoved = GetTime();

        //     // Check last pressed key
        //     if (lastPressedKey == 'W') { 
        //         snakeY--;
        //     }
        //     if (lastPressedKey == 'A') { 
        //         snakeX--;
        //     }
        //     if (lastPressedKey == 'S') { 
        //         snakeY++;
        //     }
        //     if (lastPressedKey == 'D') { 
        //         snakeX++;
        //     }
        // }

        snakeHead = { (float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight };

        // Check if snake ate apple
        if (CheckCollisionRecs(snakeHead, apple)) {
            // Log
            //int bodyPlace = (snakeY * mapX + snakeX);
            //bodyParts.push_back(bodyPlace);

            //std::cout << "\nSNAKE BODY (" << bodyParts.size() << ")\n";

            //for (int i : bodyParts) {
            //    std::cout << i << std::endl;

            // Gen new apple
            generateApple(mapX, mapY, appleX, appleY);
            apple = { (float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight };
            


            // // Draw body
            // // Check last pressed key
            // if (lastPressedKey == 'W') { // Bottom
            //     nextPieceX = ((bodyPlace - 1) % mapX) + 1;
            //     nextPieceY = ((bodyPlace - 1) / mapX) + 1;
            // }
            // if (lastPressedKey == 'A') { // Top
            //     nextPieceX = ((bodyPlace - 1) % mapX) + 1;
            //     nextPieceY = ((bodyPlace - 1) / mapX);
            // }
            // if (lastPressedKey == 'S') { // Left
            //     nextPieceX = ((bodyPlace - 1) % mapX) + 1;
            //     nextPieceY = ((bodyPlace - 1) / mapX) - 1;
            // }
            // if (lastPressedKey == 'D') { // Right
            //     nextPieceX = ((bodyPlace - 1) % mapX) - 1;
            //     nextPieceY = ((bodyPlace - 1) / mapX);
            // }
        }

        // ====================================== //
        BeginDrawing();
        ClearBackground(BLACK);
        // -------------------------------------- //

        // Apple
        DrawRectangleRec(apple, RED);

        // Snake
        DrawRectangleRec(snakeHead, GREEN);

        DrawRectangle(nextPieceX*50, nextPieceY*50, 50, 50, DARKGREEN);

        // -------------------------------------- //
        EndDrawing();
    }
    CloseWindow();
    return 0;
}