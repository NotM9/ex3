/*
 * Exercise 5 - Dungeon Explorer
 * Name:
 * ID:
 *
 * Use the four arrays declared in main as specified in the assignment.
 * Complete the TODOs and add your own helper functions.
 */
#include <stdio.h>

#define FLOORS 3
#define ROWS 7
#define COLS 9

#define EMPTY 0
#define WALL 1
#define KEY 2
#define TREASURE 3
#define EXIT 4
#define TREASURE_POINTS 10
#define MAX_RADIUS 14

void initialize(int discovered[FLOORS][ROWS][COLS],
                int moves[FLOORS], int treasures[FLOORS]);
char getTileSymbol(int tile);
void revealArea(int discoveredFloor[ROWS][COLS],
                int playerRow, int playerCol);

int main(void)
{
    int dungeon[FLOORS][ROWS][COLS];
    int discovered[FLOORS][ROWS][COLS];
    int moves[FLOORS];
    int treasures[FLOORS];

    initialize(discovered, moves, treasures);

    /* TODO: Implement the program described in the assignment. */

    return 0;
}

void initialize(int discovered[FLOORS][ROWS][COLS],
                int moves[FLOORS], int treasures[FLOORS])
{
    /* TODO: Initialize the arrays as specified in the assignment. */

    (void)discovered;
    (void)moves;
    (void)treasures;
}

char getTileSymbol(int tile)
{
    /* TODO: Return the tile symbol specified in the assignment. */

    (void)tile;
    return '?'; /* Placeholder. */
}

void revealArea(int discoveredFloor[ROWS][COLS],
                int playerRow, int playerCol)
{
    /* TODO: Update discovery as specified in the assignment. */

    (void)discoveredFloor;
    (void)playerRow;
    (void)playerCol;
}
