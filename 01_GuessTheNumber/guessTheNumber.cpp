#include <iostream>
#include <string>
#include <cstdlib>
#include <random>

using namespace std;

// Random Number Generator
int minNumber = 1, maxNumber = 100;
random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> dist(minNumber, maxNumber);

int randomNumber = dist(gen); // Random Number from 1 to 100

// Main function
int main() {
    system("chcp 65001 > nul");  // UTF-8 Terminal Coding

    // Intro
    cout << "\n[/] Myslím si číslo od " + to_string(minNumber) + " do " + to_string(maxNumber) + "... (" + to_string(randomNumber) + ")" << endl;
    cout << "-------------------------------------\n";

    // Guessing
    int guessedNumber = 0;
    bool isRight = false;
    bool isGreater;
    int guessCount = 1;
    int isNumber;

    while (!isRight) {
        cout << "[" + to_string(guessCount) + "] Hádejte: ";
        
        // Check if user inputs whole number and if the input is in correct interval
        while (!(cin >> isNumber) || cin.peek() != '\n' || isNumber > maxNumber || isNumber < minNumber) {
            cout << "[!] Zadejte, prosím, celé číslo od " + to_string(minNumber) + " do " + to_string(maxNumber) + "!\n" << endl;
            cout << "[" + to_string(guessCount) + "] Hádejte: ";

            cin.clear();
            cin.ignore(10000, '\n');
        }

        guessedNumber = isNumber;
        isRight = (guessedNumber == randomNumber);
        isGreater = (guessedNumber > randomNumber);
        guessCount++;

        // If false
        if (!isRight) {
            // Guessed Number < Random Number
            if (!isGreater) {
                cout << "[>] Špatně! Hádané číslo je větší než " + to_string(guessedNumber) + ".\n\n";
            } else { 
                cout << "[<] Špatně! Hádané číslo je menší než " + to_string(guessedNumber) + ".\n\n"; 
            }
        }

        // Debug
        /*
        cout << "RN: " + to_string(randomNumber) << endl;    // Random Number
        cout << "GN: " + to_string(guessedNumber) << endl;   // Guessed Number
        cout << "IR: " + to_string(isRight) + "\n" << endl;  // isRight?
        */
    }

    // Outro & Continue
    char continueGame;

    cout << "[=] Správně! Myslel jsem si " + to_string(randomNumber) + "!" << endl;
    cout << "-------------------------------------\n\n";
    cout << "[/] Chcete pokračovat?\n[/] ANO (y), NE (n): ";
    cin >> continueGame;

    return 0;
}