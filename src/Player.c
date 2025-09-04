#include "Player.h"
#include "defs.h"


void initPlayer(Player *player) {
   int centerX = (VIEWPORT_COLS/2) - (PLAYER_WIDTH/2);
   int bottomY = VIEWPORT_ROWS - PLAYER_HEIGHT - 1; //substracing one because of border

   player->posX =centerX;
   player->posY =bottomY;
}


void printPlayer(WINDOW *window, Player *player) {
   int frogX = player->posX, frogY = player->posY;

   wattron(window, COLOR_PAIR(PLAYER_COLOR));
   mvwprintw(window, frogY, frogX + 1, "@.@");
   mvwprintw(window, frogY + 1, frogX , "(---)");
   wattroff(window, COLOR_PAIR(PLAYER_COLOR));

   wrefresh(window);
}


void movePlayer(Player *player, WINDOW *window, int direction) {
   int frogX = player->posX, frogY = player->posY;
   mvwprintw(window, frogY, frogX + 1, "   ");
   mvwprintw(window, frogY + 1, frogX , "     ");

   if (direction == DIRECTION_RIGHT && frogX + PLAYER_WIDTH < VIEWPORT_COLS - 1) {
      player->posX++;
   }
   else if (direction == DIRECTION_LEFT && frogX > 1) {
      player->posX--;
   }
   else if (direction == DIRECTION_BOTTOM && frogY + PLAYER_HEIGHT < VIEWPORT_ROWS - 1) {
      player->posY++;
   }
   else if (direction == DIRECTION_TOP && frogY > 1) {
      player->posY--;
   }

   printPlayer(window, player);
}


int getMoveDirection(char ch) {
   if (ch == 'w') return DIRECTION_TOP;
   else if (ch == 's') return DIRECTION_BOTTOM;
   else if (ch == 'd') return DIRECTION_RIGHT;
   else if (ch == 'a') return DIRECTION_LEFT;

   return NO_DIRECTION;
}

