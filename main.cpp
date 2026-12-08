#include "types.h"
#include "input.h"
#include "catalog.h"
#include "borrowing.h"
#include <iostream>

void displayMenu();

int main(){
    Book catalog[genresCount][bookPerGenre] = {};
    std::vector<User> users;

    sampleBook(catalog);
    int choice;
    do {
        displayMenu();
        choice = getInt("Enter choice: ");
        std::cout << std::endl;
        switch (choice) {
            case 1:
                clearScreen();
                displayCatalog(catalog);
                break;
            case 2:
                clearScreen();
                displayCatalog(catalog);
                checkOutBook(catalog, users);
                break;
            case 3:
                clearScreen();
                returnBook(catalog, users);
                break;
            case 0:
                std::cout << "Exiting program...\n";
                break;
            default:
                std::cout << "Invalid choice. Range 0 - 3 only. Try again.\n";
                break;
        }

    } while (choice != 0);
}

void displayMenu(){
    std::cout << "\n===== LIBRARY CATALOG =====\n";
    std::cout << " [1] View catalog\n";
    std::cout << " [2] Check out book\n";
    std::cout << " [3] Return book\n";
    std::cout << " [0] Exit\n";
}