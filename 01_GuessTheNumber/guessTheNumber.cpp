#include <iostream>
#include <string>
#include <cstdlib> // Letters like 'ě, š, č, ř...'
#include <random> // Random numbers
#include <chrono> // Time

using namespace std;

// Terminal User Interface
const string WINDOW_NAME = "\033]0;Guess the Number!\007"; // Changes the name of terminal window
const string RESET = "\033[0m"; // Reset to default color
const string CLEAR = "\033[2J\033[3J\033[H"; // Remove all text and return to top left corner
const string BOLD = "\033[1m";
const string FRAME_C = "\033[90m"; // Somewhat grey
const string WRONG_C = "\033[38;2;255;102;102m"; // Red-ish
const string CORRECT_C = "\033[38;2;102;255;102m"; // Green-ish

// SET TERMINAL WINDOW NAME
void setTerminalName() {
    cout << WINDOW_NAME;
}

// GENERATE RANDOM NUMBER
int generateRandomNumber(int minNumber, int maxNumber) {

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(minNumber, maxNumber);

    int randomNumber = dist(gen);
    return randomNumber;
}

// CONVERTS SECONDS INTO BETTER FORMAT: '144' -> '2 min 24 s'
string convertSeconds(int seconds) {
    
    int elapsedSec;
    int elapsedMin;
    string elapsedText;

    if (seconds >= 60) {
        elapsedMin = (seconds / 60);
        elapsedSec = (seconds % 60);
        elapsedText = to_string(elapsedMin) + " min " + to_string(elapsedSec) + " s";
    } else {
        elapsedText = to_string(seconds) + " s";
    }
    return elapsedText;
}

// GET VALID GUESS FROM PLAYER
int getValidGuess(int guessCount, int minNumber, int maxNumber) {

    int isNumber;

    cout << " [" << BOLD << guessCount << RESET << "] Guess: ";
    
    while (!(cin >> isNumber) || cin.peek() != '\n' || isNumber > maxNumber || isNumber < minNumber) {
        cout << " [" << WRONG_C << "!" << RESET << "] Enter a whole number!\n" << endl;
        cout << " [" << BOLD << guessCount << RESET << "] Guess: ";

        cin.clear();
        cin.ignore(10000, '\n');
    }
    return isNumber;
}

// PRINT HINT AFTER WRONG ANSWER
void printHint(int isRight, int isGreater, int guessedNumber) {

    if (!isRight) {
        // IF Guessed Number < Random Number
        if (!isGreater) {
            cout << " [" << WRONG_C << ">" << RESET << "] Wrong, higher than " << guessedNumber << ".\n\n";
        } else { 
            cout << " [" << WRONG_C << "<" << RESET << "] Wrong, lower than " << guessedNumber << ".\n\n";
        }
    }
}

// PLAY ROUND
void playRound(int minNumber, int maxNumber, int randomNumber) {

    // Guessing
    int guessedNumber = 0;
    bool isRight = false;
    bool isGreater;
    int guessCount = 1;

    // ╭ — ╮
    // │   │
    // ╰ — ╯

    // Intro
    cout << CLEAR;
    cout << FRAME_C <<   "╭———————————————————————————————————╮" << RESET;
    cout << FRAME_C << "\n│" << RESET << BOLD << " Guess the Number!" << RESET << "       (" << minNumber << " - " << maxNumber << ") " << FRAME_C <<"│" << RESET << endl;
    cout << FRAME_C <<   "╰———————————————————————————————————╯\n" << RESET;
    cout << FRAME_C <<   "╭———————————————————————————————————╮\n\n" << RESET;

    // Timer STARTS here
    auto startTimer = chrono::steady_clock::now();

    while (!isRight) {
        // Check if player entered whole number in correct interval, then save this number into variable
        guessedNumber = getValidGuess(guessCount, minNumber, maxNumber);

        isRight = (guessedNumber == randomNumber);
        isGreater = (guessedNumber > randomNumber);
        guessCount++;

        // Print hint (higher/lower) if player inputs wrong number
        printHint(isRight, isGreater, guessedNumber);
    }

    // Timer ENDS here
    auto endTimer = chrono::steady_clock::now();
    double seconds = (chrono::duration<double>(endTimer - startTimer)).count();

    // Convert seconds into minutes if needed
    string elapsedText = convertSeconds(seconds);

    // Outro
    cout << " [" << CORRECT_C << "=" << RESET << "] Correct! The number was " << randomNumber << "!" << endl;
    cout << " [T] Time: " << elapsedText << "\n\n";
    cout << FRAME_C << "╰———————————————————————————————————╯\n\n" << RESET;
}

// CONTINUE GAME WITH NEXT ROUND
void askNextRound(int minNumber, int maxNumber) {

    // Ask player if he wants to continue into next round
    cout << " [P] Play again? (y/n): ";

    // Get decision (y/n)
    char continueDecision;
    cin >> continueDecision;
    cin.clear();
    cin.ignore(10000, '\n');

    if (continueDecision == 'y' || continueDecision == 'Y') {
        // Generate another random number
        int randomNumber2 = generateRandomNumber(minNumber, maxNumber);
        playRound(minNumber, maxNumber, randomNumber2);
        askNextRound(minNumber, maxNumber); // Makes infinite rounds possible, otherwise the game would end after 2. round
    } else if (continueDecision == 'n' || continueDecision == 'N') {
        cout << "\n [*] Thank you for playing!" << endl;
    } else {
        cout << "\n";
        askNextRound(minNumber, maxNumber);
    }
}

// MAIN
int main() {
    // Terminal
    system("chcp 65001 > nul");  // UTF-8 Terminal Coding
    setTerminalName();

    // Generates random number
    int minNumber = 1, maxNumber = 100;
    int randomNumber = generateRandomNumber(minNumber, maxNumber);

    // Round starts here
    playRound(minNumber, maxNumber, randomNumber);

    // Ask player if he wishes to continue playing
    askNextRound(minNumber, maxNumber);
    
    return 0;
}