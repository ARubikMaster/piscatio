#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "entities/bobber.h"
#include "entities/player.h"
#include "fonts.h"
#include "helper.h"
#include "ui/button.h"
#include "ui/label.h"
#include "ui/inventory.h"
#include "world/water.h"
#include "world/mapelement.h"

#include "libs/cJSON.h"

#define TIME_CHANGE_RATE 1
#define MAX_TIME 1440
#define NOON 720
#define PHYSICS_TIMER 0.0166 // 20tps for physics updates!
#define MAX_WATER_AREAS 10
#define MAX_COLLISIONS 10
#define MAX_MAP_ELEMENTS 100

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
struct Bobber bobber;
struct Inventory inventory;
Camera2D camera = {0};

Rectangle cameraLimits = {-4500, -1800, 9000, 2970};

struct WaterArea waterAreas[MAX_WATER_AREAS];
Rectangle collisions[MAX_COLLISIONS];
struct MapElement mapelements[MAX_MAP_ELEMENTS];

int activeCollisionCount = 0;

int dayTime = NOON; // 0-1440, 0 is midnight, 720 is noon
double lastTimeUpdate = 0;

double lastPhysicsUpdate = 0;

int playerOffsetY;
int bobberOffsetY;

bool shouldQuit = false;

void play() {
    gameState.STATE = GAME;
    lastPhysicsUpdate = GetTime();
    lastTimeUpdate = GetTime();
}
void options() { gameState.STATE = OPTIONS; }
void quit() { shouldQuit = true; }
void menu() { gameState.STATE = MAIN_MENU; }
void devModeSwitch() {
    devMode = !devMode;
    if (!devMode) {
        noClip = false;
        pause = false;
    }
}

Color timeToSkyColor(int time) {
    int timeToNoon = time < NOON ? NOON - time : time - NOON;
    float darkPercent = 1 - (float)timeToNoon / (float)NOON;

    int r = 51 * darkPercent;
    int g = 203 * darkPercent;
    int b = 248 * darkPercent;

    r = r > 255 ? 255 : r;
    g = g > 255 ? 255 : g;
    b = b > 255 ? 255 : b;
    r = r < 0 ? 0 : r;
    g = g < 0 ? 0 : g;
    b = b < 0 ? 0 : b;

    return (Color){r, g, b, 255};
}

void updatePhysics(void) {
    for (int i = 0; i < MAX_WATER_AREAS; i++) {
        struct WaterArea *waterArea = &waterAreas[i];

        if (waterArea->active)
            updateWaterArea(waterArea);
    }

    player.y_vel += GRAVITY;
    updateBobber(&bobber, collisions, activeCollisionCount,
                 player.x + player.w / 2, player.y + player.h / 2);
    updatePlayer(&player, collisions, activeCollisionCount);

    lastPhysicsUpdate = GetTime();
}

void updateFrame(void) {
    updateHelper();
    playerOffsetY = 0;
    bobberOffsetY = 0;

    int physicsUpdateCount =
        (float)(currentTime - lastPhysicsUpdate) / (float)(PHYSICS_TIMER);
    if (!pause) {
        for (int i = 0; i < physicsUpdateCount; i++) {
            updatePhysics();
        }
    } else {
        if (IsKeyPressed(KEY_SPACE)) {
            updatePhysics();
        }
    }

    bool outOfWater = true;
    for (int i = 0; i < MAX_WATER_AREAS; i++) {
        struct WaterArea *waterArea = &waterAreas[i];

        if (!waterArea->active)
            continue;

        Rectangle playerHitbox = {player.x + player.hitBox.x,
                                  player.y + player.hitBox.y,
                                  player.hitBox.width, player.hitBox.height};
        Rectangle bobberHitbox = {bobber.x, bobber.y, bobber.w, bobber.h};
        Rectangle waterHitbox = {waterArea->x, waterArea->y, waterArea->w,
                                 waterArea->h};

        if (collideRect(playerHitbox, waterHitbox)) {
            outOfWater = false;

            int relativeX = (player.x + player.w / 2) - waterArea->x;
            int columnIndex = relativeX / COLUMN_WIDTH;

            int columnCount = waterArea->w / COLUMN_WIDTH;
            if (columnIndex < 0)
                columnIndex = 0;
            if (columnIndex >= columnCount)
                columnIndex = columnCount - 1;

            playerOffsetY = waterArea->waterColumns[columnIndex].offset;

            if (!player.inWater) {
                splashWater(waterArea, ((playerHitbox.x) - waterArea->x),
                            playerHitbox.width, player.y_vel);
                player.inWater = true;
            } else {
                if (player.moving)
                    splashWater(waterArea, ((playerHitbox.x) - waterArea->x),
                                playerHitbox.width, 2);
            }
        }

        // fix bobber being sent up too early
        waterHitbox.y = waterArea->y + 99;
        waterHitbox.height = waterArea->h + 99;

        if (collideRect(bobberHitbox, waterHitbox) && bobber.active) {
            int relativeX = (bobber.x + bobber.w / 2) - waterArea->x;
            int columnIndex = relativeX / COLUMN_WIDTH;

            int columnCount = waterArea->w / COLUMN_WIDTH;
            if (columnIndex < 0)
                columnIndex = 0;
            if (columnIndex >= columnCount)
                columnIndex = columnCount - 1;

            bobberOffsetY =
                waterArea->waterColumns[columnIndex].offset +
                (waterArea->y - (bobber.y - bobber.h) +
                 waterArea->waterColumns[columnIndex].animOffset - 20);

            if (bobber.justLanded) {
                splashWater(waterArea, ((bobber.x) - waterArea->x), bobber.w,
                            25);
                bobber.justLanded = false;
            }
        }
    }

    if (outOfWater)
        player.inWater = false;

    if (currentTime - lastTimeUpdate >= TIME_CHANGE_RATE) {
        lastTimeUpdate = GetTime();
        dayTime++;
    }
    if (dayTime > MAX_TIME) {
        dayTime = 0;
    }

    int max_x = cameraLimits.x + cameraLimits.width;
    int min_x = cameraLimits.x;
    int max_y = cameraLimits.y + cameraLimits.height;
    int min_y = cameraLimits.y;

    int target_x = player.x + player.w / 2;
    int target_y = player.y + player.h / 2;
    int offset_x = GetRenderWidth() / 2;
    int offset_y = GetRenderHeight() / 2;

    if (target_x + 2 * offset_x > max_x)
        target_x += max_x - (target_x + 2 * offset_x);
    if (target_x < min_x)
        target_x -= (target_x)-min_x;
    if (target_y + 2 * offset_y > max_y)
        target_y += max_y - (target_y + 2 * offset_y);
    if (target_y < min_y)
        target_y -= (target_y)-min_y;

    camera.target = (Vector2){target_x, target_y};
    camera.offset = (Vector2){offset_x, offset_y};

    if (IsKeyPressed(KEY_ESCAPE)) {
        if (inventory.visible) inventory.visible = false;
        else if (gameState.STATE == MAIN_MENU) quit();
        else gameState.STATE = MAIN_MENU;
    }
    if (IsKeyPressed(KEY_I)) {
        inventory.visible = !inventory.visible;
    }
    if (IsKeyPressed(KEY_G)) {
        noClip = !noClip;
    }
    if (IsKeyPressed(KEY_P)) {
        pause = !pause;
    }
    if (IsKeyPressed(KEY_X)) {
        bobber.x = player.x + player.w / 2;
        bobber.y = player.y + player.h / 2;
        castBobber(&bobber, 315, -20, 20, player.left);
    }
}

void drawFrame(void) {
    ClearBackground(timeToSkyColor(dayTime));

    BeginMode2D(camera);

    int i;
    for (i = 0; i < MAX_MAP_ELEMENTS; i++) {
        struct MapElement element = mapelements[i];
        if (!element.active) break;
        if (element.z_order > 0) break;
        drawMapElement(element);
    }

    for (int i = 0; i < MAX_WATER_AREAS; i++) {
        struct WaterArea waterArea = waterAreas[i];
        if (waterArea.active) {
            drawWater(waterArea);
        }
    }


    if (bobber.active) {
        Vector2 start = { player.x + player.w / 2, player.y + player.h / 2 - playerOffsetY };
        Vector2 end = { bobber.x + bobber.w / 2, bobber.y - bobberOffsetY + bobber.h / 10};
        Vector2 mid = { (start.x + end.x) / 2, (start.y+end.y) / 2 + 150 };

        Vector2 points[] = { start, mid, end };

        DrawSplineBezierQuadratic(points, 3, 4.0f, BLACK);
    }
    drawPlayer(player, playerOffsetY);
    drawBobber(bobber, bobberOffsetY);


    for (; i < MAX_MAP_ELEMENTS; i++) {
        struct MapElement element = mapelements[i];
        drawMapElement(element);
    }

    if (devMode) {
        for (int i = 0; i < MAX_COLLISIONS; i++) {
            Rectangle collision = collisions[i];
            DrawRectangle(collision.x, collision.y, collision.width,
                          collision.height, (Color){255, 0, 0, 100});
        }
    }

    EndMode2D();

    if (devMode) {
        char buffer[256];
        sprintf(buffer,
                "DEV INFO\n----------\nFPS:%d\n(%d,%d)\nTime:%d\n%s\ninWater: "
                "%d\nNoClip: %d\nOnGround: %d\nYVel: %d\nPaused: %d",
                GetFPS(), player.x, player.y, dayTime, version, player.inWater,
                noClip, player.onGround, player.y_vel, pause);
        DrawText(buffer, 10, 10, 20, WHITE);
    }

    drawInventory(inventory);
}

int main(void) {
    // gameState initialization
    gameState.WINDOW_WIDTH = 1200;
    gameState.WINDOW_HEIGHT = 800;
    gameState.NAME = "PISCATIO";
    gameState.STATE = MAIN_MENU;

    InitWindow(gameState.WINDOW_WIDTH, gameState.WINDOW_HEIGHT, gameState.NAME);

    // wake up the window for windows
    BeginDrawing();
    ClearBackground(BLACK);
    EndDrawing();

    initFonts();

    // Camera
    camera.target = (Vector2){0, 0};
    camera.offset = (Vector2){0, 0};
    camera.rotation = 0.0f;
    camera.zoom = 0.5f;

    // Player init
    player = initPlayer(0, -100);

    // Bobber init
    bobber = initBobber();

    // Inventory init
    inventory = initInventory();

    // Water area
    waterAreas[0] = initWaterArea(200, 700, 4500, 470);
    collisions[0] = collideFromArea(waterAreas[0]);
    collisions[1] = (Rectangle){-200, 500, 1000, 670};
    collisions[2] = (Rectangle){4000, -1800, 500, 2600};
    activeCollisionCount = 3;

    mapelements[0] = initMapElement(LoadTexture("assets/art/world/dock.png"), -200, 170, 20); 
    mapelements[1] = initMapElement(LoadTexture("assets/art/world/grass1.png"), -200, 230, 15); 

    // sort mapelements according to z_index
    int n = sizeof(mapelements) / sizeof(mapelements[0]);
    qsort(mapelements, n, sizeof(struct MapElement), compareByZ);

    for (int i = 0; i < n; i++) {
        printf("Z_ORDER:%d, ACTIVE:%b\n", mapelements[i].z_order, mapelements[i].active);
    }

    lastPhysicsUpdate = GetTime();

    SetExitKey(-1);

    // Main menu ui
    struct Label titleLabel =
        initLabel(0.5f, 0.25f, "PISCATIO", WHITE, 100.0f, sekuya);
    struct Label devModeLabel =
        initLabel(0.5f, 0.35f, "dev mode", WHITE, 50.0f, chicoree);
    struct Label versionLabel =
        initLabel(0.07f, 0.95f, version, WHITE, 20.0f, chicoree);
    struct Button playButton = initButton(
        0.25f, 0.5f, 0.5f, 0.1f, "Play", 0.7f, WHITE, (Color){50, 50, 50, 255},
        (Color){150, 150, 150, 255}, play, chicoree);
    struct Button optionsButton =
        initButton(0.25f, 0.65f, 0.5f, 0.1f, "Options", 0.7f, WHITE,
                   (Color){50, 50, 50, 255}, (Color){150, 150, 150, 255},
                   options, chicoree);
    struct Button quitButton = initButton(
        0.25f, 0.80f, 0.5f, 0.1f, "Quit", 0.7f, WHITE, (Color){50, 50, 50, 255},
        (Color){150, 150, 150, 255}, quit, chicoree);

    // Options ui
    struct Button menuButton = initButton(
        0.10f, 0.10f, 0.80f, 0.1f, "Back", 0.7f, WHITE,
        (Color){50, 50, 50, 255}, (Color){150, 150, 150, 255}, menu, chicoree);
    struct Button devModeButton =
        initButton(0.10f, 0.25f, 0.35f, 0.1f, "Dev Mode", 0.7f, WHITE,
                   (Color){50, 50, 50, 255}, (Color){150, 150, 150, 255},
                   devModeSwitch, chicoree);
    struct Button fullscreenButton =
        initButton(0.55f, 0.25f, 0.35f, 0.1f, "Fullscreen", 0.7f, WHITE,
                   (Color){50, 50, 50, 255}, (Color){150, 150, 150, 255},
                   ToggleFullscreen, chicoree);

    MouseCursor currentCursor = MOUSE_CURSOR_ARROW;
    MouseCursor requestedCursor = MOUSE_CURSOR_ARROW;

    while (!WindowShouldClose() && !shouldQuit) {
        requestedCursor = MOUSE_CURSOR_ARROW;

        int mouseX = GetMouseX();
        int mouseY = GetMouseY();

        int DisplayWidth = GetRenderWidth();
        int DisplayHeight = GetRenderHeight();
        if (gameState.WINDOW_WIDTH != DisplayWidth ||
            gameState.WINDOW_HEIGHT != DisplayHeight) {
            gameState.WINDOW_WIDTH = DisplayWidth;
            gameState.WINDOW_HEIGHT = DisplayHeight;
        }

        if (gameState.STATE == MAIN_MENU) {
            updateButton(&playButton, mouseX, mouseY, &requestedCursor);
            updateButton(&optionsButton, mouseX, mouseY, &requestedCursor);
            updateButton(&quitButton, mouseX, mouseY, &requestedCursor);
        } else if (gameState.STATE == OPTIONS) {
            fullscreenButton.text =
                IsWindowFullscreen() ? "Fullscreen: On" : "Fullscreen: Off";
            devModeButton.text = devMode ? "Dev Mode: On" : "Dev Mode: Off";

            updateButton(&menuButton, mouseX, mouseY, &requestedCursor);
            updateButton(&devModeButton, mouseX, mouseY, &requestedCursor);
            updateButton(&fullscreenButton, mouseX, mouseY, &requestedCursor);
        } else if (gameState.STATE == GAME) {
            updateFrame();
        }

        if (currentCursor != requestedCursor) {
            SetMouseCursor(requestedCursor);
            currentCursor = requestedCursor;
        }

        BeginDrawing();

        ClearBackground(BLACK);

        if (gameState.STATE == MAIN_MENU) {
            drawLabel(titleLabel);
            drawLabel(versionLabel);
            drawButton(playButton, mouseX, mouseY);
            drawButton(optionsButton, mouseX, mouseY);
            drawButton(quitButton, mouseX, mouseY);
            if (devMode)
                drawLabel(devModeLabel);
        } else if (gameState.STATE == OPTIONS) {
            drawButton(menuButton, mouseX, mouseY);
            drawButton(devModeButton, mouseX, mouseY);
            drawButton(fullscreenButton, mouseX, mouseY);
        } else if (gameState.STATE == GAME) {
            drawFrame();
        }

        EndDrawing();
    }
}
