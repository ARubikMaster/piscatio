#include "release.h"

#ifndef HELPER_H
#define HELPER_H

#define GRAVITY 2
#define DRAG 0.05

#include <raylib.h>

Vector2 relativeToPixel(float x, float y);
bool collideRect(Rectangle rect1, Rectangle rect2);

enum ItemIDs {
    emptyID,
};

extern double currentTime;
extern char *version;
#ifndef RELEASE
extern bool devMode;
#endif
extern bool noClip;
extern bool pause;

extern int uiScale;

void updateHelper(void);

#endif
