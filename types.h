#pragma once

#include <string>
#include <queue>

const int genresCount = 5;
const int bookPerGenre = 10;

//Represents a book in the library catalog with its attributes.
struct Book {
    std::string title, author;
    int isbn;
    bool isBorrowed;

    std::queue<int> waitingList; //queue for borrowing currently unavailable book.
};

//Represents users who borrow and return books with a limit of 3 books per user.
struct User {
    int id;
    int borrowed[3];
    int count;
};

//fixed array of genre names.
inline const std::string genreNames[genresCount] = {
    "Romance",
    "Horror",
    "Mystery",
    "Science Fiction",
    "Fantasy"
};