#include "release.h"

#include <raylib.h>
#include <stdio.h>

#include "../helper.h"

#define MAX_FRAMES_RUN 47 // starting at 0!
#define RUN_SPRITESHEET_COLUMNS 6
#define MAX_FRAMES_IDLE 95
#define IDLE_SPRITESHEET_COLUMNS 8
#define MAX_FRAMES_SWIM 95
#define SWIM_SPRITESHEET_COLUMNS 8
#define MAX_FALL_SPEED 100
#define JUMP_FORCE 40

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

Texture runSpritesheet;
Texture idleSpritesheet;
Texture swimSpritesheet;

Texture currentTexture;

int frame = 0;

Rectangle frameRect;

bool flip_x = false;

double lastFrameTime = 0;
double frameDuration = 0.041;

enum PlayerAnim {
    IDLE,
    RUN,
    SWIM,
};

enum PlayerAnim playerAnim = IDLE;

struct Player initPlayer(int x, int y) {
    struct Player player;

    player.x = x;
    player.y = y;
    player.w = 500;
    player.h = 500;
    player.moving = false;
    player.speed = 8;
    player.hitBox = (Rectangle){130, 100, 240, 360};
    player.inWater = false;
    player.y_vel = 0;
    player.onGround = false;

    runSpritesheet = LoadTexture("assets/art/player/spritesheets/run.png");
    idleSpritesheet = LoadTexture("assets/art/player/spritesheets/idle.png");
    swimSpritesheet = LoadTexture("assets/art/player/spritesheets/swim.png");

    currentTexture = idleSpritesheet;

    lastFrameTime = GetTime();

    return player;
}

void updatePlayer(struct Player *player, Rectangle *colliders,
                  int collisionCount) {
    int x_offset = 0;
    int y_offset = 0;
    bool moving = false;

    if (IsKeyDown(KEY_LEFT)) {
        x_offset -= player->speed;
        moving = true;
        flip_x = true;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        x_offset += player->speed;
        moving = true;
        flip_x = false;
    }
    if (noClip) {
        if (IsKeyDown(KEY_UP)) {
            y_offset -= player->speed;
        }
        if (IsKeyDown(KEY_DOWN)) {
            y_offset += player->speed;
        }
    } else {
        if (IsKeyDown(KEY_Z)) {
            if (player->onGround)
                player->y_vel = -JUMP_FORCE;
        }
    }

    player->moving = moving;

    if (!noClip) {
        if (player->y_vel > MAX_FALL_SPEED) {
            player->y_vel = MAX_FALL_SPEED;
        }

        y_offset = player->y_vel;
    } else {
        player->y_vel = 0;
        player->onGround = false;
    }

    if (!noClip) {
        Rectangle playerHitboxX = {player->x + player->hitBox.x + x_offset,
                                   player->y + player->hitBox.y,
                                   player->hitBox.width, player->hitBox.height};

        Rectangle playerHitboxY = {player->x + player->hitBox.x,
                                   player->y + player->hitBox.y + y_offset,
                                   player->hitBox.width, player->hitBox.height};

        player->onGround = false;
        for (int i = 0; i < collisionCount; i++) {
            if (colliders[i].height == 0 && colliders[i].width == 0) continue;

            if (collideRect(playerHitboxX, colliders[i])) {
                x_offset = 0;
            }
            if (collideRect(playerHitboxY, colliders[i])) {
                y_offset = 0;
                player->onGround = true;
                player->y_vel = 0;
            }
        }
    }

    player->x += x_offset;
    player->y += y_offset;

    int currentMax = 0;
    int currentColumns = 0;

    if (player->inWater) {
        playerAnim = SWIM;
        currentMax = MAX_FRAMES_SWIM;
        currentColumns = SWIM_SPRITESHEET_COLUMNS;
        currentTexture = swimSpritesheet;
    } else if (player->moving) {
        playerAnim = RUN;
        currentMax = MAX_FRAMES_RUN;
        currentColumns = RUN_SPRITESHEET_COLUMNS;
        currentTexture = runSpritesheet;
    } else {
        playerAnim = IDLE;
        currentMax = MAX_FRAMES_IDLE;
        currentColumns = IDLE_SPRITESHEET_COLUMNS;
        currentTexture = idleSpritesheet;
    }

    if (lastFrameTime + frameDuration <= currentTime) {
        frame++;
        lastFrameTime = GetTime();
    }
    if (frame > currentMax) {
        frame = 0;
    }

    int x = frame % currentColumns * 500;
    int y = frame / currentColumns * 500;

    frameRect = (Rectangle){x, y, 500 * (flip_x ? -1 : 1), 500};

    player->left = flip_x;
}

void drawPlayer(struct Player player, int offset_y) {
    DrawTextureRec(currentTexture, frameRect,
                   (Vector2){player.x, player.y - offset_y}, WHITE);
#ifndef RELEASE
    if (devMode) {
        DrawRectangle(player.hitBox.x + player.x, player.hitBox.y + player.y,
                      player.hitBox.width, player.hitBox.height,
                      (Color){0, 255, 0, 100});
    }
#endif
}
