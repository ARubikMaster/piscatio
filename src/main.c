#include "release.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "entities/bobber.h"
#include "entities/player.h"
#include "fonts.h"
#include "helper.h"
#include "timer.h"
#include "ui/button.h"
#include "ui/inventory.h"
#include "ui/label.h"
#include "world/mapelement.h"
#include "world/water.h"

#include "libs/cJSON.h"

#define TIME_CHANGE_RATE 1
#define MAX_TIME 1440
#define NOON 720
#define PHYSICS_TIMER 0.0166 // 20tps for physics updates!
#define MAX_WATER_AREAS 10
#define MAX_COLLISIONS 100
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

Rectangle cameraLimits;

struct WaterArea waterAreas[MAX_WATER_AREAS];
Rectangle collisions[MAX_COLLISIONS];
struct MapElement mapelements[MAX_MAP_ELEMENTS];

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
#ifndef RELEASE
void devModeSwitch() {
    devMode = !devMode;
    if (!devMode) {
        noClip = false;
        pause = false;
    }
}
#endif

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

int readMapData(char *filename, struct MapElement mapelements[MAX_MAP_ELEMENTS],
                Rectangle *cameralimits,
                struct WaterArea waterareas[MAX_WATER_AREAS],
                Rectangle collisions[MAX_COLLISIONS]) {
    memset(mapelements, 0, sizeof(struct MapElement) * MAX_MAP_ELEMENTS);
    memset(waterareas, 0, sizeof(struct WaterArea) * MAX_WATER_AREAS);
    memset(collisions, 0, sizeof(struct Rectangle) * MAX_COLLISIONS);
    
    int collisionCount = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERROR: Failed to open file\n");
        return 1;
    }

    char buffer[65563]; // big power of 2 :O
    int len = fread(buffer, 1, sizeof(buffer), fp);
    (void)len; // fuck off unused variable warning
    fclose(fp);

    cJSON *json = cJSON_Parse(buffer);
    if (json == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL) {
            printf("Error: %s\n", error_ptr);
        }
        cJSON_Delete(json);
        return 1;
    }

    cJSON *assetPath = cJSON_GetObjectItemCaseSensitive(json, "assetPath");
    if (cJSON_IsString(assetPath) && (assetPath->valuestring != NULL)) {
        printf("assetPath: %s\n", assetPath->valuestring);
    }

    cJSON *cameraLimits =
        cJSON_GetObjectItemCaseSensitive(json, "cameraLimits");
    int x = cJSON_GetObjectItemCaseSensitive(cameraLimits, "x")->valueint;
    int y = cJSON_GetObjectItemCaseSensitive(cameraLimits, "y")->valueint;
    int w = cJSON_GetObjectItemCaseSensitive(cameraLimits, "w")->valueint;
    int h = cJSON_GetObjectItemCaseSensitive(cameraLimits, "h")->valueint;
    cameralimits->x = x;
    cameralimits->y = y;
    cameralimits->width = w;
    cameralimits->height = h;

    collisions[collisionCount] = (Rectangle){x-20, y, 20, h};
    collisionCount++;
    collisions[collisionCount] = (Rectangle){x+w, y, 20, h};
    collisionCount++;
    collisions[collisionCount] = (Rectangle){x, y-20, w, 20};
    collisionCount++;
    collisions[collisionCount] = (Rectangle){x, y+h, w, 20};
    collisionCount++;

    cJSON *jsonMapElements =
        cJSON_GetObjectItemCaseSensitive(json, "mapElements");
    if (jsonMapElements == NULL) {
        printf("Error: No mapElements field in %s", filename);
        cJSON_Delete(json);
        return 1;
    }
    cJSON *mapElement = NULL;

    int i = 0;
    cJSON_ArrayForEach(mapElement, jsonMapElements) {
        struct MapElement newMapElement;
        cJSON *x = cJSON_GetObjectItemCaseSensitive(mapElement, "x");
        cJSON *y = cJSON_GetObjectItemCaseSensitive(mapElement, "y");
        cJSON *texture =
            cJSON_GetObjectItemCaseSensitive(mapElement, "texture");
        cJSON *z_order =
            cJSON_GetObjectItemCaseSensitive(mapElement, "z_order");

        if (!cJSON_IsNumber(x) || !cJSON_IsNumber(y) ||
            !cJSON_IsNumber(z_order)) {
            printf("Error: Invalid mapElement");
            cJSON_Delete(json);
            return 1;
        }

        char texturePath[1024];
        strcpy(texturePath, assetPath->valuestring);
        strcat(texturePath, texture->valuestring);

        newMapElement = initMapElement(LoadTexture(texturePath), x->valueint,
                                       y->valueint, z_order->valueint);
        mapelements[i] = newMapElement;
        i++;

        cJSON *hitbox = cJSON_GetObjectItemCaseSensitive(mapElement, "hitbox");
        if (hitbox != NULL) {
            int x = cJSON_GetObjectItemCaseSensitive(hitbox, "x")->valueint;
            int y = cJSON_GetObjectItemCaseSensitive(hitbox, "y")->valueint;
            int w = cJSON_GetObjectItemCaseSensitive(hitbox, "w")->valueint;
            int h = cJSON_GetObjectItemCaseSensitive(hitbox, "h")->valueint;
            collisions[collisionCount] = (Rectangle){x, y, w, h};
            collisionCount++;
        }
    }

    cJSON *jsonWaterAreas =
        cJSON_GetObjectItemCaseSensitive(json, "waterAreas");
    if (jsonWaterAreas == NULL) {
        printf("Error: No waterAreas field in %s", filename);
        cJSON_Delete(json);
        return 1;
    }
    cJSON *waterArea = NULL;

    i = 0;
    cJSON_ArrayForEach(waterArea, jsonWaterAreas) {
        struct WaterArea newWaterArea;
        cJSON *x = cJSON_GetObjectItemCaseSensitive(waterArea, "x");
        cJSON *y = cJSON_GetObjectItemCaseSensitive(waterArea, "y");
        cJSON *w = cJSON_GetObjectItemCaseSensitive(waterArea, "w");
        cJSON *h = cJSON_GetObjectItemCaseSensitive(waterArea, "h");

        if (!cJSON_IsNumber(x) || !cJSON_IsNumber(y) || !cJSON_IsNumber(w) ||
            !cJSON_IsNumber(h)) {
            printf("Error: Invalid waterArea");
            cJSON_Delete(json);
            return 1;
        }

        newWaterArea =
            initWaterArea(x->valueint, y->valueint, w->valueint, h->valueint);
        waterareas[i] = newWaterArea;
        collisions[collisionCount] = collideFromArea(newWaterArea);
        collisionCount++;
        i++;
    }

    cJSON_Delete(json);

    return 0;
}

void updatePhysics(void) {
    for (int i = 0; i < MAX_WATER_AREAS; i++) {
        struct WaterArea *waterArea = &waterAreas[i];

        if (waterArea->active)
            updateWaterArea(waterArea);
    }

    player.y_vel += GRAVITY;
    updateBobber(&bobber, collisions, MAX_COLLISIONS, player.x + player.w / 2,
                 player.y + player.h / 2);
    updatePlayer(&player, collisions, MAX_COLLISIONS);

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
    if (target_x - 2 * offset_x < min_x)
        target_x -= (target_x)-min_x - 2 * offset_x;
    if (target_y + 2 * offset_y > max_y)
        target_y += max_y - (target_y + 2 * offset_y);
    if (target_y - 2 * offset_y < min_y)
        target_y -= (target_y)-min_y - 2 * offset_y;

    camera.target = (Vector2){target_x, target_y};
    camera.offset = (Vector2){offset_x, offset_y};

    if (IsKeyPressed(KEY_ESCAPE)) {
        if (inventory.visible)
            inventory.visible = false;
        else if (gameState.STATE == MAIN_MENU)
            quit();
        else
            gameState.STATE = MAIN_MENU;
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
        float time = rand() % (31) + 20; // random number from 20 to 50
        printf("time: %f\n", time);
        initTimer(time, "fish");
    }

    char** timers = updateTimers();
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timers[i] != NULL) {
            printf("%s\n", timers[i]);
        }
    }

    free(timers);
}

void drawFrame(void) {
    ClearBackground(timeToSkyColor(dayTime));

    BeginMode2D(camera);

    int i;
    for (i = 0; i < MAX_MAP_ELEMENTS; i++) {
        struct MapElement element = mapelements[i];
        if (!element.active)
            break;
        if (element.z_order > 0)
            break;
        drawMapElement(element);
    }

    for (int i = 0; i < MAX_WATER_AREAS; i++) {
        struct WaterArea waterArea = waterAreas[i];
        if (waterArea.active) {
            drawWater(waterArea);
        }
    }

    if (bobber.active) {
        Vector2 start = {player.x + player.w / 2,
                         player.y + player.h / 2 - playerOffsetY};
        Vector2 end = {bobber.x + bobber.w / 2,
                       bobber.y - bobberOffsetY + bobber.h / 10};
        Vector2 mid = {(start.x + end.x) / 2, (start.y + end.y) / 2 + 150};

        Vector2 points[] = {start, mid, end};

        DrawSplineBezierQuadratic(points, 3, 4.0f, BLACK);
    }
    drawPlayer(player, playerOffsetY);
    drawBobber(bobber, bobberOffsetY);

    for (; i < MAX_MAP_ELEMENTS; i++) {
        struct MapElement element = mapelements[i];
        drawMapElement(element);
    }

#ifndef RELEASE
    if (devMode) {
        for (int i = 0; i < MAX_COLLISIONS; i++) {
            Rectangle collision = collisions[i];
            DrawRectangle(collision.x, collision.y, collision.width,
                          collision.height, (Color){255, 0, 0, 100});
        }
    }
#endif

    EndMode2D();

#ifndef RELEASE
    if (devMode) {
        char buffer[256];
        sprintf(buffer,
                "DEV INFO\n----------\nFPS:%d\n(%d,%d)\nTime:%d\n%s\ninWater: "
                "%d\nNoClip: %d\nOnGround: %d\nYVel: %d\nPaused: %d",
                GetFPS(), player.x, player.y, dayTime, version, player.inWater,
                noClip, player.onGround, player.y_vel, pause);
        DrawText(buffer, 10, 10, 20, WHITE);
    }
#endif

    drawInventory(inventory);
}

int main(void) {
    srand(time(NULL));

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

    readMapData("assets/map.json", mapelements, &cameraLimits, waterAreas,
                collisions);

    // sort mapelements according to z_index
    int n = sizeof(mapelements) / sizeof(mapelements[0]);
    qsort(mapelements, n, sizeof(struct MapElement), compareByZ);

    lastPhysicsUpdate = GetTime();

    SetExitKey(-1);

    // Main menu ui
    struct Label titleLabel =
        initLabel(0.5f, 0.25f, "PISCATIO", WHITE, 100.0f, sekuya);
#ifndef RELEASE
    struct Label devModeLabel =
        initLabel(0.5f, 0.35f, "dev mode", WHITE, 50.0f, chicoree);
#endif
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
#ifndef RELEASE
    struct Button devModeButton =
        initButton(0.10f, 0.25f, 0.35f, 0.1f, "Dev Mode", 0.7f, WHITE,
                   (Color){50, 50, 50, 255}, (Color){150, 150, 150, 255},
                   devModeSwitch, chicoree);
#endif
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
#ifndef RELEASE
            devModeButton.text = devMode ? "Dev Mode: On" : "Dev Mode: Off";
#endif

            updateButton(&menuButton, mouseX, mouseY, &requestedCursor);
#ifndef RELEASE
            updateButton(&devModeButton, mouseX, mouseY, &requestedCursor);
#endif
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
#ifndef RELEASE
            if (devMode)
                drawLabel(devModeLabel);
#endif
        } else if (gameState.STATE == OPTIONS) {
            drawButton(menuButton, mouseX, mouseY);
#ifndef RELEASE
            drawButton(devModeButton, mouseX, mouseY);
#endif
            drawButton(fullscreenButton, mouseX, mouseY);
        } else if (gameState.STATE == GAME) {
            drawFrame();
        }

        EndDrawing();
    }

    return 0;
}
