#include "Timer.h"

void resetTimer(Timer *timer) {
    clock_gettime(CLOCK_MONOTONIC, &timer->currentTime);
    clock_gettime(CLOCK_MONOTONIC, &timer->lastTime);
}

int elapsedTimeMs(Timer *timer) {
    const int  seconds = timer->currentTime.tv_sec - timer->lastTime.tv_sec;
    const long nanoseconds = timer->currentTime.tv_nsec - timer->lastTime.tv_nsec;
    const int miliseconds = seconds * 1000 + (nanoseconds/1000000);

    return miliseconds;
}