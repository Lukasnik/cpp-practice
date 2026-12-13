#include <iostream>
#include <string>
#include <cstdlib> // Letters like 'ě, š, č, ř...'
#include <random> // Random numbers
#include <chrono> // Time
#include <iomanip> // Decimal precision

using namespace std;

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

    cout << "[" << guessCount << "] Hádejte: ";
    
    while (!(cin >> isNumber) || cin.peek() != '\n' || isNumber > maxNumber || isNumber < minNumber) {
        cout << "[!] Zadejte celé číslo od " << minNumber << " do " << maxNumber << "!\n" << endl;
        cout << "[" << guessCount << "] Hádejte: ";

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
            cout << "[>] Špatně, hádané číslo je větší než " << guessedNumber << ".\n\n";
        } else { 
            cout << "[<] Špatně, hádané číslo je menší než " << guessedNumber << ".\n\n"; 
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

    // Intro
    cout << "\n[/] Myslím si číslo od " << minNumber << " do " << maxNumber << "..." << endl; //<< "... (" << randomNumber << ")" << endl;
    cout << "-------------------------------------\n";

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
    cout << "[=] Správně! Myslel jsem si " << randomNumber << "!" << endl;
    cout << "[=] Čas: " << elapsedText << endl;
    cout << "-------------------------------------\n\n";
}

// CONTINUE GAME WITH NEXT ROUND
void askNextRound(int minNumber, int maxNumber, int randomNumber) {

    // Ask player if he wants to continue into next round
    cout << "[P] Chcete pokračovat?" << endl;
    cout << "[P] ANO (y), NE (n): ";

    // Get decision (y/n)
    char continueDecision;
    cin >> continueDecision;
    cin.clear();
    cin.ignore(10000, '\n');

    if (continueDecision == 'y' || continueDecision == 'Y') {
        // Generate another random number
        int randomNumber2 = generateRandomNumber(minNumber, maxNumber);
        playRound(minNumber, maxNumber, randomNumber2);
        askNextRound(minNumber, maxNumber, randomNumber2); // Makes infinite rounds possible, otherwise the game would end after 2. round
    } else if (continueDecision == 'n' || continueDecision == 'N') {
        cout << "\n[*] Děkuji za zahrání hry! Konec.";
    } else {
        cout << "\n";
        askNextRound(minNumber, maxNumber, randomNumber);
    }
}

// MAIN
int main() {
    system("chcp 65001 > nul");  // UTF-8 Terminal Coding

    // Generates random number
    int minNumber = 1, maxNumber = 100;
    int randomNumber = generateRandomNumber(minNumber, maxNumber);

    // Round starts here
    playRound(minNumber, maxNumber, randomNumber);

    // Ask player if he wishes to continue playing
    askNextRound(minNumber, maxNumber, randomNumber);
    
    return 0;
}