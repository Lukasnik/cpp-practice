#include <iostream>

using namespace std;

// Board multidimensional array
constexpr int gridSize = 3;

// Terminal window
const string CLEAR = "\033[2J\033[3J\033[H";

// START GAME
void createInitialBoard(char board[gridSize][gridSize]) {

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

// PRINT UPDATED BOARD
void printUpdatedBoard(char board[gridSize][gridSize]) {

    cout << CLEAR;

    // Only prints the updated board, nothing else
    for (int row = 0; row < gridSize; row++) {
        for (int column = 0; column < gridSize; column++) {
            cout << board[row][column] << " ";
        }
        cout << "\n";
    }
}

// CHECK IF PLAYER WON
bool checkWin(char board[gridSize][gridSize], int player) {

    // Check who is playing now
    char playerSymbol;

    if (player == 1) {
        playerSymbol = 'X';
    } else {
        playerSymbol = 'Y';
    }

    int elementsFound;

    // Find winner OR end game
    // Based on rows
    for (int column = 0; column < gridSize; column++) {
        elementsFound = 0;
        for (int row = 0; row < gridSize; row++) {
            if (board[row][column] == playerSymbol) {
                elementsFound++;
                
                if (elementsFound == 3) {
                    return true;
                }
            }
        }
    }

    // Based on columns
    for (int row = 0; row < gridSize; row++) {
        elementsFound = 0;
        for (int column = 0; column < gridSize; column++) {
            if (board[row][column] == 'X') {
                elementsFound++;
                
                if (elementsFound == 3) {
                    return true;
                }
            }
        }
    }

    // Based on main diagonal
    elementsFound = 0;
    for (int row = 0; row < gridSize; row++) {
        if (board[row][row] == 'X') {
            elementsFound++;

            if (elementsFound == 3) {
                return true;
            }
        }
    }

    // Based on the other diagonal
    elementsFound = 0;
    for (int row = 0, column = 2; row <= 2; row++, column--) {
        if (board[row][column] == 'X') {
            elementsFound++;
        
            if (elementsFound == 3) {
                return true;
            }
        }
    }

    return false;
}

// MAIN
int main() {

    // Board & game info
    char board[gridSize][gridSize];
    int player;
    char playerInput;
    bool endGame = false;
    bool playerState = false;
    bool win = true;

    // Create and print board (+ send info about board)
    createInitialBoard(board);

    while (true) {
        // X
        player = 1;
        playerInput = getPlayerInput(player); // Get input from player X

        updateBoard(playerInput, board, player); // Update the board
        printUpdatedBoard(board);

        playerState = checkWin(board, player); // Check if player won or if the game should continue

        if (playerState == win) {
            cout << "\nPlayer X won!";
            return 0;
        }

        // Y
        player = 2;
        playerInput = getPlayerInput(player); // Get input from player X

        updateBoard(playerInput, board, player); // Update the board
        printUpdatedBoard(board);

        playerState = checkWin(board, player); // Check if player won or if the game should continue

        if (playerState == win) {
            cout << "\nPlayer Y won!";
            return 0;
        }
    }
    return 0;
}