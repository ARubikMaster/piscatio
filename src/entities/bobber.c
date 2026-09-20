#include "release.h"

#include "../helper.h"
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <stdio.h>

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
    bool left;
    bool justLanded;
    bool casting;

    int offset_x;
    int offset_y;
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
    bobber.offset_x = 0;
    bobber.offset_y = 0;

    bobber.active = false;

    bobberTexture = LoadTexture("assets/art/objects/bobber.png");

    return bobber;
}

void castBobber(struct Bobber *bobber, int angle, int y_vel, int x_vel,
                bool left) {
    bobber->a = angle * DEG2RAD;
    bobber->active = true;
    bobber->speed = x_vel;
    bobber->y_vel = y_vel;
    bobber->left = left;
    bobber->casting = true;

    bobber->offset_x = (cos(bobber->a) * bobber->speed * (bobber->left ? -1 : 1));
    bobber->offset_y = (sin(bobber->a) * bobber->speed);
}

void updateBobber(struct Bobber *bobber, Rectangle *collisions,
                  int collisionCount, int playerX, int playerY) {
    if (!bobber->active) return;

    int offset_y = bobber->offset_y + bobber->y_vel;

    Rectangle newColliderX = {bobber->x + bobber->offset_x, bobber->y, bobber->w,
                              bobber->h};
    Rectangle newColliderY = {bobber->x, bobber->y + offset_y, bobber->w,
                              bobber->h};

    for (int i = 0; i < collisionCount; i++) {
        Rectangle collider = collisions[i];
        if (collider.width == 0 && collider.height == 0) continue;

        if (collideRect(collider, newColliderX)) {
            bobber->speed = 0;
            bobber->offset_x = 0;
        }
        if (collideRect(collider, newColliderY)) {
            bobber->y_vel = 0;
            bobber->offset_x = 0;
            bobber->offset_y = 0;
            offset_y = collider.y - (bobber->y + bobber->h);
            bobber->justLanded = bobber->casting ? true : false;
            bobber->casting = false;
        }
    }

    bobber->x += bobber->offset_x;
    bobber->y += offset_y;
    bobber->speed -= DRAG;
    bobber->y_vel += GRAVITY;
}

void drawBobber(struct Bobber bobber, int offset_y) {
    if (!bobber.active)
        return;

    DrawTexture(bobberTexture, bobber.x, bobber.y - offset_y, WHITE);

#ifndef RELEASE
    if (devMode) {
        DrawRectangle(bobber.x, bobber.y, bobber.w, bobber.h,
                      (Color){255, 255, 0, 100});
    }
#endif
}
