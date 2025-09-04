#include <stdio.h>
#include <stdlib.h>
#include <ncurses/curses.h>
#include "defs.h"
#include "Game.h"
#include "Timer.h"
#include "Config.h"

void initColors(Config *config) {
    init_pair(C_WHITE, COLOR_WHITE, COLOR_BLACK);
    init_pair(PLAYER_COLOR, config->playerColor, COLOR_BLACK);
    init_pair(ENEMY_CAR_COLOR, config->enemyCarColor, COLOR_BLACK);
    init_pair(FRIENDLY_CAR_COLOR, config->friendlyCarColor, COLOR_BLACK);
}

WINDOW* initMainWindow() {
    initscr();
    noecho();
    nodelay(stdscr, 1);
    curs_set(0);
    start_color();
    clear();
    refresh();

    const int mainWinPosY = (LINES / 2) - (VIEWPORT_ROWS / 2);
    const int mainWinPosX = (COLS / 2) - (VIEWPORT_COLS / 2);
    return newwin(VIEWPORT_ROWS, VIEWPORT_COLS, mainWinPosY, mainWinPosX);
}
WINDOW *initStatusWindow() {
    const int statusWinHeight = 5;
    const int statusWinWidth = VIEWPORT_COLS;

    WINDOW *statusWin = newwin(statusWinHeight, statusWinWidth, 0, (COLS / 2) - (VIEWPORT_COLS / 2));
    wrefresh(statusWin);

    return statusWin;
}



int mainLoop(Timer *timer, Config *config, WINDOW *win, Game *game) {
    while (true) {
        clock_gettime(CLOCK_MONOTONIC, &timer->currentTime);
        int ch = getch();
        if (ch == 'q') return GAME_STATE_EXIT;

        int elapsedTime = elapsedTimeMs(timer);

        moveCars(game, config,win);

        int gameOver = isGameOver(game);
        if (gameOver != GAME_STATE_RUNNING) {
            return gameOver;
        }

        if (elapsedTime >= config->playerMoveDelayMs) {
            if (ch != ERR) {
                int moveDirection = getMoveDirection(ch);
                if (moveDirection != NO_DIRECTION && isTileEmpty(game->board,&game->player,moveDirection)) {
                    printStaticBoard(win, game->board); // Fix static board when player moves
                    movePlayer(&game->player, win, moveDirection);
                }
                resetTimer(timer);
            }
        }
    }
}

void printGameOverScreen(WINDOW *win,int gameState) {
    wclear(win);
    int infoPosX = VIEWPORT_COLS / 2 - 20;
    if (gameState == GAME_STATE_LOST) {

        mvwaddstr(win, 1, infoPosX, "You lost :(");
        mvwaddstr(win, 2, infoPosX, "Press any key to exit...");
    } else if (gameState == GAME_STATE_WIN) {
        mvwaddstr(win, 1, infoPosX, "You won!");
        mvwaddstr(win, 2, infoPosX, "Press any key to exit...");
    } else if (gameState == GAME_STATE_EXIT) {
        mvwaddstr(win, 1, infoPosX, "Goodbye! Press any key.");
    }
    wrefresh(win);
}

int main(void) {
    WINDOW *win = initMainWindow();
    WINDOW *statusWin = initStatusWindow();

    Config config;
    if (!loadConfig("config.txt", &config)) {
        initDefaultConfig(&config);
    }

    Game game;
    initGame(&game, &config);

    Timer timer;
    resetTimer(&timer);

    initColors(&config);

    box(win, 0, 0);
    printStaticBoard(win, game.board);
    printPlayer(win, &game.player);
    wrefresh(win);

    int gameState = mainLoop(&timer, &config, win, &game);

    printGameOverScreen(win, gameState);

    nodelay(stdscr, 0);
    getch();

    delwin(win);
    delwin(statusWin);
    endwin();
    return 0;
}
