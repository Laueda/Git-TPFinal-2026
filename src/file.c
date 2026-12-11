#include <stdio.h>
#include "file.h"

int saveGrid(Cell **grid, const char *path)
{
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? 'X' : '.', file);
        }
        fputc('\n', file);
    }

    return fclose(file) == 0 ? 0 : -1;
}

Cell **loadGrid(const char *path)
{
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        return NULL;
    }

    Cell **grid = createEmptyGrid();

    if (grid == NULL) {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int c = fgetc(file);

            if (c != 'X' && c != '.') {
                goto erreur;
            }

            grid[i][j].status = (c == 'X') ? ALIVE : DEAD;
        }

        int c = fgetc(file);

        if (c != '\n' && !(i == GRID_SIZE - 1 && c == EOF)) {
            goto erreur;
        }
    }

    if (fgetc(file) != EOF || ferror(file)) {
        goto erreur;
    }

    fclose(file);
    return grid;

erreur:
    fclose(file);
    freeGrid(grid);
    return NULL;
}