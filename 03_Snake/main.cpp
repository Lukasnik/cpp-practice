#include <iostream>
#include <vector>
#include "raylib.h"

// CREATE FIRST APPLE
void appleStartingPosition(int mapX, int& appleX, int& appleY) {

    int startingPos = 89;

    appleX = (startingPos) % mapX;
    appleY = (startingPos) / mapX;
}

// GENERATE APPLE AT RANDOM x, y COORDS
void generateApple(int mapX, int mapY, int& appleX, int& appleY, std::vector<int> bodyParts) {

    // Map info
    int minValue = 0;
    int maxValue = (mapX * mapY) - 1;

    int applePlace = GetRandomValue(minValue, maxValue);

    // Generate new apple
    for (int position : bodyParts) {
        if (position == applePlace) {applePlace = GetRandomValue(minValue, maxValue);}
    }

    appleX = (applePlace) % mapX;
    appleY = (applePlace) / mapX;
}

// GENERATE SNAKE STARTING POSITION
void snakeStartingPosition(int mapX, int& snakeX, int& snakeY) {

    int startingPos = 84;

    snakeX = (startingPos) % mapX;
    snakeY = (startingPos) / mapX;
}

// CHECK LAST PRESSED KEY
void checkKeyInputs(char& lastPressedKey) {
    
    if (IsKeyPressed(KEY_W)) {lastPressedKey = 'W';} 
    else if (IsKeyPressed(KEY_A)) {lastPressedKey = 'A';} 
    else if (IsKeyPressed(KEY_S)) {lastPressedKey = 'S';} 
    else if (IsKeyPressed(KEY_D)) {lastPressedKey = 'D';}
}

// PRINT 'GAME OVER'
void gameOverSequence(int screenWidth, int screenHeight) {
    // 'GAME OVER' text
    const char* gameOverText = "GAME OVER";
    const int fontSize = 50;

    int textWidth = MeasureText(gameOverText, fontSize);
    int textPosX = (screenWidth - textWidth) / 2;
    int textPosY = (screenHeight - fontSize) / 2;

    DrawText(gameOverText, textPosX, textPosY, fontSize, RED);
}

// DRAW SCENE WHILE ALIVE
void drawPlayingScene(Rectangle& snakeHead, Rectangle& apple, Rectangle& snakeBody, std::vector<int>& bodyParts, int mapX, int snakeWidth, bool& gameOver) {
    // Snake head
    DrawRectangleRec(snakeHead, GREEN);

    // Body
    for (int i = 0; i < bodyParts.size(); i++) {

        int part = bodyParts[i]; 

        int partX = (part) % mapX;
        int partY = (part) / mapX;

        snakeBody = {(float)(partX*snakeWidth), (float)(partY*snakeWidth), (float)snakeWidth, (float)snakeWidth};
        DrawRectangleRec(snakeBody, GREEN);

        // Check collision between 'snakeHead' and 'snakeBody'
        if (CheckCollisionRecs(snakeHead, snakeBody)) {
            gameOver = true;
        }
    }

    // Apple
    DrawRectangleRec(apple, RED);
}

// DRAW AFTER DYING SCENE
void drawDeadScene(int screenWidth, int screenHeight, std::vector<int>& bodyParts, double& sincePartRemoved, int snakeWidth, int mapX, Rectangle& snakeBody) {
    if (!bodyParts.empty() && GetTime() - sincePartRemoved >= 0.05) {
        sincePartRemoved = GetTime();
        bodyParts.pop_back();
    }

    // Body
    for (int i = 0; i < bodyParts.size(); i++) {

        int part = bodyParts[i]; 

        int partX = (part) % mapX;
        int partY = (part) / mapX;

        snakeBody = {(float)(partX*snakeWidth), (float)(partY*snakeWidth), (float)snakeWidth, (float)snakeWidth};
        DrawRectangleRec(snakeBody, GREEN);
    }

    // Display 'GAME OVER'
    if (bodyParts.empty()) {
        gameOverSequence(screenWidth, screenHeight);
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
    const int mapX = screenWidth / 50;
    const int mapY = screenHeight / 50;
    bool gameOver = false;

    // Logic
    char lastPressedKey = ' ';
    double lastMoved = 0;
    bool ateApple = false;
    bool gameOverOff = false;
    double sincePartRemoved = 0;

    // Snake
    const int snakeWidth = 50;
    const int snakeHeight = 50;
    int snakeX = 0;
    int snakeY = 0;
    snakeStartingPosition(mapX, snakeX, snakeY);
    Rectangle snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};

    // Snake body
    Rectangle snakeBody;
    std::vector<int> bodyParts = {0, 0};
    bodyParts[0] = (snakeY*mapX+snakeX) - 1;
    bodyParts[1] = (snakeY*mapX+snakeX) - 2;

    // Apple
    int appleX;
    int appleY;
    const int appleWidth = 50;
    const int appleHeight = 50;
    appleStartingPosition(mapX, appleX, appleY);
    Rectangle apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight};

    while (!WindowShouldClose()) {

        // Get last pressed key
        checkKeyInputs(lastPressedKey);

        // If snake goes off the map
        if (snakeX < 0 || snakeX >= mapX || snakeY < 0 || snakeY >= mapY) {
            gameOver = true;
        }

        // Make snake move on it's own
        if ((GetTime() - lastMoved) >= 0.2) {
            lastMoved = GetTime();

            if (!gameOver) {
                // If player pressed any key
                if (lastPressedKey == 'W' || lastPressedKey == 'A' || lastPressedKey == 'S' || lastPressedKey == 'D') {
                    
                    // Save old head position
                    int oldHeadPosition = snakeY * mapX + snakeX;
                    bodyParts.insert(bodyParts.begin(), oldHeadPosition);

                    // If no apple was eaten, remove last body part - otherwise let it be
                    if (!ateApple) {
                        bodyParts.pop_back();
                    } else {
                        ateApple = false;
                    }

                    // Get direction
                    if (lastPressedKey == 'W') {snakeY--;}
                    else if (lastPressedKey == 'A') {snakeX--;} 
                    else if (lastPressedKey == 'S') {snakeY++;} 
                    else if (lastPressedKey == 'D') {snakeX++;}

                    // Log head position and position of every body part
                    std::cout << "\n\nHEAD: " << oldHeadPosition - 1;
                    std::cout <<   "\nBODY: ";

                    for (int i : bodyParts) {std::cout << i << ", ";}
                }   
            }
        }

        // Update snake position
        snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};

        // Check collision between 'snakeHead' and 'apple'
        if (CheckCollisionRecs(snakeHead, apple)) {
            ateApple = true;

            // Gen new apple
            generateApple(mapX, mapY, appleX, appleY, bodyParts);
            apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight};
        }

        // ====================================== //
        BeginDrawing();
        ClearBackground(BLACK);
        // -------------------------------------- //

        if (!gameOver) {
            drawPlayingScene(snakeHead, apple, snakeBody, bodyParts, mapX, snakeWidth, gameOver);
        } else { 
            drawDeadScene(screenWidth, screenHeight, bodyParts, sincePartRemoved, snakeWidth, mapX, snakeBody);
        }

        // -------------------------------------- //
        EndDrawing();
    }
    CloseWindow();
    return 0;
}