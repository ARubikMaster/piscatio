#ifndef BOBBER_H

#define BOBBER_H

#include"raylib.h"
#include"raymath.h"
#include"../helper.h"

struct Bobber {
    int x;
    int y;
    int w;
    int h;
    double speed;
    int y_vel;
    double a;
    bool active;
    bool moving;
    bool left;
    bool justLanded;
};

struct Bobber initBobber();

void castBobber(struct Bobber *bobber, int angle, int y_vel, int x_vel, bool left);

void updateBobber(struct Bobber *bobber, Rectangle *collisions, int collisionCount);

void drawBobber(struct Bobber bobber, int offset_y);

#endif
