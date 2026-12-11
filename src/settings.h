#ifndef SETTINGS_H
#define SETTINGS_H

#include "grid.h"

typedef struct Settings {
    char symbolAlive;
    char symbolDead;
    int density;
    int toroidal;
} Settings;

Settings *getSettings(void);
void printSettingsMenu(void);
void changeSymbols(void);
void toggleToroidal(void);
Cell **createDensityGrid(int density);

#endif
