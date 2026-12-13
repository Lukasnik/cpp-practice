#include <iostream>
#include <string>
#include <cstdlib>
#include <random>
#include <chrono> // For timing 

using namespace std;

// GENERATE RANDOM NUMBER
int generateRandomNumber(int minNumber, int maxNumber) {

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(minNumber, maxNumber);

    int randomNumber = dist(gen);
    return randomNumber;
}

// GET VALID GUESS FROM USER
int getValidGuess(int guessCount, int minNumber, int maxNumber) {

    int isNumber;

    cout << "[" << guessCount << "] Hádejte: ";
    
    while (!(cin >> isNumber) || cin.peek() != '\n' || isNumber > maxNumber || isNumber < minNumber) {
        cout << "[!] Zadejte, prosím, celé číslo od " << minNumber << " do " << maxNumber << "!\n" << endl;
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
            cout << "[>] Špatně! Hádané číslo je větší než " << guessedNumber << ".\n\n";
        } else { 
            cout << "[<] Špatně! Hádané číslo je menší než " << guessedNumber << ".\n\n"; 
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
    cout << "\n[/] Myslím si číslo od " << minNumber << " do " << maxNumber << "... (" << randomNumber << ")" << endl;
    cout << "-------------------------------------\n";

    while (!isRight) {
        // Check if user entered whole number in correct interval, then save this number into variable
        guessedNumber = getValidGuess(guessCount, minNumber, maxNumber);

        isRight = (guessedNumber == randomNumber);
        isGreater = (guessedNumber > randomNumber);
        guessCount++;

        // Print hint (higher/lower) if user inputs wrong number
        printHint(isRight, isGreater, guessedNumber);
    }
}

// MAIN
int main() {
    system("chcp 65001 > nul");  // UTF-8 Terminal Coding

    // Generates random number
    int minNumber = 1, maxNumber = 100;
    int randomNumber = generateRandomNumber(minNumber, maxNumber);

    // Game starts here
    playRound(minNumber, maxNumber, randomNumber);

    // Outro & Continue
    char continueGame;

    cout << "[=] Správně! Myslel jsem si " << randomNumber << "!" << endl;
    cout << "-------------------------------------\n\n";
    cout << "[/] Chcete pokračovat?\n[/] ANO (y), NE (n): ";
    cin >> continueGame;

    return 0;
}