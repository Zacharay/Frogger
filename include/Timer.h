#pragma once
#include <time.h>
typedef struct Timer {
    struct timespec currentTime,lastTime;
}Timer;

void resetTimer(Timer *timer);

int elapsedTimeMs(Timer *timer);