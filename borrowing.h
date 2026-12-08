#pragma once
#include "types.h"
#include <vector>

int findUser(const std::vector<User>& user, int id);
void addBarrowed(User& user, int isbn);
void checkOutBook(Book catalog[genresCount][bookPerGenre], std::vector<User>& user);
void returnBook(Book catalog[genresCount][bookPerGenre], std::vector<User>& user);