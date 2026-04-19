#ifndef PLAYER_H
#define PLAYER_H

#include<raylib.h>

struct Player {
    int x;
    int y;
    int w;
    int w_run;
    int h;
    bool moving;
};

struct Player initPlayer(int x, int y);

void updatePlayer(struct Player *player);

void drawPlayer(struct Player player);

#endif
