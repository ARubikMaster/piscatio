#include "release.h"

#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>

struct Player {
    int x;
    int y;
    int w;
    int h;
    int speed;
    bool moving;
    Rectangle hitBox;
    bool inWater;
    bool onGround;
    int y_vel;
    bool left;
};

struct Player initPlayer(int x, int y);

void updatePlayer(struct Player *player, Rectangle *collisions,
                  int collisionCount);

void drawPlayer(struct Player player, int offset_y);

#endif
