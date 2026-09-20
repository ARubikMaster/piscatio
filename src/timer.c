#include "release.h"

#include <raylib.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TIMERS 20 // for now

struct Timer {
    float end;
    const char *name;
};

struct Timer timers[MAX_TIMERS];

void formatTimers(void) {
    struct Timer timersCopy[MAX_TIMERS];
    memcpy(timersCopy, timers, sizeof(struct Timer) * MAX_TIMERS);
    memset(timers, 0, sizeof(struct Timer) * MAX_TIMERS);

    int count = 0;
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timersCopy[i].end != 0) { // Should not be 0 if it is initialized
            timers[count] = timersCopy[i];
            count++;
        } 
    }
}

int getTimerCount(void) {
    int count = 0;

    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timers[i].end != 0) count++;
    }

    return count;
}

void initTimer(float duration, char *name) {
    struct Timer timer;
    timer.end = GetTime() + duration;
    timer.name = name;

    timers[getTimerCount()] = timer; 
}

char** updateTimers(void) {
    char **completedTimers = calloc(MAX_TIMERS, sizeof(char*)); 

    int completedCount = 0;
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timers[i].end == 0) continue;

        if (timers[i].end <= GetTime()) {
            completedTimers[completedCount] = (char *)timers[i].name;
            memset(&timers[i], 0, sizeof(struct Timer));
            completedCount++;
        }
    }

    formatTimers();

    return completedTimers;
}
