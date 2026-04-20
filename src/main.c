#include<raylib.h>
#include<stdbool.h>
#include<stdio.h>

#include"entities/player.h"
#include"ui/button.h"
#include"ui/label.h"
#include"fonts.h"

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

bool shouldQuit = false;

void play() { gameState.STATE = GAME; }
void options() { gameState.STATE = OPTIONS; }
void quit() { shouldQuit = true; }
void menu() { gameState.STATE = MAIN_MENU; }

int main(void) {
    // gameState initialization
    gameState.WINDOW_WIDTH = 1200;
    gameState.WINDOW_HEIGHT = 800;
    gameState.NAME = "Fishmania";
    gameState.STATE = MAIN_MENU;

    InitWindow(gameState.WINDOW_WIDTH, gameState.WINDOW_HEIGHT, gameState.NAME); 
    initFonts();

    // Camera
    Camera2D camera = { 0 };
    camera.target = (Vector2){ 0, 0 };
    camera.offset = (Vector2){ 0, 0 };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    // Player init
    player = initPlayer(0, 0);

    // Main menu ui
    struct Label titleLabel = initLabel(0.5f, 0.25f, "FISHMANIA", WHITE, 100.0f, sekuya);
    struct Label versionLabel = initLabel(0.05f, 0.95f, "v0.0.1", WHITE, 20.0f, chicoree);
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
            updatePlayer(&player);

            camera.target = (Vector2){ player.x + player.w/2, player.y + player.h/2};
            camera.offset = (Vector2){ GetRenderWidth() / 2, GetRenderHeight() / 2 };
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
                ClearBackground(WHITE);

                BeginMode2D(camera);

                    DrawRectangle(0, 0, 100, 100, RED);
                    drawPlayer(player);

                EndMode2D();

                DrawFPS(10, 10);
            }

        EndDrawing();
    }
}
