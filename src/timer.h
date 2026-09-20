#include "release.h"

#ifndef TIMER_H
#define TIMER_H

#include <raylib.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TIMERS 20 // for now

struct Timer {
    float end;
    const char *name;
};

int getTimerCount(void); 

void initTimer(float duration, char *name); 

char** updateTimers(void);

#endif
