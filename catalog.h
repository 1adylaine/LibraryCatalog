#pragma once
#include "types.h"

void displayCatalog(Book catalog[genresCount][bookPerGenre]);
Book* findBook(Book catalog[genresCount][bookPerGenre], int isbn);
void sampleBook(Book catalog[genresCount][bookPerGenre]);