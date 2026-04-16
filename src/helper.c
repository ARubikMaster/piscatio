#include<raylib.h>

Vector2 relativeToPixel(float x, float y) {
    int screenWidth = GetRenderWidth();
    int screenHeight = GetRenderHeight();

    return (Vector2){ screenWidth*x, screenHeight*y };
}
