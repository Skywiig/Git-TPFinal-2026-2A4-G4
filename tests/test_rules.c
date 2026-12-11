/*
 * Tests des règles du jeu — lancés avec `make test` (et par la CI GitHub).
 */

#include <stdio.h>
#include <stdlib.h>
#include "../src/grid.h"
#include "../src/rules.h"

static int failures = 0;

#define CHECK(condition, message)                         \
    do {                                                  \
        if (condition) {                                  \
            printf("  OK    %s\n", message);              \
        } else {                                          \
            printf("  ECHEC %s\n", message);              \
            failures++;                                   \
        }                                                 \
    } while (0)

/* Clignotant horizontal centré en (5, 5) :  . . .  /  X X X  /  . . . */
static Cell **createBlinker(void)
{
    Cell **grid = createEmptyGrid();
    grid[5][4].status = ALIVE;
    grid[5][5].status = ALIVE;
    grid[5][6].status = ALIVE;
    return grid;
}

static void testNextState(void)
{
    printf("nextState\n");
    CHECK(nextState(DEAD, 3) == ALIVE, "une cellule morte avec 3 voisines naît");
    CHECK(nextState(DEAD, 2) == DEAD, "une cellule morte avec 2 voisines reste morte");
    CHECK(nextState(ALIVE, 2) == ALIVE, "une cellule vivante avec 2 voisines survit");
    CHECK(nextState(ALIVE, 3) == ALIVE, "une cellule vivante avec 3 voisines survit");
    CHECK(nextState(ALIVE, 1) == DEAD, "une cellule vivante avec 1 voisine meurt");
    CHECK(nextState(ALIVE, 4) == DEAD, "une cellule vivante avec 4 voisines meurt");
}

static void testCountNeighbours(void)
{
    printf("countNeighboursAlive\n");
    Cell **grid = createBlinker();
    CHECK(countNeighboursAlive(grid, 5, 5) == 2, "le centre du clignotant a 2 voisines");
    CHECK(countNeighboursAlive(grid, 5, 4) == 1, "l'extrémité du clignotant a 1 voisine");
    CHECK(countNeighboursAlive(grid, 4, 5) == 3, "la case au-dessus du centre a 3 voisines");
    CHECK(countNeighboursAlive(grid, 0, 0) == 0, "un coin vide a 0 voisine");
    freeGrid(grid);
}

static void testBlinker(void)
{
    printf("nextGeneration\n");
    Cell **grid = createBlinker();
    nextGeneration(grid);
    int vertical = grid[4][5].status == ALIVE && grid[5][5].status == ALIVE
                   && grid[6][5].status == ALIVE && grid[5][4].status == DEAD
                   && grid[5][6].status == DEAD;
    CHECK(vertical, "le clignotant horizontal devient vertical");
    nextGeneration(grid);
    int horizontal = grid[5][4].status == ALIVE && grid[5][5].status == ALIVE
                     && grid[5][6].status == ALIVE && grid[4][5].status == DEAD
                     && grid[6][5].status == DEAD;
    CHECK(horizontal, "puis redevient horizontal");
    freeGrid(grid);
}

static void testCountAliveCells(void)
{
    printf("countAliveCells\n");
    Cell **empty = createEmptyGrid();
    CHECK(countAliveCells(empty) == 0, "une grille vide a 0 cellule vivante");
    freeGrid(empty);

    Cell **grid = createBlinker();
    CHECK(countAliveCells(grid) == 3, "le clignotant a 3 cellules vivantes");
    nextGeneration(grid);
    CHECK(countAliveCells(grid) == 3, "le clignotant garde 3 cellules après une génération");
    freeGrid(grid);

    Cell **full = createEmptyGrid();
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            full[i][j].status = ALIVE;
        }
    }
    CHECK(countAliveCells(full) == GRID_SIZE * GRID_SIZE, "une grille pleine a GRID_SIZE² cellules vivantes");
    freeGrid(full);
}

static void testGridsAreEqual(void)
{
    printf("gridsAreEqual\n");
    Cell **a = createEmptyGrid();
    Cell **b = createEmptyGrid();
    CHECK(gridsAreEqual(a, b) == 1, "deux grilles vides sont identiques");
    freeGrid(a);
    freeGrid(b);

    a = createBlinker();
    b = createBlinker();
    CHECK(gridsAreEqual(a, b) == 1, "deux clignotants identiques sont égaux");
    CHECK(gridsAreEqual(a, a) == 1, "une grille est égale à elle-même");

    b[0][0].status = ALIVE;
    CHECK(gridsAreEqual(a, b) == 0, "une seule cellule différente suffit");

    b[0][0].status = DEAD;
    b[GRID_SIZE - 1][GRID_SIZE - 1].status = ALIVE;
    CHECK(gridsAreEqual(a, b) == 0, "une différence dans le dernier coin est détectée");

    b[GRID_SIZE - 1][GRID_SIZE - 1].status = DEAD;
    nextGeneration(b);
    CHECK(gridsAreEqual(a, b) == 0, "le clignotant change après une génération");
    nextGeneration(b);
    CHECK(gridsAreEqual(a, b) == 1, "le clignotant revient à l'identique après deux générations");
    freeGrid(a);
    freeGrid(b);
}

int main(void)
{
    testNextState();
    testCountNeighbours();
    testBlinker();
    testCountAliveCells();
    testGridsAreEqual();

    if (failures > 0) {
        printf("\n%d test(s) en échec\n", failures);
        return EXIT_FAILURE;
    }
    printf("\nTous les tests passent\n");
    return EXIT_SUCCESS;
}
