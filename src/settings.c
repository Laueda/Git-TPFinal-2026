#include <stdio.h>
#include <stdlib.h>
#include "settings.h"

Settings *getSettings(void)
{
    static Settings settings = {'X', '.', 50, 0};
    return &settings;
}

void printSettingsMenu(void)
{
    Settings *settings = getSettings();

    printf("\n--- Paramètres ---\n");
    printf("1 - Changer les symboles (vivante : %c, morte : %c)\n", settings->symbolAlive, settings->symbolDead);
    printf("2 - Générer une grille aléatoire (densité : %d %%)\n", settings->density);
    printf("3 - Bords toriques (%s)\n", settings->toroidal ? "activés" : "désactivés");
    printf("0 - Retour\n");
}

static char askSymbol(const char *question, char fallback)
{
    char buffer[16];

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return fallback;
        }
        if (buffer[0] != '\n' && buffer[1] == '\n') {
            return buffer[0];
        }
        printf("Saisie invalide, entrez un seul caractère.\n");
    }
}

void changeSymbols(void)
{
    Settings *settings = getSettings();
    char alive = askSymbol("Symbole des cellules vivantes : ", settings->symbolAlive);
    char dead = askSymbol("Symbole des cellules mortes : ", settings->symbolDead);

    if (alive == dead) {
        printf("Les deux symboles doivent être différents.\n");
        return;
    }
    settings->symbolAlive = alive;
    settings->symbolDead = dead;
}

void toggleToroidal(void)
{
    Settings *settings = getSettings();

    settings->toroidal = !settings->toroidal;
    printf("Bords toriques %s.\n", settings->toroidal ? "activés" : "désactivés");
}

Cell **createDensityGrid(int density)
{
    Cell **grid = createEmptyGrid();

    if (grid == NULL) {
        return NULL;
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 100 < density) {
                grid[i][j].status = ALIVE;
            }
        }
    }
    return grid;
}
