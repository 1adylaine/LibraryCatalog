#include "input.h"
#include <iostream>

int getInt(const std::string& prompt) {
    int num;
    //ask the user for integer input until it is valid.
    while (true) {
        std::cout << prompt;
        if (std::cin >> num) {
            std::cin.ignore(1000, '\n');
            return num;
        }
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid Input! Try again.\n\n";
    }
}

bool getYesNo(const std::string& prompt){
    char answer;
    while(true){
        std::cout << prompt;
        std::cin >> answer;
        if(answer == 'Y' || answer == 'y'){
            return true;
        }
        else if(answer == 'N' || answer == 'n'){
            return false;
        }
        std::cin.clear();
        std::cin.ignore(100, '\n');
        std::cout << "Invalid input! Try again.\n";
    }
}

void clearScreen(){
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}