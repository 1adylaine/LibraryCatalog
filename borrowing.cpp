#include "borrowing.h"
#include "catalog.h"
#include "input.h"
#include <iostream>

//find the user and access them by returning their index position or -1 for not existing users.
int findUser(const std::vector<User>& user, int id){
    for(int i = 0; i < user.size(); i++){
        if(id == user[i].id){
            return i;
        }
    }
    return -1;
}

//records the barrowed book to the user. Use for checkout and reused again in queque process.
void addBarrowed(User& user, int isbn){
    user.borrowed[user.count] = isbn;
    user.count++;
}

void checkOutBook(Book catalog[genresCount][bookPerGenre], std::vector<User>& user){
    int userId = getInt("Enter user ID to borrow a book: ");
    int userIndex = findUser(user, userId);

    //adds the user to the users vector if new.
    if (userIndex == -1) {
        user.push_back({userId, {0, 0, 0}, 0});
        userIndex = user.size() - 1;
    }

    bool tryAgain;
    do {
        if(user[userIndex].count >= 3){ // 3 IS MORETHAN ENOUGH
            std::cout << "Limit reached. Return a book first.\n";
            return;
        }
        
        int isbn = getInt("\nEnter ISBN of book to check out: ");
        Book* book = findBook(catalog, isbn);

        if(book == nullptr){
            std::cout << "Book not found.\n\n";
            return;
        }

        for(int i = 0; i < user[userIndex].count; i++){
            if(book->isbn == user[userIndex].borrowed[i]){
                std::cout << "You already have this book.\n";
                return;
            }
        }
        
        if(book->isBorrowed){ //uses queque and lines up user to borrow the book next if its currently unavailable.
            std::cout << "Book is already borrowed.\n\n";
         // checking if willing to wait habang nasa iba pa
            bool waitList = getYesNo("Would you like to join the waiting list? [Y/N]: ");

            if(waitList){ 
                book->waitingList.push(userId);
                std::cout << "Added to waiting list.\n";
                std::cout << "--- Queue number: " << book->waitingList.size() << " ---\n\n"; //if yes the user is added to the queque and prints their queque number.
            }
        }
        else { //Book is added to the array of books a user can borrow.
            book->isBorrowed = true;
            addBarrowed(user[userIndex], isbn);
            std::cout << "Book checked out successfully.\n\n";
        }

        if(user[userIndex].count < 3){
            tryAgain = getYesNo("Borrow another book? [Y/N]: ");
        }

    }while(tryAgain);
}

void returnBook(Book catalog[genresCount][bookPerGenre], std::vector<User>& user){
    int userId = getInt("Enter user ID to return a book: ");
    int userIndex = findUser(user, userId);

    if(userIndex == -1){
        std::cout << "User not found.\n";
        return;
    }

    //return to main menu if a user with no borrowed books try the return option.
    if(user[userIndex].count == 0){
        std::cout << "No book to return.\n";
        return;
    }

    std::cout << "Borrowed Books ISBN code: \n";
    //displays the list of borrowed books of the user.
    for(int i = 0; i < user[userIndex].count; i++){
        std::cout << i + 1 << ". " << user[userIndex].borrowed[i] << std::endl;
    }

    bool tryAgain;
    do {
        int isbn = getInt("\nEnter the ISBN of book you want to return: ");

        Book* book = findBook(catalog, isbn);

        //ask the user to try again if they input invalid book ISBN.
        if(book == nullptr){
            std::cout << "Book not found.\n\n";
            tryAgain = getYesNo("Do you want to try again? [Y/N]: ");
            continue;
        }

        //remove the return book from the users array of borrowed book by shifting their position.
        for(int i = 0; i < user[userIndex].count; i++){
            if(user[userIndex].borrowed[i] == isbn){
                for(int j = i; j < user[userIndex].count - 1; j++){
                    user[userIndex].borrowed[j] = user[userIndex].borrowed[j + 1];
                }
                user[userIndex].borrowed[user[userIndex].count - 1] = 0;
                user[userIndex].count--;

                //checks if the book have a waiting list to give the book to that next person using the FIFO function.
                if(!book->waitingList.empty()){
                    int nextUser = book->waitingList.front();
                    int userIndex = findUser(user, nextUser);

                    //returns to main menu if the waited list user already reach the maximum in borrowing book.
                    if(user[userIndex].count >= 3){ 
                        return;
                    }

                    book->waitingList.pop(); //removes the first one in from the waitlist.

                    std::cout << "Book returned.\n\n";
                    std::cout << "Book passed to the next person on the waiting list: " << nextUser << std::endl;
                    addBarrowed(user[userIndex], isbn);
                    return;
                }
                else {
                    book->isBorrowed = false;
                    std::cout << "Book returned.\n\n";
                    //ask the user if they want to return a book again while they still have remaining borrowed book.
                    if(user[userIndex].count != 0){
                        std::cout << user[userIndex].count;
                        tryAgain = getYesNo(" remaining barrowed book. Do you want to return another book? [Y/N]: ");
                    }
                    else {
                        return;
                    }
                }
            }
            else {
                std::cout << "Book is not borrowed.\n\n";
            }
        }
    }while(tryAgain);
    
    return;
}