/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

#define MIN_GENERATIONS 1
#define MAX_GENERATIONS 1000

/* Remplit la grille au hasard (environ une cellule sur quatre vivante). */
static void randomFill(Cell **grid)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].status = (rand() % 4 == 0) ? ALIVE : DEAD;
        }
    }
}

/* Copie le contenu de src dans dst (grilles déjà allouées). */
static void copyGrid(Cell **dst, Cell **src)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

/*
 * Enchaîne jusqu'à count générations en affichant chacune.
 * S'arrête plus tôt si la population s'éteint ou si la grille ne change plus.
 */
static void runGenerations(Cell **grid, int *generation, int count)
{
    Cell **previous = createEmptyGrid();

    for (int k = 0; k < count; k++) {
        copyGrid(previous, grid);
        nextGeneration(grid);
        (*generation)++;
        printGrid(grid, *generation);

        if (countAliveCells(grid) == 0) {
            printf("Population éteinte à la génération %d.\n", *generation);
            break;
        }
        if (gridsAreEqual(previous, grid)) {
            printf("Population stable depuis la génération %d.\n", *generation - 1);
            break;
        }
    }

    freeGrid(previous);
}

static int askGenerationCount(void)
{
    int n = askInt("Nombre de générations (1 à 1000) : ");
    while (n < MIN_GENERATIONS || n > MAX_GENERATIONS) {
        printf("Le nombre doit être compris entre %d et %d.\n",
               MIN_GENERATIONS, MAX_GENERATIONS);
        n = askInt("Nombre de générations (1 à 1000) : ");
    }
    return n;
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createEmptyGrid();
    randomFill(grid);
    int generation = 0;
    printGrid(grid, generation);

    int choice;
    do {
        printMenu();
        choice = askInt("Votre choix : ");
        switch (choice) {
        case 1:
            runGenerations(grid, &generation, 1);
            break;
        case 2:
            runGenerations(grid, &generation, askGenerationCount());
            break;
        case 0:
            printf("Au revoir !\n");
            break;
        default:
            printf("Choix inconnu.\n");
        }
    } while (choice != 0);

    freeGrid(grid);
    return EXIT_SUCCESS;
}
