#include <iostream>
#include <string>
#include <cstdlib>
#include <random>

using namespace std;

// Random Number Generator
random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> dist(1, 100);

int randomNumber = dist(gen); // Random Number from 1 to 100

// Main Function
int main() {
    system("chcp 65001 > nul");  // UTF-8 Terminal Coding

    // Intro
    cout << "\n[/] Myslím si číslo od 1 do 100..." << endl;
    cout << "-------------------------------------\n";

    // Guessing
    int guessedNumber = 0;
    bool isRight = false;
    bool isGreater;
    int guessCount = 1;

    while (!isRight) {
        cout << "[" + to_string(guessCount) + "] Hádejte: ";
        cin >> guessedNumber;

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

    cout << "[=] Správně! Myslel jsem si " + to_string(randomNumber) + "!\n" << endl;
    return 0;
}