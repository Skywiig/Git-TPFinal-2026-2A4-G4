#ifndef DISPLAY_H
#define DISPLAY_H

#include "grid.h"

#define SYMBOL_ALIVE 'X'
#define SYMBOL_DEAD  '.'

/* Affiche le numéro de génération, la grille puis la population. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

#endif
