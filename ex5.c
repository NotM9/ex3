/*
 * Exercise 5 - Dungeon Explorer
 * Name:Alon Rosen
 * ID:221448244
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

int getScore(int treasures[]);
int DecideAction(char userInput, int position[], int dungeon[FLOORS][ROWS][COLS],
                 int treasures[FLOORS], int moves[FLOORS],
                 int discovered[FLOORS][ROWS][COLS], int state[]);
void PrintMap(int dungeon[FLOORS][ROWS][COLS], int position[],
              int discovered[FLOORS][ROWS][COLS], int treasures[FLOORS],
              int moves[FLOORS], int state[]);
void printStatistics(int discovered[FLOORS][ROWS][COLS], int treasures[FLOORS],
                     int moves[FLOORS], int currentFloor);
char getTileSymbol(int tile);
void revealArea(int discoveredFloor[ROWS][COLS], int playerRow, int playerCol);
int readMaps(int dungeon[FLOORS][ROWS][COLS]);
int absValue(int x);
int runScanner(int floorMap[ROWS][COLS], int playerRow, int playerCol);

int main(void)
{
    int dungeon[FLOORS][ROWS][COLS];
    int discovered[FLOORS][ROWS][COLS] = {0};
    int moves[FLOORS] = {0};
    int treasures[FLOORS] = {0};

    int position[2] = {0, 0}; /* index 0 - row, index 1 - col */
    int state[2] = {0, 0};    /* index 0 - currentFloor, index 1 - hasKey */
    char userInput;

    printf("Enter dungeon maps (3 floors, 7 rows, 9 columns):\n");
    if (!readMaps(dungeon)) {
        printf("Input ended.\n");
        return 0;
    }

    revealArea(discovered[state[0]], position[0], position[1]);

    do {
        PrintMap(dungeon, position, discovered, treasures, moves, state);
        if (scanf(" %c", &userInput) != 1) {
            printf("Input ended.\n");
            printStatistics(discovered, treasures, moves, state[0]);
            break;
        }
    } while (DecideAction(userInput, position, dungeon, treasures, moves,
                          discovered, state));

    return 0;
}

char getTileSymbol(int tile)
{
    switch (tile) {
        case EMPTY:    return '.';
        case WALL:     return '#';
        case KEY:      return 'K';
        case TREASURE: return 'T';
        case EXIT:     return 'X';
        default:       return '?';
    }
}

void revealArea(int discoveredFloor[ROWS][COLS], int playerRow, int playerCol)
{
    for (int r = playerRow - 1; r <= playerRow + 1; r++) {
        for (int c = playerCol - 1; c <= playerCol + 1; c++) {
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                discoveredFloor[r][c] = 1;
            }
        }
    }
}

int readMaps(int dungeon[FLOORS][ROWS][COLS])
{
    for (int i = 0; i < FLOORS; i++) {
        for (int j = 0; j < ROWS; j++) {
            for (int k = 0; k < COLS; k++) {
                if (scanf("%d", &dungeon[i][j][k]) != 1) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

void PrintMap(int dungeon[FLOORS][ROWS][COLS], int position[],
              int discovered[FLOORS][ROWS][COLS], int treasures[FLOORS],
              int moves[FLOORS], int state[])
{
    int currentFloor = state[0];
    int hasKey = state[1];
    int totalTreasures = 0;
    int totalMoves = 0;

    for (int f = 0; f <= currentFloor; f++) {
        totalTreasures += treasures[f];
        totalMoves += moves[f];
    }

    printf("\n========== DUNGEON EXPLORER ==========\n");
    printf("Floor: %d/%d\n", currentFloor + 1, FLOORS);
    printf("Key: %s\n", hasKey ? "YES" : "NO");
    printf("Treasures: %d\n", totalTreasures);
    printf("Score: %d\n", totalTreasures * TREASURE_POINTS);
    printf("Moves: %d\n\n", totalMoves);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char symbol = '?';
            if (r == position[0] && c == position[1]) {
                symbol = '@';
            } else if (discovered[currentFloor][r][c]) {
                symbol = getTileSymbol(dungeon[currentFloor][r][c]);
            }

            if (c > 0) {
                printf(" ");
            }
            printf("%c", symbol);
        }
        printf("\n");
    }

    printf("\n");
    printf("W - Move up\n");
    printf("A - Move left\n");
    printf("S - Move down\n");
    printf("D - Move right\n");
    printf("I - Show statistics\n");
    printf("R - Dungeon scanner\n");
    printf("Q - Quit\n\n");
    printf("Your action:\n");
}

void printStatistics(int discovered[FLOORS][ROWS][COLS], int treasures[FLOORS],
                     int moves[FLOORS], int currentFloor)
{
    int totalMoves = 0;
    int totalTreasures = 0;
    int bestExploredFloor = 0;
    int bestExploredCount = -1;
    int bestTreasureFloor = 0;
    int bestTreasureCount = -1;
    int visitedFloors = currentFloor + 1;
    double totalCells = (double)(ROWS * COLS);

    printf("\n========== EXPLORER STATISTICS ==========\n");
    printf("Floor Moves Treasures Explored\n");

    for (int f = 0; f <= currentFloor; f++) {
        int exploredCount = 0;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (discovered[f][r][c]) {
                    exploredCount++;
                }
            }
        }

        double exploredPct = ((double)exploredCount / totalCells) * 100.0;
        printf("%d %d %d %.2f%%\n", f + 1, moves[f], treasures[f], exploredPct);

        totalMoves += moves[f];
        totalTreasures += treasures[f];

        if (exploredCount > bestExploredCount) {
            bestExploredCount = exploredCount;
            bestExploredFloor = f;
        }
        if (treasures[f] > bestTreasureCount) {
            bestTreasureCount = treasures[f];
            bestTreasureFloor = f;
        }
    }

    double avgMoves = (visitedFloors > 0) ? ((double)totalMoves / (double)visitedFloors) : 0.0;

    printf("Total moves: %d\n", totalMoves);
    printf("Total treasures: %d\n", totalTreasures);
    printf("Total score: %d\n", totalTreasures * TREASURE_POINTS);
    printf("Most explored floor: %d\n", bestExploredFloor + 1);
    printf("Floor with most treasures: %d\n", bestTreasureFloor + 1);
    printf("Average moves per visited floor: %.2f\n", avgMoves);
}

int DecideAction(char userInput, int position[], int dungeon[FLOORS][ROWS][COLS],
                 int treasures[FLOORS], int moves[FLOORS],
                 int discovered[FLOORS][ROWS][COLS], int state[])
{
    int currentFloor = state[0];
    int newRow = position[0];
    int newCol = position[1];

    switch (userInput) {
        case 'W':
        case 'w': newRow--; break;
        case 'S':
        case 's': newRow++; break;
        case 'A':
        case 'a': newCol--; break;
        case 'D':
        case 'd': newCol++; break;
        case 'I':
        case 'i':
            printStatistics(discovered, treasures, moves, currentFloor);
            return 1;
        case 'R':
        case 'r': return runScanner(dungeon[currentFloor], position[0], position[1]);
        case 'Q':
        case 'q':
            printf("You left the dungeon.\n");
            printStatistics(discovered, treasures, moves, currentFloor);
            return 0;
        default:
            printf("Invalid action.\n");
            return 1;
    }

    if (newRow < 0 || newRow >= ROWS || newCol < 0 || newCol >= COLS) {
        printf("You cannot leave the map!\n");
        return 1;
    }

    int cell = dungeon[currentFloor][newRow][newCol];
    int blocked = (cell == WALL) || (cell == EXIT && !state[1]);

    if (!blocked) {
        position[0] = newRow;
        position[1] = newCol;
        moves[currentFloor]++;
        revealArea(discovered[currentFloor], position[0], position[1]);
    }

    switch (cell) {
        case TREASURE:
            treasures[currentFloor]++;
            printf("You found a treasure!\n");
            printf("+%d points\n", TREASURE_POINTS);
            printf("Current score: %d\n", getScore(treasures));
            dungeon[currentFloor][newRow][newCol] = EMPTY;
            break;
        case KEY:
            printf("You found the key!\n");
            printf("The exit is now unlocked.\n");
            state[1] = 1;
            dungeon[currentFloor][newRow][newCol] = EMPTY;
            break;
        case EXIT:
            if (!state[1]) {
                printf("The exit is locked. Find the key first!\n");
                break;
            }
            printf("\n========== FLOOR COMPLETE ==========\n");
            printf("Floor: %d\n", currentFloor + 1);
            printf("Moves: %d\n", moves[currentFloor]);
            printf("Treasures collected: %d\n", treasures[currentFloor]);
            printf("Score earned: %d\n", treasures[currentFloor] * TREASURE_POINTS);

            if (currentFloor + 1 < FLOORS) {
                state[0]++;
                state[1] = 0;
                position[0] = 0;
                position[1] = 0;
                revealArea(discovered[state[0]], position[0], position[1]);
                printf("Entering floor %d...\n", state[0] + 1);
                return 1;
            } else {
                printf("\nYou escaped the dungeon!\n");
                printStatistics(discovered, treasures, moves, currentFloor);
                return 0;
            }
        case WALL:
            printf("You cannot walk through walls!\n");
            break;
    }

    return 1;
}

int getScore(int treasures[])
{
    int sum = 0;
    for (int i = 0; i < FLOORS; i++) {
        sum += treasures[i];
    }
    return sum * TREASURE_POINTS;
}

int absValue(int x)
{
    return x < 0 ? -x : x;
}

int runScanner(int floorMap[ROWS][COLS], int playerRow, int playerCol)
{
    int radius;
    int count = 0;
    int keyFound = 0;
    int bestDist = ROWS + COLS; /* larger than any Manhattan distance on the board */
    int bestRow = 0;
    int bestCol = 0;

    printf("\n========== DUNGEON SCANNER ==========\n");
    do {
        printf("Enter scan radius (0-%d):\n", MAX_RADIUS);
        if (scanf("%d", &radius) != 1) {
            printf("Input ended.\n");
            return 0;
        }
        if (radius < 0 || radius > MAX_RADIUS) {
            printf("Invalid radius.\n");
        }
    } while (radius < 0 || radius > MAX_RADIUS);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int dist = absValue(r - playerRow) + absValue(c - playerCol);
            if (dist > radius) {
                continue;
            }

            if (floorMap[r][c] == KEY) {
                keyFound = 1;
            } else if (floorMap[r][c] == TREASURE) {
                count++;
                if (dist < bestDist) { /* ties keep lowest row, then lowest column */
                    bestDist = dist;
                    bestRow = r;
                    bestCol = c;
                }
            }
        }
    }

    printf("Treasures detected: %d\n", count);
    if (count > 0) {
        printf("Nearest treasure distance: %d\n", bestDist);
        printf("Row offset: %+d\n", bestRow - playerRow);
        printf("Column offset: %+d\n", bestCol - playerCol);
    } else {
        printf("No treasures in range.\n");
    }

    printf("Key detected: %s\n", keyFound ? "YES" : "NO");

    return 1;
}
