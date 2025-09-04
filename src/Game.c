#include "Game.h"
#include "defs.h"
#include <stdio.h>
#include <stdlib.h>
#include "Config.h"


void initCars(Game *game,Config *config) {
    srand(time(NULL));

    int lineNr = 0;
    for(int i=0;i<MAX_CAR_NUMBER;i++) {
        game->cars[i].posX = 1 +  rand() % (VIEWPORT_COLS - CAR_WIDTH); // adding some margin to prevent cars spawning on borders
        game->cars[i].posY = 3 +(3*lineNr);
        lineNr++;
        lineNr%=NUMBER_OF_LINES;

        game->cars[i].isHidden = i < STARTING_CAR_NUMBER?0:1;
        game->cars[i].isWrapping = rand() % 2;
        game->cars[i].isEnemyCar = 1;
        game->cars[i].mvDir = rand()%2 ? DIRECTION_RIGHT : DIRECTION_LEFT;

        game->cars[i].carSpeed = config->enemyCarMaxSpeedMs + rand()%config->enemyCarMinSpeedMs;
        game->cars[i].timer = (Timer *)malloc(sizeof(Timer));
        if(game->cars[i].timer == NULL) {
            printf("Error allocating memory for car timer\n");
            return;
        }
        resetTimer(game->cars[i].timer);
        game->cars[i].timeSinceMoved = elapsedTimeMs(game->cars[i].timer);

    }
}

void initStaticBoard(int board[VIEWPORT_ROWS][VIEWPORT_COLS]) {

    for(int i=0;i<VIEWPORT_ROWS;i++)
        for(int j=0;j<VIEWPORT_COLS;j++)
            board[i][j] = BOARD_EMPTY;


    int y = VIEWPORT_ROWS  - 3;
    for(;y > 0; y-=3) {
        for(int i=1;i<VIEWPORT_COLS-1;i++) {
           board[y][i] = BOARD_LINE;
        }
    }

    board[VIEWPORT_ROWS-6][VIEWPORT_COLS-49] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-6][VIEWPORT_COLS-48] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-6][VIEWPORT_COLS-47] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-9][VIEWPORT_COLS-12] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-9][VIEWPORT_COLS-13] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-9][VIEWPORT_COLS-14] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-12][VIEWPORT_COLS-34] = BOARD_OBSTACLE;
    board[VIEWPORT_ROWS-12][VIEWPORT_COLS-33] = BOARD_OBSTACLE;


}

void printStaticBoard(WINDOW *win,int board[VIEWPORT_ROWS][VIEWPORT_COLS]) {

    wattron(win,COLOR_PAIR(C_WHITE));
    for(int i=0;i<VIEWPORT_ROWS;i++) {
        for(int j=0;j<VIEWPORT_COLS;j++) {
            if(board[i][j] == BOARD_LINE) {
                mvwprintw(win,i,j,"-");
            }
            else if(board[i][j]==BOARD_OBSTACLE) {
                mvwprintw(win,i,j,"*");
            }
        }
    }
    wrefresh(win);
}

void initGame(Game *game,Config *config) {
    initPlayer(&game->player);
    initCars(game,config);
    initStaticBoard(game->board);
}

void printCar(Car *car,WINDOW *window) {
    if(car->isHidden)return;

    int carColor = car->isEnemyCar?ENEMY_CAR_COLOR:FRIENDLY_CAR_COLOR;
    wattron(window, COLOR_PAIR(carColor));
    mvwprintw(window, car->posY, car->posX +1,"@@");
    mvwprintw(window, car->posY+1 , car->posX ,"@@@@");

    wrefresh(window);
}

void clearCar(WINDOW *window, Car *car) {
    if(car->isHidden)return;
    mvwprintw(window, car->posY, car->posX +1,"  ");
    mvwprintw(window, car->posY+1 , car->posX ,"    ");
}

void showCar(Car *car) {

    int randomNumber = rand()% 1000;

    if(randomNumber < 10) {
        car->isHidden = 0;
    }
}
void hideCar(Car *car) {
    int randomNumber = rand()% 1000;

    if(randomNumber < 20) {
        car->isHidden = 1;
    }
}
void changeCarSpeed(Car *car,Config *config) {
    int randomNumber = rand()% 1000;

    if(randomNumber < 50) {
        if(randomNumber%2==0) {
            car->carSpeed+= 50;
        }
        else {
            car->carSpeed-= 50;
        }
    }

    if(car->carSpeed < config->enemyCarMaxSpeedMs) {
        car->carSpeed = config->enemyCarMaxSpeedMs;
    }
    else if(car->carSpeed > config->enemyCarMinSpeedMs) {
        car->carSpeed = config->enemyCarMinSpeedMs;
    }
}
void moveCar(Car *car,Config *config,WINDOW* window) {
    clearCar(window,car);
    if(car->isHidden)showCar(car);
    changeCarSpeed(car,config);
    if(car->mvDir == DIRECTION_RIGHT) {
        if(car->posX == VIEWPORT_COLS - CAR_WIDTH - 1  )
        {
            hideCar(car);
            if(car->isWrapping==0) {
                car->mvDir = DIRECTION_LEFT;
                car->posX--;
            }
            //is bouncing
            else {
                car->posX = 1;
            }
        }
        else {
            car->posX++;
       }

    }
    else if (car->mvDir == DIRECTION_LEFT){

        if(car->posX == 1 ) {
            hideCar(car);
            if(car->isWrapping==0) {
                car->mvDir = DIRECTION_RIGHT;
                car->posX++;
            }
            //is bouncing
            else {
                car->posX = VIEWPORT_COLS - CAR_WIDTH - 1;
            }
        }
        car->posX--;
    }
    printCar(car,window);
}

void moveCars(Game *game,Config *config,WINDOW *win) {
    for(int i=0;i<MAX_CAR_NUMBER;i++) {
        clock_gettime(CLOCK_MONOTONIC, &game->cars[i].timer->currentTime);
        game->cars[i].timeSinceMoved = elapsedTimeMs( game->cars[i].timer);

        if(game->cars[i].timeSinceMoved >= game->cars[i].carSpeed) {
            moveCar(&game->cars[i],config,win);
            resetTimer(game->cars[i].timer);
        }
    }
}


typedef struct Vec2 {
    int x,y;
}Vec2;

int checkCollisions(Game *game) {
    for (int i = 0; i < MAX_CAR_NUMBER; i++) {

        Car *car = &game->cars[i];
        if(car->isHidden==1)continue;

        Vec2 p1, p2; // Left and right corners of the frog collider box
        Vec2 c1, c2; // Left and right corners of the car collider box

        p1.x = game->player.posX;
        p1.y = game->player.posY;
        p2.x = game->player.posX + PLAYER_WIDTH;
        p2.y = game->player.posY + PLAYER_HEIGHT;
        c1.x = car->posX;
        c1.y = car->posY;
        c2.x = car->posX + CAR_WIDTH;
        c2.y = car->posY + CAR_HEIGHT;

        // Collision check
        if (!(p1.x >= c2.x || p2.x <= c1.x || p1.y >= c2.y || p2.y <= c1.y)) {
            return 1; // Collision detected
        }
    }

    return 0; // No collision
}

int isGoalAchieved(int playerPosY) {\
    //player achieved final destination
    if(playerPosY == 1) {
        return 1;
    }
    return 0;
}

int isGameOver(Game *game) {
    int isFrogDead = checkCollisions(game);
    if(isFrogDead) return GAME_STATE_LOST;

    int goalAchieved = isGoalAchieved(game->player.posY);
    if(goalAchieved)return GAME_STATE_WIN;

    return GAME_STATE_RUNNING;
}
int isTileEmpty(int board[VIEWPORT_ROWS][VIEWPORT_COLS],Player *player,int moveDirection) {
    int newTileX = player->posX;
    int newTileY = player->posY;

    if(moveDirection == DIRECTION_RIGHT) {
        newTileX++;
    }
    else if(moveDirection == DIRECTION_LEFT) {
        newTileX--;
    }
    else if(moveDirection== DIRECTION_TOP) {
        newTileY--;
    }
    else if(moveDirection== DIRECTION_BOTTOM) {
        newTileY++;
    }

    //checking each tile occupied by frog
    for(int i=0;i<PLAYER_WIDTH;i++) {
        for(int j=0;j<PLAYER_HEIGHT;j++) {
            if(board[newTileY+j][newTileX+i] == BOARD_OBSTACLE) {
                return 0;
            }
        }
    }

    return 1;
}
