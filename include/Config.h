#pragma once

typedef struct Config {
    int playerColor;
    int playerMoveDelayMs;

    int enemyCarColor;
    int enemyCarMinSpeedMs;
    int enemyCarMaxSpeedMs;

    int friendlyCarColor;
    int friendlyCarMinSpeedMs;
    int friendlyCarMaxSpeedMs;

}Config;


int loadConfig(const char *filename, Config *config);
void initDefaultConfig(Config *config);