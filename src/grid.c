/*
 * Game of Life — gestion de la grille
 */

#include <stdio.h>
#include <stdlib.h>
#include "grid.h"

Cell **createEmptyGrid(void)
{
    Cell **grid = malloc(GRID_SIZE * sizeof(Cell *));
    if (grid == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = malloc(GRID_SIZE * sizeof(Cell));
        if (grid[i] == NULL) {
            fprintf(stderr, "Erreur d'allocation mémoire\n");
            exit(EXIT_FAILURE);
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].status = DEAD;
        }
    }
    return grid;
}

void freeGrid(Cell **grid)
{
    if (grid == NULL) {
        return;
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        free(grid[i]);
    }
    free(grid);
}

int countAliveCells(Cell **grid)
{
    int count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].status == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

int gridsAreEqual(Cell **a, Cell **b)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (a[i][j].status != b[i][j].status) {
                return 0;
            }
        }
    }
    return 1;
}
