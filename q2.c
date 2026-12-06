
#include <stdio.h>
#include <stdlib.h>

// Allocate a dynamic 2D array
int **allocateGrid(int n) {

    int **grid = malloc(n * sizeof(int *));

    if (grid == NULL)
        return NULL;

    for (int i = 0; i < n; i++) {

        grid[i] = malloc(n * sizeof(int));

        if (grid[i] == NULL) {

            for (int j = 0; j < i; j++)
                free(grid[j]);

            free(grid);

            return NULL;
        }
    }

    return grid;
}

// Free dynamic 2D array
void freeGrid(int **grid, int n) {

    for (int i = 0; i < n; i++) {
        free(grid[i]);
    }

    free(grid);
}

// Display grid
void displayGrid(int **grid, int n) {

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {
            printf("%d ", grid[i][j]);
        }

        printf("\n");
    }
}

// Count live neighbors
int countNeighbors(int **grid, int n, int row, int col) {

    int count = 0;

    for (int i = row - 1; i <= row + 1; i++) {

        for (int j = col - 1; j <= col + 1; j++) {

            // Ignore current cell
            if (i == row && j == col)
                continue;

            // Check boundaries
            if (i >= 0 && i < n && j >= 0 && j < n) {

                if (grid[i][j] == 1)
                    count++;
            }
        }
    }

    return count;
}

// Generate next generation
void nextGeneration(int **curr_grid, int **next_grid, int n) {

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            int neighbors = countNeighbors(
                curr_grid, n, i, j
            );

            if (curr_grid[i][j] == 1) {

                if (neighbors < 2 || neighbors > 3)
                    next_grid[i][j] = 0;

                else
                    next_grid[i][j] = 1;
            }

            else {

                if (neighbors == 3)
                    next_grid[i][j] = 1;

                else
                    next_grid[i][j] = 0;
            }
        }
    }
}

int main(int argc, char *argv[]) {

    // Validate command-line arguments
    if (argc != 2) {

        printf("Usage: %s input.txt\n", argv[0]);

        return 1;
    }

    // Open input file
    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {

        printf("Error opening file!\n");

        return 1;
    }

    int n, generations;

    if (fscanf(fp, "%d", &n) != 1 ||
        fscanf(fp, "%d", &generations) != 1 ||
        n <= 0 || generations < 0) {

        printf("Invalid input!\n");

        fclose(fp);

        return 1;
    }

    // Allocate two grids
    int **curr_grid = allocateGrid(n);
    int **next_grid = allocateGrid(n);

    if (curr_grid == NULL || next_grid == NULL) {

        printf("Memory allocation failed!\n");

        if (curr_grid != NULL)
            freeGrid(curr_grid, n);

        if (next_grid != NULL)
            freeGrid(next_grid, n);

        fclose(fp);

        return 1;
    }

    // Read initial grid
    int valid = 1;

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            if (fscanf(fp, "%d", &curr_grid[i][j]) != 1 ||
                (curr_grid[i][j] != 0 &&
                 curr_grid[i][j] != 1)) {

                valid = 0;
                break;
            }
        }

        if (!valid)
            break;
    }

    fclose(fp);

    if (!valid) {

        printf("Invalid grid data!\n");

        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);

        return 1;
    }

    printf("\nInitial Generation:\n");

    displayGrid(curr_grid, n);

    // Simulate generations
    for (int g = 0; g < generations; g++) {

        nextGeneration(curr_grid, next_grid, n);

        // Swap grid pointers
        int **temp = curr_grid;

        curr_grid = next_grid;

        next_grid = temp;

        printf("\nGeneration %d:\n", g + 1);

        displayGrid(curr_grid, n);
    }

    // Release memory
    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
