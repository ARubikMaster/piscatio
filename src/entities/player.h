#ifndef PLAYER_H
#define PLAYER_H

#include<raylib.h>

struct Player {
    int x;
    int y;
    int w;
    int h;
    int speed;
    bool moving;
};

struct Player initPlayer(int x, int y);

void updatePlayer(struct Player *player);

void drawPlayer(struct Player player);

#endif
