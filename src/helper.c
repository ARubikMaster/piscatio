#include "release.h"

#include <raylib.h>
#include "world/mapelement.h"

#define GRAVITY 2
#define DRAG 0.05

Vector2 relativeToPixel(float x, float y) {
    int screenWidth = GetRenderWidth();
    int screenHeight = GetRenderHeight();

    return (Vector2){screenWidth * x, screenHeight * y};
}

bool collideRect(Rectangle rect1, Rectangle rect2) {
    if (rect1.x + rect1.width <= rect2.x)
        return false;
    if (rect1.x >= rect2.x + rect2.width)
        return false;
    if (rect1.y + rect1.height <= rect2.y)
        return false;
    if (rect1.y >= rect2.y + rect2.height)
        return false;

    return true;
}

enum ItemIDs {
    emptyID,
};

double currentTime = 0;
char *version = "v0.5.1 (ALPHA)";
#ifndef RELEASE
bool devMode = true;
#endif
bool noClip = false;
bool pause = false;

int uiScale = 1;

void updateHelper(void) { currentTime = GetTime(); }
