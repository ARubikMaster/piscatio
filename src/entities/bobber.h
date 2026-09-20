#include "release.h"

#ifndef BOBBER_H

#define BOBBER_H

#include "../helper.h"
#include <raylib.h>
#include <raymath.h>

struct Bobber {
    int x;
    int y;
    int w;
    int h;
    double speed;
    int y_vel;
    double a;
    bool active;
    bool left;
    bool justLanded;
    bool casting;

    int offset_x;
    int offset_y;
};

struct Bobber initBobber();

void castBobber(struct Bobber *bobber, int angle, int y_vel, int x_vel,
                bool left);

void updateBobber(struct Bobber *bobber, Rectangle *collisions,
                  int collisionCount, int playerX, int playerY);

void drawBobber(struct Bobber bobber, int offset_y);

#endif
