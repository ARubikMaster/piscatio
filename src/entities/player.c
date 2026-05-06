#include<raylib.h>
#include<stdio.h>
#define MAX_FRAMES_RUN 47 // starting at 0!
#define RUN_SPRITESHEET_COLUMNS 6
#define MAX_FRAMES_IDLE 95
#define IDLE_SPRITESHEET_COLUMNS 8

#include"../helper.h"

struct Player {
    int x;
    int y;
    int w;
    int h;
    int speed;
    bool moving;
};

Texture runSpritesheet;
Texture idleSpritesheet;

Texture currentTexture;

int frame = 0;

Rectangle frameRect;

bool flip_x = false;

double lastFrameTime = 0;
double frameDuration = 0.041;

enum PlayerAnim {
    IDLE,
    RUN,
};

enum PlayerAnim playerAnim = IDLE;

struct Player initPlayer(int x, int y) {
    struct Player player;

    player.x = x;
    player.y = y;
    player.w = 500;
    player.h = 500;
    player.moving = false;
    player.speed = 1000;

    runSpritesheet = LoadTexture("assets/art/player/spritesheets/run.png");
    idleSpritesheet = LoadTexture("assets/art/player/spritesheets/idle.png");

    currentTexture = idleSpritesheet;

    lastFrameTime = GetTime();

    return player;
}

void updatePlayer(struct Player *player) {
    double dt = GetFrameTime();
    int x_offset = 0;
    int y_offset = 0;
    bool moving = false;

    if (IsKeyDown(KEY_LEFT)) {
        x_offset -= player->speed * dt;
        moving = true;
        flip_x = true;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        x_offset += player->speed * dt;
        moving = true;
        flip_x = false;
    }
    if (IsKeyDown(KEY_UP)) {
        y_offset -= player->speed * dt;
    }
    if (IsKeyDown(KEY_DOWN)) {
        y_offset += player->speed * dt;
    }

    player->moving = moving;
    player->x += x_offset;
    player->y += y_offset;

    int currentMax = 0;
    int currentColumns = 0;

    if (player->moving) {
        playerAnim = RUN;
        currentMax = MAX_FRAMES_RUN;
        currentColumns = RUN_SPRITESHEET_COLUMNS;
        currentTexture = runSpritesheet;
    }
    else {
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


    frameRect = (Rectangle){ x, y, 500 * (flip_x ? -1 : 1), 500 };
}   

void drawPlayer(struct Player player) {
    // this is just temporary
    // TODO: make player sprites and draw them
    
    DrawTextureRec(currentTexture, frameRect, (Vector2){ player.x, player.y }, WHITE);
}
