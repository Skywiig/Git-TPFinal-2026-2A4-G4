#ifndef GRID_H
#define GRID_H

#define GRID_SIZE 20

typedef enum {
    DEAD = 0,
    ALIVE = 1
} Status;

typedef struct {
    Status status;
} Cell;

/* Alloue une grille GRID_SIZE x GRID_SIZE dont toutes les cellules sont mortes. */
Cell **createEmptyGrid(void);

/* Libère une grille allouée par createEmptyGrid(). */
void freeGrid(Cell **grid);

/* Renvoie le nombre de cellules vivantes de la grille. */
int countAliveCells(Cell **grid);

/* Renvoie 1 si les deux grilles sont identiques, 0 sinon. */
int gridsAreEqual(Cell **a, Cell **b);

#endif
