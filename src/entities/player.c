#include<raylib.h>
#include<stdio.h>

struct Player {
    int x;
    int y;
    int w;
    int h;
    int speed;
    bool moving;
};

Texture playerSprite;
Texture runFrames[2];
float runTimer;
float currentTime;
int runFrame = 0;
float frameTime = 1.2f;
bool flip_x = false;

struct Player initPlayer(int x, int y) {
    struct Player player;

    player.x = x;
    player.y = y;
    player.w = 265;
    player.h = 300;
    player.moving = false;
    player.speed = 800;

    playerSprite = LoadTexture("assets/art/player/crane.png");
    runFrames[0] = LoadTexture("assets/art/player/run1.png");
    runFrames[1] = LoadTexture("assets/art/player/run2.png");

    currentTime = GetTime();
    runTimer = currentTime + frameTime;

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
    
    currentTime = GetTime();
    int remainingTime = runTimer - currentTime;

    if (remainingTime <= 0) {
        runFrame++;
        runTimer = currentTime + frameTime;
    }
    if (runFrame > 1) {
        runFrame = 0;
    }
}   

void drawPlayer(struct Player player) {
    // this is just temporary
    // TODO: make player sprites and draw them

    Texture frame = playerSprite;

    if (player.moving) {
        frame = runFrames[runFrame];
    }

    //DrawTexture(frame, player.x, player.y, WHITE);
    DrawTextureRec(frame, (Rectangle){0, 0, player.w * (flip_x ? -1 : 1), player.h}, (Vector2){player.x, player.y}, WHITE);
}
