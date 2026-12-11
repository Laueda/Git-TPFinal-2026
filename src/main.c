/*
 * Game of Life — programme principal
 */
#include <string.h>
#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;

                case 3: {
    char name[100];
    char path[150];

    printf("Nom de la sauvegarde : ");

    if (fgets(name, sizeof(name), stdin) == NULL) {
        break;
    }

    name[strcspn(name, "\r\n")] = '\0';

    if (name[0] == '\0' ||
        strchr(name, '/') != NULL ||
        strchr(name, '\\') != NULL) {
        printf("Nom invalide.\n");
        break;
    }

    snprintf(path, sizeof(path), "saves/%s.txt", name);

    if (saveGrid(grid, path) == 0) {
        printf("Grille sauvegardée.\n");
    } else {
        printf("Erreur de sauvegarde.\n");
    }

    break;
}

case 4: {
    char path[256];

    printf("Chemin du fichier : ");

    if (fgets(path, sizeof(path), stdin) == NULL) {
        break;
    }

    path[strcspn(path, "\r\n")] = '\0';

    Cell **loaded = loadGrid(path);

    if (loaded == NULL) {
        printf("Fichier invalide ou introuvable.\n");
    } else {
        freeGrid(grid);
        grid = loaded;
        generation = 0;
        printGrid(grid, generation);
    }

    break;
}
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
