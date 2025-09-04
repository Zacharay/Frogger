#include "Config.h"
#include <stdlib.h>
#include <stdio.h>

int loadConfig(const char *filename, Config *config) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s\n", filename);
        return 0;
    }
    if (fscanf(file, "%d", &config->playerColor) != 1 ||
        fscanf(file, "%d", &config->playerMoveDelayMs) != 1 ||
        fscanf(file, "%d", &config->enemyCarColor) != 1 ||
        fscanf(file, "%d", &config->enemyCarMinSpeedMs) != 1 ||
        fscanf(file, "%d", &config->enemyCarMaxSpeedMs) != 1 ||
        fscanf(file, "%d", &config->friendlyCarColor) != 1 ||
        fscanf(file, "%d", &config->friendlyCarMinSpeedMs) != 1 ||
        fscanf(file, "%d", &config->friendlyCarMaxSpeedMs) != 1) {

        printf("Error reading config file");
        fclose(file);
        return 0;
        }

    fclose(file);
    return 1;
}
void initDefaultConfig(Config *config) {
    config->playerColor = 2;
    config->playerMoveDelayMs = 500;

    config->enemyCarColor = 1;
    config->enemyCarMinSpeedMs = 500;
    config->enemyCarMaxSpeedMs = 200;

    config->enemyCarColor = 6;
    config->enemyCarMinSpeedMs = 500;
    config->enemyCarMaxSpeedMs = 200;
}