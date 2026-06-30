#include"raylib.h"
#include"raymath.h"
#include"../helper.h"

#include<stdio.h>

Texture bobberTexture;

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

struct Bobber initBobber() {
    struct Bobber bobber;
    bobber.x = 0;
    bobber.y = 0;
    bobber.w = 100;
    bobber.h = 100;
    bobber.a = 0;
    bobber.speed = 0.0;
    bobber.y_vel = 0;

    bobber.moving = false;

    bobber.active = false;

    bobberTexture = LoadTexture("assets/art/objects/bobber.png");

    return bobber;
}

void castBobber(struct Bobber *bobber, int angle, int y_vel, int x_vel, bool left) {
    bobber->a = angle*DEG2RAD;
    bobber->active = true;
    bobber->moving = true;
    bobber->speed = x_vel;
    bobber->y_vel = y_vel;
    bobber->left = left;
}

void updateBobber(struct Bobber *bobber, Rectangle *collisions, int collisionCount) {
    int offset_x = (cos(bobber->a)*bobber->speed);
    int offset_y = (sin(bobber->a)*bobber->speed)+bobber->y_vel;

    Rectangle newColliderX = { bobber->x + offset_x, bobber->y, bobber->w, bobber->h };
    Rectangle newColliderY = { bobber->x, bobber->y + offset_y, bobber->w, bobber->h };

    for (int i = 0; i < collisionCount; i++) {
        Rectangle collider = collisions[i];

        if (collideRect(collider, newColliderX)) {
            bobber->speed = 0;
            offset_x = 0;
        }
        if (collideRect(collider, newColliderY)) {
            bobber->y_vel = 0;
            offset_x = 0;
            offset_y = collider.y - bobber->y - bobber->h;
            bobber->y += offset_y;
            bobber->moving = false;
            bobber->justLanded = true;
        };
    } 

    if (bobber->moving) {
        bobber->x += offset_x;
        bobber->y += offset_y;
        bobber->speed -= DRAG;
        bobber->y_vel += GRAVITY;
    }
}

void drawBobber(struct Bobber bobber, int offset_y) {
    if (!bobber.active) return;

    DrawTexture(bobberTexture, bobber.x, bobber.y - offset_y, WHITE);

    if (devMode) {
        DrawRectangle(bobber.x, bobber.y, bobber.w, bobber.h, (Color){ 255, 255, 0, 100 });
    }
}
