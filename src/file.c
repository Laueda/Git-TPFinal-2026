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