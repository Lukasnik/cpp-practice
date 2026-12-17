#include <iostream>
using namespace std;

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Board multidimensional array
constexpr int gridSize = 3;

// Terminal window
const string WINDOW_NAME = "\033]0;TicTacToe\007"; // Changes the name of terminal window
const string CLEAR = "\033[2J\033[3J\033[H";
const string RESET = "\033[0m";
const string INVERT = "\033[7m";
const string DIM = "\033[90m";
const string cX = "\033[92m";
const string cO = "\033[91m";


// START GAME
void createInitialBoard(char board[gridSize][gridSize]) {

    cout << CLEAR;

    /* 
    Thanks to 'char board[gridSize][gridSize]' function knows what type of variable it should wait for.
    Not creating new array.
    */ 

    // Fill board with numbers (1 - 9)
    char number = '1';

    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {
            board[row][col] = number++; // Fill in those numbers
        }
    }

    // Print frame
    cout << DIM << "╭——— " << RESET << "TicTacToe" << DIM << " ———┬— " << RESET << "Mode" << DIM << " ——╮\n";
    cout <<        "│                 │         │\n" << RESET;

    // Print board and frame
    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {
            // Print grid columns
            if (row == 0 && col == (gridSize - 1)) {
                cout << DIM << board[row][col] << RESET;
                cout << DIM << "    │   " << RESET << INVERT << "1v1" << RESET << "   " << DIM << "│" << RESET;

                //cout << DIM << board[row][col] << RESET;
                //cout << "    │         │";
            } else if (col == 0) {
                cout << DIM << "│    " << RESET;
                cout << DIM << board[row][col] << RESET;
                cout << " | ";
            } else if (col == (gridSize - 1)) {
                cout << DIM << board[row][col] << RESET;
                cout << DIM << "    │         │" << RESET;

                //cout << DIM << board[row][col] << RESET;
                //cout << "    │  1v1    │";
            } else {
                cout << DIM << board[row][col] << RESET;
                cout << " | ";
            }
        }
        // Print grid rows
        if (row == (gridSize - 1)) {
            continue;
        } else {
            cout << DIM << "\n│" << RESET << "   ---┼---┼---   " << DIM << "│         │\n" << RESET;
        }
    }

    // Print frame
    cout << DIM << "\n│                 │         │";
    cout <<        "\n╰—————————————————┴—————————╯\n" << RESET;
}

// ASK PLAYER FOR INPUT
void askForInput(int player) {

    // Check who is playing now
    string symbol;

    if (player == 1) {
        symbol = cX + "X" + RESET;
    } else {
        symbol = cO + "O" + RESET;
    }

    cout << DIM << "\n├ " << RESET << symbol << "'s move: ";
}

// GET PLAYER'S INPUT
char getPlayerInput(int player, char board[gridSize][gridSize], int moves) {

    char playerInput;

    /*
    Checking if some slot in 2D array board is already taken itself:
        - Converting number to 2D array coordinates: 5 -> [x, y] = [1, 1]
        - We can calculate it like this: 
                                        1) 5 - 1 = 4
                                        2) x = 4 / 3 = 1
                                        3) y = 4 % 3 = 1
        
        - Then we only check if char at this coordinate is equal to char inputed by the player
    */

    // Check if player entered valid input
    while (!(cin >> playerInput) || cin.peek() != '\n' || (playerInput - '0') < 1 || (playerInput - '0') > (gridSize*gridSize) || board[(playerInput - '1') / gridSize][(playerInput - '1') % gridSize] != playerInput) {
        // Ask for different input
        cout << "\n(Enter number: 1 - " << (gridSize*gridSize) << ")";
        askForInput(player);

        cin.clear();
        cin.ignore(10000, '\n');
    } 
    return playerInput;
}

// UPDATE BOARD
void updateBoard(char playerInput, char board[gridSize][gridSize], int player) {

    // Check who is playing now
    char updateElement;
    char enemyElement;

    if (player == 1) {
        updateElement = 'X';
        enemyElement = 'O';
    } else {
        updateElement = 'O';
        enemyElement = 'X';
    }

    // Check the board
    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {
            // Check if element is the same as input or if is already occupied
            if (board[row][col] == playerInput && board[row][col] != enemyElement) {
                board[row][col] = updateElement; // Add "X/O" instead of entered number
            }
        }
    }
}

// PRINT UPDATED BOARD
void printUpdatedBoard(char board[gridSize][gridSize]) {

    cout << CLEAR;

    // Print frame
    cout << DIM << "╭——— " << RESET << "TicTacToe" << DIM << " ———┬— " << RESET << "Mode" << DIM << " ——╮\n";
    cout <<        "│                 │         │\n" << RESET;

    // Only prints the updated board, nothing else
    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {

            // Print grid columns
            if (row == 0 && col == (gridSize - 1)) {
                // Print correct color
                if (board[row][col] == 'X') {
                    cout << cX << board[row][col] << RESET;
                    cout << DIM << "    │   " << RESET << INVERT << "1v1" << RESET << DIM << "   │" << RESET;
                } else if (board[row][col] == 'O') {
                    cout << cO << board[row][col] << RESET;
                    cout << DIM << "    │   " << RESET << INVERT << "1v1" << RESET << DIM << "   │" << RESET;
                } else {
                    cout << DIM << board[row][col] << RESET;
                    cout << DIM << "    │   " << RESET << INVERT << "1v1" << RESET << DIM << "   │" << RESET;
                }
            } else if (col == 0) {
                // Print correct color
                if (board[row][col] == 'X') {
                    cout << DIM << "│    " << RESET;
                    cout << cX << board[row][col] << RESET;
                    cout << " | ";
                } else if (board[row][col] == 'O') {
                    cout << DIM << "│    " << RESET;
                    cout << cO << board[row][col] << RESET;
                    cout << " | ";
                } else {
                    cout << DIM << "│    " << RESET;
                    cout << DIM << board[row][col] << RESET;
                    cout << " | ";
                }
            } else if (col == (gridSize - 1)) {
                // Print correct color
                if (board[row][col] == 'X') {
                    cout << cX << board[row][col] << RESET;
                    cout << DIM << "    │         │" << RESET;
                } else if (board[row][col] == 'O') {
                    cout << cO << board[row][col] << RESET;
                    cout << DIM << "    │         │" << RESET;
                } else {
                    cout << DIM << board[row][col] << RESET;
                    cout << DIM << "    │         │" << RESET;
                }
            } else {
                // Print correct color
                if (board[row][col] == 'X') {
                    cout << cX << board[row][col] << RESET;
                    cout << " | ";
                } else if (board[row][col] == 'O') {
                    cout << cO << board[row][col] << RESET;
                    cout << " | ";
                } else {
                    cout << DIM << board[row][col] << RESET;
                    cout << " | ";
                }
            }
        }

        // Print grid rows
        if (row == (gridSize - 1)) {
            continue;
        } else {
            cout << DIM << "\n│" << RESET << "   ---┼---┼---   " << DIM << "│         │\n" << RESET;
        }
    }

    // Print frame
    cout << DIM << "\n│                 │         │";
    cout <<        "\n╰—————————————————┴—————————╯\n" << RESET;
}

// CHECK IF PLAYER WON
bool checkWinState(char board[gridSize][gridSize], int player) {

    // Check who is playing now
    char playerSymbol;

    if (player == 1) {
        playerSymbol = 'X';
    } else {
        playerSymbol = 'O';
    }

    int elementsFound;

    // Find winner OR end game
    // Based on rows
    for (int col = 0; col < gridSize; col++) {
        elementsFound = 0;
        for (int row = 0; row < gridSize; row++) {
            if (board[row][col] == playerSymbol) {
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
        for (int col = 0; col < gridSize; col++) {
            if (board[row][col] == playerSymbol) {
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
        if (board[row][row] == playerSymbol) {
            elementsFound++;

            if (elementsFound == 3) {
                return true;
            }
        }
    }

    // Based on the other diagonal
    elementsFound = 0;
    for (int row = 0, col = 2; row <= 2; row++, col--) {
        if (board[row][col] == playerSymbol) {
            elementsFound++;
        
            if (elementsFound == 3) {
                return true;
            }
        }
    }
    return false;
}

// CHECK FOR A TIE
void checkTieState(int moves, bool& playing) {
    // Check moves for tie
    if (moves >= 9) {
        cout << DIM << "\n├ " << RESET << "It's a tie!";
        playing = false;
    }
}

// MAKING A MOVE (1 player's move at a time)
void makeMove(int player, char playerSymbol, int& moves, char board[gridSize][gridSize], bool& playing) {
    
    askForInput(player); // Ask player for input
    char playerInput = getPlayerInput(player, board, moves); // Get input from player
    moves++;

    updateBoard(playerInput, board, player); // Update the board
    printUpdatedBoard(board);

    bool gameState = checkWinState(board, player); // Check if player won or if the game should continue
    string symbol;

    bool win = true;
    if (gameState == win) {
        if (playerSymbol == 'X') {
            symbol = cX + "X" + RESET;
        } else {
            symbol = cO + "O" + RESET;
        }

        cout << DIM << "\n├ " << RESET << "Player " << symbol << " won!";
        playing = false;
    }
}

// Ask for another round
bool askToPlayAgain() {
    char answer;
    bool playAgain;

    cout << DIM << "\n│";
    cout << "\n└ " << RESET << "Play again? (y/n): ";
    if (!(cin >> answer) || answer == 'Y' || answer == 'y') {
        playAgain = true;
    } else {
        playAgain = false;
    }

    return playAgain;
}

// WHOLE ROUND
void playRound(int moves, char board[gridSize][gridSize]) {

    // Variables
    int player;
    bool playing = true;
    char playerSymbol;

    // Code below contains everything needed for one round
    while (true) {
        player = 0;

        // X
        player = 1;
        playerSymbol = 'X';
        makeMove(player, playerSymbol, moves, board, playing);

        if (playing == false) {
            break;
        }

        // ----------------------------------------------------------- //

        checkTieState(moves, playing); // Check if the game is a tie

        if (playing == false) {
            break;
        }

        // ----------------------------------------------------------- //

        // O
        player = 2;
        playerSymbol = 'O';
        makeMove(player, playerSymbol, moves, board, playing);

        if (playing == false) {
            break;
        }
    }

    // Ask for another round
    if (askToPlayAgain() == true) {
        moves = 0; // Reset moves
        createInitialBoard(board); // Reset board
        playRound(moves, board);
    }
}

// MAIN
int main() {
    SetConsoleOutputCP(65001); // For that sick-ass grid in console
    cout << WINDOW_NAME;

    // Board & game info
    char board[gridSize][gridSize];
    int moves = 0;

    // Create and print initial board (+ send info about the board)
    createInitialBoard(board);

    // Play round
    playRound(moves, board);

    return 0;
}