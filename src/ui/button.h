#include "release.h"

#ifndef BUTTON_H
#define BUTTON_H

#include <raylib.h>

#include "../helper.h"

typedef void (*ButtonCallback)(void);

struct Button {
    int x;
    int y;
    int w;
    int h;
    char *text;
    Color textColor;
    float fontSize;
    Color buttonColor;
    Color selectColor;
    ButtonCallback function;
    Font font;
};

struct Button initButton(float x, float y, float w, float h, char *text,
                         float fontSize, Color textColor, Color buttonColor,
                         Color selectColor, ButtonCallback function, Font font);

void drawButton(struct Button button, int mouseX, int mouseY);

void updateButton(struct Button *button, int mouseX, int mouseY,
                  MouseCursor *cursor);

#endif
