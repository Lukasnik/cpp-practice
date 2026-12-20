#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"

// COLORS
Color snakeColor = {102, 204, 0, 255};
Color appleColor = {255, 0, 0, 255};
Color platformColor = {32, 32, 32, 255};
Color headerColor = {20, 20, 20, 255};

// CREATE FIRST APPLE
void appleStartingPosition(int mapX, int& appleX, int& appleY) {

    int startingPos = 89;

    appleX = (startingPos) % mapX;
    appleY = (startingPos) / mapX;
}

// GENERATE APPLE AT RANDOM x, y COORDS
void generateApple(int mapX, int mapY, int& appleX, int& appleY, std::vector<int> bodyParts) {

    // Map info
    int minValue = 16;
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
void gameOverSequence(int screenWidth, int screenHeight, int score, bool& playAgain) {
    // 'GAME OVER' text
    const char* gameOverText = "GAME OVER";
    const int gameOverFontSize = 50;

    // 'Score %d' text
    const char* scoreText = TextFormat("Score: %d", score);
    const int scoreFontSize = 25;

    // 'PLAY AGAIN' button
    Rectangle playAgainButton = {(float)(300), (float)(450), 200, 50};
    const char* playAgainText = "PLAY AGAIN";
    const int playAgainFontSize = 27;
    Color playAgainColor = {RED};

    int textWidth = MeasureText(gameOverText, gameOverFontSize); // 'GAME OVER' measurements
    int scoreWidth = MeasureText(TextFormat("Score: %d", score), scoreFontSize); // 'Score %d' measurements

    int textPosX = (screenWidth - textWidth) / 2;
    int textPosY = (screenHeight - gameOverFontSize) * 1/3;
    int scorePosX = (screenWidth - scoreWidth) / 2;
    int scorePosY = (screenHeight - 25) * 2/4;

    // GAME OVER
    DrawText(gameOverText, textPosX, textPosY, gameOverFontSize, RED);

    // SCORE
    DrawText(scoreText, scorePosX, scorePosY, 25, WHITE);

    // CHECK IF 'PLAY AGAIN' IS PRESSED OR BEING HOVERED OVER
    Vector2 mousePosition = GetMousePosition();
    bool hoveringPlayAgainButton = CheckCollisionPointRec(mousePosition, playAgainButton);

    if (hoveringPlayAgainButton) {
        playAgainColor = {GRAY};
    }

    if (hoveringPlayAgainButton && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        playAgain = true;
        std::cout << playAgain << std::endl;
    }

    // PLAY AGAIN
    DrawRectangleRec(playAgainButton, playAgainColor);
    DrawText(playAgainText, 318, 464, playAgainFontSize, WHITE);
}

// DRAW HEADER FOR SCORE
void drawHeader(int score) {
    
    DrawRectangle(0, 0, 16*50, 1*50, headerColor);
    DrawText(TextFormat("Score: %d", score), 1*50/2, 1*15, 25, WHITE);
    
}

// DRAW SCENE WHILE ALIVE
void drawPlayingScene(Rectangle& snakeHead, Rectangle& apple, Rectangle& snakeBody, std::vector<int>& bodyParts, int mapX, int snakeWidth, bool& gameOver, int score) {

    // Draw header
    drawHeader(score);

    // Snake head
    DrawRectangleRec(snakeHead, snakeColor);

    // Body
    for (int i = 0; i < bodyParts.size(); i++) {

        int part = bodyParts[i]; 

        int partX = (part) % mapX;
        int partY = (part) / mapX;

        snakeBody = {(float)(partX*snakeWidth), (float)(partY*snakeWidth), (float)snakeWidth, (float)snakeWidth};
        DrawRectangleRec(snakeBody, snakeColor);

        // Check collision between 'snakeHead' and 'snakeBody'
        if (CheckCollisionRecs(snakeHead, snakeBody)) {
            gameOver = true;
        }
    }

    // Apple
    DrawRectangleRec(apple, appleColor);
}

// DRAW AFTER DYING SCENE
void drawDeadScene(int screenWidth, int screenHeight, std::vector<int>& bodyParts, double& sincePartRemoved, int snakeWidth, int mapX, Rectangle& snakeBody, int score, bool& playAgain) {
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
        DrawRectangleRec(snakeBody, snakeColor);

        // Draw header
        drawHeader(score);
    }

    // Display 'GAME OVER'
    if (bodyParts.empty()) {
        ClearBackground(BLACK);
        gameOverSequence(screenWidth, screenHeight, score, playAgain);
    }
}

// CHECK COLLISIONS BETWEEN AN APPLE AND A SNAKE
void collisionHeadApple(Rectangle snakeHead, Rectangle& apple, bool& ateApple, int mapX, int mapY, int& appleX, int& appleY, std::vector<int>& bodyParts, int appleWidth, int appleHeight, int& score) {
    // Check collision between 'snakeHead' and 'apple'
    if (CheckCollisionRecs(snakeHead, apple)) {
        ateApple = true;
        score++;

        // Gen new apple
        generateApple(mapX, mapY, appleX, appleY, bodyParts);
        apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), (float)appleWidth, (float)appleHeight};
    }
}

// SNAKE MOVEMENT AND BODY GENERATION
void snakeMovementAndBody(double& lastMoved, bool& gameOver, char lastPressedKey, int& snakeX, int& snakeY, int mapX, bool& ateApple, std::vector<int>& bodyParts) {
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
}

void checkBorderCollisions(int snakeX, int snakeY, int mapX, int mapY, bool& gameOver) {
    if (snakeX < 0 || snakeX >= mapX || snakeY < 1 || snakeY >= mapY) {
        gameOver = true;
    }
}

// RESET GAME
void reset(char& lastPressedKey, double& lastMoved, bool& ateApple, double& sincePartRemoved, int& score, bool& playAgain, int& snakeX, int& snakeY, int mapX, int snakeWidth, int snakeHeight, Rectangle& snakeHead, int& appleX, int& appleY, Rectangle& apple, std::vector<int>& bodyParts, bool& gameOver) {
    
    // Logic
    lastPressedKey = ' ';
    lastMoved = 0;
    ateApple = false;
    sincePartRemoved = 0;
    score = 0;
    playAgain = false;
    gameOver = false;

    // Snake
    snakeX = 0;
    snakeY = 0;
    snakeStartingPosition(mapX, snakeX, snakeY);
    snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), (float)snakeWidth, (float)snakeHeight};

    // Snake body
    bodyParts = {0, 0};
    bodyParts[0] = (snakeY*mapX+snakeX) - 1;
    bodyParts[1] = (snakeY*mapX+snakeX) - 2;

    // Apple
    appleX;
    appleY;
    const int appleWidth = 50;
    const int appleHeight = 50;
    appleStartingPosition(mapX, appleX, appleY);
    apple = {(float)(appleX*appleWidth), (float)(appleY*appleWidth), appleWidth, appleHeight};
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
    double sincePartRemoved = 0;
    int score = 0;
    bool playAgain = false;

    // Snake
    const int snakeWidth = 50;
    const int snakeHeight = 50;
    int snakeX = 0;
    int snakeY = 0;
    snakeStartingPosition(mapX, snakeX, snakeY);
    Rectangle snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight};

    // Snake body
    Rectangle snakeBody;
    std::vector<int> bodyLines;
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

        // PLAY ROUND
        checkKeyInputs(lastPressedKey); // Get last pressed key
        checkBorderCollisions(snakeX, snakeY, mapX, mapY, gameOver); // If snake goes off the map
        snakeMovementAndBody(lastMoved, gameOver, lastPressedKey, snakeX, snakeY, mapX, ateApple, bodyParts); // Make snake move on it's own and generate his body
        snakeHead = {(float)(snakeX*snakeWidth), (float)(snakeY*snakeWidth), snakeWidth, snakeHeight}; // Update snake position
        collisionHeadApple(snakeHead, apple, ateApple, mapX, mapY, appleX, appleY, bodyParts, appleWidth, appleHeight, score); // Check collision between 'snakeHead' and 'apple'

        // ====================================== //
        BeginDrawing();
        ClearBackground(platformColor);
        // -------------------------------------- //

        if (!gameOver) {
            drawPlayingScene(snakeHead, apple, snakeBody, bodyParts, mapX, snakeWidth, gameOver, score);
        } else { 
            drawDeadScene(screenWidth, screenHeight, bodyParts, sincePartRemoved, snakeWidth, mapX, snakeBody, score, playAgain);

            if (playAgain == true) {
                reset(lastPressedKey, lastMoved, ateApple, sincePartRemoved, score, playAgain, snakeX, snakeY, mapX, snakeWidth, snakeHeight, snakeHead, appleX, appleY, apple, bodyParts, gameOver);
                drawPlayingScene(snakeHead, apple, snakeBody, bodyParts, mapX, snakeWidth, gameOver, score);
            }
        }
        // -------------------------------------- //
        EndDrawing();
    }
    CloseWindow();
    return 0;
}