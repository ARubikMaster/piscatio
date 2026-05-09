#include<raylib.h>
#include<stdbool.h>
#include<stdio.h>
#include<stdlib.h>

#include"entities/player.h"
#include"ui/button.h"
#include"ui/label.h"
#include"fonts.h"
#include"helper.h"
#include"world/water.h"

#define TIME_CHANGE_RATE 0.1
#define MAX_TIME 1440
#define NOON 720
#define PHYSICS_TIMER 0.05 // 20tps for physics updates!

int WINDOW_WIDTH = 1200;
int WINDOW_HEIGHT = 800;

enum States {
    MAIN_MENU,
    OPTIONS,
    GAME,
};

struct GameState {
    int WINDOW_WIDTH;
    int WINDOW_HEIGHT;
    char *NAME;
    enum States STATE;
};

struct GameState gameState;
struct Player player;
Camera2D camera = { 0 };

struct WaterArea waterArea;

int time = NOON; // 0-1440, 0 is midnight, 720 is noon
double lastTimeUpdate = 0;

double lastPhysicsUpdate = 0;

bool shouldQuit = false;

void play() { gameState.STATE = GAME; }
void options() { gameState.STATE = OPTIONS; }
void quit() { shouldQuit = true; }
void menu() { gameState.STATE = MAIN_MENU; }

Color timeToSkyColor(int time) {
    int timeToNoon = time < NOON ? NOON - time : time - NOON;
    float darkPercent = 1-(float)timeToNoon/(float)NOON;

    int r = 135 * darkPercent;
    int g = 206 * darkPercent;
    int b = 234 * darkPercent;

    r = r > 255 ? 255 : r;
    g = g > 255 ? 255 : g;
    b = b > 255 ? 255 : b;
    r = r < 0   ? 0   : r;
    g = g < 0   ? 0   : g;
    b = b < 0   ? 0   : b;
    
    return (Color){r, g, b, 255};
}

void updatePhysics(void) {
    updateWaterArea(&waterArea);

    lastPhysicsUpdate = GetTime();
}

void updateFrame(void) {
    updateHelper();

    int physicsUpdateCount = (float)(currentTime-lastPhysicsUpdate)/(float)(PHYSICS_TIMER);
    for (int i = 0; i < physicsUpdateCount; i++) {
        updatePhysics();
    }

    updatePlayer(&player);
    
    if (currentTime - lastTimeUpdate >= TIME_CHANGE_RATE) {
        lastTimeUpdate = GetTime();
        time++;
    }
    if (time > MAX_TIME) {
        time = 0;
    }

    camera.target = (Vector2){ player.x + player.w/2, player.y + player.h/2};
    camera.offset = (Vector2){ GetRenderWidth() / 2, GetRenderHeight() / 2 };
}

void drawFrame(void) {
    ClearBackground(timeToSkyColor(time));

    BeginMode2D(camera);

        drawWater(waterArea);
        drawPlayer(player);

    EndMode2D();

    if (devMode) {
        char buffer[50];
        sprintf(buffer, "DEV INFO\n----------\nFPS:%d\n(%d,%d)\nTime:%d\n%s", GetFPS(), player.x, player.y, time, version);
        DrawText(buffer, 10, 10, 20, WHITE);
    }
}

int main(void) {
    // gameState initialization
    gameState.WINDOW_WIDTH = 1200;
    gameState.WINDOW_HEIGHT = 800;
    gameState.NAME = "Fishmania";
    gameState.STATE = MAIN_MENU;

    InitWindow(gameState.WINDOW_WIDTH, gameState.WINDOW_HEIGHT, gameState.NAME); 
    initFonts();

    // Camera
    camera.target = (Vector2){ 0, 0 };
    camera.offset = (Vector2){ 0, 0 };
    camera.rotation = 0.0f;
    camera.zoom = 0.5f;

    // Player init
    player = initPlayer(0, 0);

    // Test water area
    waterArea = initWaterArea(-1000, 500, 2000, 800);

    lastPhysicsUpdate = GetTime();

    // Main menu ui
    struct Label titleLabel = initLabel(0.5f, 0.25f, "PISCATIO", WHITE, 100.0f, sekuya);
    struct Label versionLabel = initLabel(0.07f, 0.95f, version, WHITE, 20.0f, chicoree);
    struct Button playButton = initButton(0.25f, 0.5f, 0.5f, 0.1f, "Play", 0.7f, WHITE, (Color){50, 50, 50, 255}, 
            (Color){150, 150, 150, 255}, play, chicoree);
    struct Button optionsButton = initButton(0.25f, 0.65f, 0.5f, 0.1f, "Options", 0.7f, WHITE, (Color){50, 50, 50, 255}, 
            (Color){150, 150, 150, 255}, options, chicoree);
    struct Button quitButton = initButton(0.25f, 0.80f, 0.5f, 0.1f, "Quit", 0.7f, WHITE, (Color){50, 50, 50, 255}, 
            (Color){150, 150, 150, 255}, quit, chicoree);

    // Options ui
    struct Button menuButton = initButton(0.10f, 0.10f, 0.35f, 0.1f, "Menu", 0.7f, WHITE, (Color){50, 50, 50, 255}, 
            (Color){150, 150, 150, 255}, menu, chicoree);
    struct Button fullscreenButton = initButton(0.55f, 0.10f, 0.35f, 0.1f, "Fullscreen", 0.7f, WHITE, (Color){50, 50, 50, 255}, 
            (Color){150, 150, 150, 255}, ToggleFullscreen, chicoree);

    while (!WindowShouldClose() && !shouldQuit) {
        MouseCursor cursor = MOUSE_CURSOR_ARROW;
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();

        int DisplayWidth = GetRenderWidth();
        int DisplayHeight = GetRenderHeight();
        if (gameState.WINDOW_WIDTH != DisplayWidth || gameState.WINDOW_HEIGHT != DisplayHeight) {
            gameState.WINDOW_WIDTH = DisplayWidth;
            gameState.WINDOW_HEIGHT = DisplayHeight;
        }

        if (gameState.STATE == MAIN_MENU) {
            updateButton(&playButton, mouseX, mouseY, &cursor);
            updateButton(&optionsButton, mouseX, mouseY, &cursor);
            updateButton(&quitButton, mouseX, mouseY, &cursor);
        }
        else if (gameState.STATE == OPTIONS) {
            updateButton(&menuButton, mouseX, mouseY, &cursor);
            updateButton(&fullscreenButton, mouseX, mouseY, &cursor);
        }
        else if (gameState.STATE == GAME) {
            updateFrame();
        }

        SetMouseCursor(cursor);

        BeginDrawing();

            ClearBackground(BLACK);

            if (gameState.STATE == MAIN_MENU) {
                drawLabel(titleLabel);
                drawLabel(versionLabel);
                drawButton(playButton, mouseX, mouseY);
                drawButton(optionsButton, mouseX, mouseY);
                drawButton(quitButton, mouseX, mouseY);
            }
            else if (gameState.STATE == OPTIONS) {
                drawButton(menuButton, mouseX, mouseY);
                drawButton(fullscreenButton, mouseX, mouseY);
            }
            else if (gameState.STATE == GAME) {
                drawFrame();
            }

        EndDrawing();
    }
}
