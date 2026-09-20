#include "release.h"

#ifndef LABEL_H
#define LABEL_H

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
                       float fontSize, Font font);

void drawLabel(struct Label label);

#endif
