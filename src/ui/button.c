#include "release.h"

#include <raylib.h>

#include "../helper.h"

typedef void (*ButtonCallback)(void);

struct Button {
    float x;
    float y;
    float w;
    float h;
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
                         Color selectColor, ButtonCallback function,
                         Font font) {
    struct Button button;
    button.x = x;
    button.y = y;
    button.w = w;
    button.h = h;
    button.text = text;
    button.fontSize = fontSize;
    button.textColor = textColor;
    button.buttonColor = buttonColor;
    button.selectColor = selectColor;
    button.function = function;
    button.font = font;

    return button;
}

bool pointCollideButton(struct Button button, int x, int y) {
    Vector2 buttonPos = relativeToPixel(button.x, button.y);
    Vector2 buttonDim = relativeToPixel(button.w, button.h);

    bool validX = (buttonPos.x <= x && buttonPos.x + buttonDim.x >= x);
    bool validY = (buttonPos.y <= y && buttonPos.y + buttonDim.y >= y);

    return (validX && validY);
}

void drawButton(struct Button button, int mouseX, int mouseY) {
    Vector2 buttonPos = relativeToPixel(button.x, button.y);
    Vector2 buttonDim = relativeToPixel(button.w, button.h);

    bool isHover = pointCollideButton(button, mouseX, mouseY);
    DrawRectangle(buttonPos.x, buttonPos.y, buttonDim.x, buttonDim.y,
                  isHover ? button.selectColor : button.buttonColor);

    Vector2 dimensions = MeasureTextEx(button.font, button.text,
                                       button.fontSize * buttonDim.y, 0);

    int textPosX = (buttonDim.x / 2) - (dimensions.x / 2) + buttonPos.x;
    int textPosY = (buttonDim.y / 2) - (dimensions.y / 2) + buttonPos.y;

    Vector2 textPos = {textPosX, textPosY};

    DrawTextEx(button.font, button.text, textPos, button.fontSize * buttonDim.y,
               0, button.textColor);
}

void updateButton(struct Button *button, int mouseX, int mouseY,
                  MouseCursor *cursor) {
    bool isHover = pointCollideButton(*button, mouseX, mouseY);

    if (isHover)
        *cursor = MOUSE_CURSOR_POINTING_HAND;

    if (isHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        button->function();
    }
}
