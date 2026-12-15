#include <iostream>

using namespace std;

// Board multidimensional array
constexpr int gridSize = 3;

// Terminal window
const string CLEAR = "\033[2J\033[3J\033[H";

// START GAME
void startGame(char board[gridSize][gridSize]) {

    /* 
    Thanks to 'char board[gridSize][gridSize]' function knows what type of variable it should wait for.
    Not creating new array.
    */ 

    // Fill board with numbers (1 - 9)
    char number = '1';

    for (int row = 0; row < gridSize; row++) {
        for (int column = 0; column < gridSize; column++) {
            board[row][column] = number++; // Fill in those numbers
        }
    }

    // Print board
    for (int row = 0; row < gridSize; row++) {
        for (int column = 0; column < gridSize; column++) {
            cout << board[row][column] << " ";
        }
        cout << "\n";
    }
}

// GET PLAYER'S INPUT
char getPlayerInput(int player) {

    char playerInput;
    string getInputText;

    // Check who is playing now
    if (player == 1) {
        getInputText = "\nX: ";
    } else {
        getInputText = "\nY: ";
    }

    cout << getInputText;
    cin >> playerInput;

    return playerInput;
}

// UPDATE BOARD
void updateBoard(char playerInput, char board[gridSize][gridSize], int player) {

    cout << CLEAR;

    // Check who is playing now
    char updateElement;
    char enemyElement;

    if (player == 1) {
        updateElement = 'X';
        enemyElement = 'Y';
    } else {
        updateElement = 'Y';
        enemyElement = 'X';
    }

    // Check the board
    for (int row = 0; row < gridSize; row++) {
        for (int column = 0; column < gridSize; column++) {
            // Check if element is the same as input or if is already occupied
            if (board[row][column] == playerInput && board[row][column] != enemyElement) {
                board[row][column] = updateElement; // Add "X/Y" instead of entered number
            }
        }
    }
}

// MAIN
int main() {

    // Create 3x3 board
    char board[gridSize][gridSize];
    int player;
    char playerInput;

    // Start the game (+ send info about board)
    startGame(board);

    // GAME LOOP
    while (true) {

        // Player X input
        player = 1;
        playerInput = getPlayerInput(player);

        // Update board for X
        updateBoard(playerInput, board, player);

        // Print board
        for (int row = 0; row < gridSize; row++) {
            for (int column = 0; column < gridSize; column++) {
                cout << board[row][column] << " ";
            }
            cout << "\n";
        }

        // Player Y input
        player = 2;
        playerInput = getPlayerInput(player);

        // Update board for Y
        updateBoard(playerInput, board, player);

        // Print board
        for (int row = 0; row < gridSize; row++) {
            for (int column = 0; column < gridSize; column++) {
                cout << board[row][column] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}