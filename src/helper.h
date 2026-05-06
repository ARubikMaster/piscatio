#ifndef HELPER_H
#define HELPER_H

#include<raylib.h>

Vector2 relativeToPixel(float x, float y);
bool collideRect(Rectangle rect1, Rectangle rect2);

extern double currentTime;
extern char *version;
extern bool devMode;

void updateHelper(void);

#endif
