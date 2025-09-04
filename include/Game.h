#pragma once
#include <Config.h>

#include "Player.h"
#include "Timer.h"
#include <ncurses/curses.h>

#include "defs.h"


#define CAR_WIDTH 4
#define CAR_HEIGHT 2

#define BOARD_LINE 1
#define BOARD_OBSTACLE -1
#define BOARD_EMPTY 0

#define GAME_STATE_EXIT 0
#define GAME_STATE_LOST 1
#define GAME_STATE_WIN 2
#define GAME_STATE_RUNNING 3


typedef struct Car {
    int isHidden;
    int posX;
    int posY;
    int isWrapping;
    int isEnemyCar;

    int mvDir;
    int carSpeed;
    Timer *timer;
    int timeSinceMoved;

}Car;



typedef struct Game {
    Car cars[MAX_CAR_NUMBER];
    Player player;

    int board[VIEWPORT_ROWS][VIEWPORT_COLS];

}Game;

void initGame(Game *game,Config *config);

void printStaticBoard(WINDOW *win,int board[VIEWPORT_ROWS][VIEWPORT_COLS]);
void moveCar(Car *car,Config *config,WINDOW* window);
void moveCars(Game *game,Config *config,WINDOW *win);
int checkCollisions(Game *game);
int isGameOver(Game *game);
int isTileEmpty(int board[VIEWPORT_ROWS][VIEWPORT_COLS],Player *player,int moveDirection);