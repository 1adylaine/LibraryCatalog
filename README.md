A console program in C++ that manages a small library catalog. Books are stored in a 2D array organized by genre, and users can check out and return books.
 
## Features
 
- Browse the catalog by genre (5 genres, up to 10 books each)
- Check out books by ISBN (maximum of 3 books per user)
- Return books by ISBN
- Waiting list (queue) for books that are already borrowed; a returned book goes to the next person in line
- New users are registered automatically the first time they borrow
- Input validation for numbers and Y/N prompts
 
## Project Structure
 
| File | Purpose |
|---|---|
| `types.h` | Constants and the `Book` and `User` structs |
| `input.h` / `input.cpp` | Input helpers (`getInt`, `getYesNo`, `clearScreen`) |
| `catalog.h` / `catalog.cpp` | Sample books, catalog display, book lookup |
| `borrowing.h` / `borrowing.cpp` | Users, checking out, returning, waiting list |
| `main.cpp` | Menu and program loop |
 
## Build and Run
 
```
g++ main.cpp input.cpp catalog.cpp borrowing.cpp -o main
./main
```
 
On Windows, run `main.exe` instead of `./main`.
 
## How to Use
 
1. Choose an option from the menu: view the catalog, check out a book, or return a book.
2. Enter your user ID (any number). A new ID is registered automatically.
3. Enter the ISBN of the book. ISBNs are shown in the catalog.
 
## Notes
 
- Data is not saved. Everything resets when the program closes.
- The sample books are hard coded in `catalog.cpp`.
