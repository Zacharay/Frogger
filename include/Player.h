#pragma once
#include <ncurses/curses.h>

#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 2

#define DIRECTION_TOP 1
#define DIRECTION_BOTTOM 2
#define DIRECTION_LEFT 3
#define DIRECTION_RIGHT 4
#define NO_DIRECTION 0

typedef struct  Player{
   int posX,posY;
}Player ;

void initPlayer(Player *player);

void printPlayer(WINDOW *window, Player *player);
void movePlayer(Player *player, WINDOW *window, int direction);
int getMoveDirection(char ch);



