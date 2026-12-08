#include "catalog.h"
#include <iostream>
#include <iomanip>
#include <string>

void displayCatalog(Book catalog[genresCount][bookPerGenre]){
    //for the display spaces formating.
    const int lineWidth = 86;
    const int titleW = 26, authorW = 24, isbnW = 12, statusW = 11;
    for(int i = 0; i < genresCount; i++){
        int inner = lineWidth - 2;
        int space = inner - genreNames[i].length();
        int left = space / 2;
        int right = space - left;
        
        std::cout << std::string(lineWidth, '=') << "\n";
        std::cout << "|" << std::string(left, ' ') << genreNames[i] << std::string(right, ' ') << "|\n";
        std::cout << std::string(lineWidth, '=') << "\n";

        std::cout << std::left
            << "| " << std::setw(titleW)  << "Title"
            << " | " << std::setw(authorW) << "Author"
            << " | " << std::setw(isbnW)   << "ISBN"
            << " | " << std::setw(statusW) << "Status" << " |\n";
        std::cout << std::string(lineWidth, '-') << "\n";
        for(int j = 0; j < bookPerGenre; j++){
            if (catalog[i][j].title.empty()) continue;
            std::cout << std::left
                << "| " << std::setw(titleW)  << catalog[i][j].title
                << " | " << std::setw(authorW) << catalog[i][j].author
                << " | " << std::setw(isbnW)   << catalog[i][j].isbn
                << " | " << std::setw(statusW) << (catalog[i][j].isBorrowed ? "[BORROWED]" : "[AVAILABLE]")
                << " |\n";
        }
        std::cout << std::string(lineWidth, '-') << "\n\n";
    }
}

//for accessing the book using ISBN when users checks out or returns them.
Book* findBook(Book catalog[genresCount][bookPerGenre], int isbn){
    if(isbn == 0) return nullptr;
    for (int i = 0; i < genresCount; i++){
        for (int j = 0; j < bookPerGenre; j++){
            if (catalog[i][j].isbn == isbn) {
                return &catalog[i][j];
            }
        }
    }
    return nullptr;
}

void sampleBook(Book catalog[genresCount][bookPerGenre]){
    catalog[0][0] = {"The Notebook", "Nicholas Sparks", 1001, false};
    catalog[0][1] = {"It Ends with Us", "Colleen Hoover", 1002, false};
    catalog[0][2] = {"Me Before You", "Jojo Moyes", 1003, false};
    catalog[0][3] = {"The Fault in Our Stars", "John Green", 1004, false};
    catalog[0][4] = {"After", "Anna Todd", 1005, false};

    catalog[1][0] = {"Dracula", "Bram Stoker", 2001, false};
    catalog[1][1] = {"Frankenstein", "Mary Shelley", 2002, false};
    catalog[1][2] = {"Carrie", "Stephen King", 2003, false};
    catalog[1][3] = {"It", "Stephen King", 2004, false};
    catalog[1][4] = {"Coraline", "Neil Gaiman", 2005, false};

    catalog[2][0] = {"Inferno", "Dan Brown", 3001, false};
    catalog[2][1] = {"The Reversal", "Michael Connelly", 3002, false};
    catalog[2][2] = {"In The Woods", "Tana French", 3003, false};
    catalog[2][3] = {"Magpie Murders", "Anthony Horowits", 3004, false};
    catalog[2][4] = {"The Cuckoo's Calling", "Robert Galbraith", 3005, false};

    catalog[3][0] = {"Solaris", "Stanislaw Lem", 4001, false};
    catalog[3][1] = {"2001", "Arthur C. Clarke", 4002, false};
    catalog[3][2] = {"Wool", "Hugh Howey", 4003, false};
    catalog[3][3] = {"Leviathan", "Scott Westerfeld", 4004, false};
    catalog[3][4] = {"Robot", "Adam Wisniewski Snerg", 4005, false};

    catalog[4][0] = {"Eragon", "Christopher Paolini", 5001, false};
    catalog[4][1] = {"Stardust", "Neil Gaiman", 5002, false};
    catalog[4][2] = {"Uprooted", "Naomi Novik", 5003, false};
    catalog[4][3] = {"Legendbord", "Tracy Deonn", 5004, false};
    catalog[4][4] = {"Graceling", "Kristin Cashore", 5005, false};
}