#include "release.h"

#include <math.h>
#include <raylib.h>

#include "../helper.h"

typedef void (*ButtonCallback)(void);

struct Label {
    float x;
    float y;
    char *text;
    Color textColor;
    float fontSize;
    Font font;
};

struct Label initLabel(float x, float y, char *text, Color textColor,
                       float fontSize, Font font) {
    struct Label label;

    label.x = x;
    label.y = y;
    label.text = text;
    label.textColor = textColor;
    label.fontSize = fontSize;
    label.font = font;

    return label;
}

void drawLabel(struct Label label) {
    const float idealHeight = 800.0f;

    float scale = (float)GetRenderHeight() / idealHeight;

    float fontSize = label.fontSize * scale;

    Vector2 dimensions = MeasureTextEx(label.font, label.text, fontSize, 0);

    Vector2 pixelPosition = relativeToPixel(label.x, label.y);

    Vector2 textPos = {pixelPosition.x - dimensions.x / 2,
                       pixelPosition.y - dimensions.y / 2};

    DrawTextEx(label.font, label.text, textPos, fontSize, 0, label.textColor);
}
