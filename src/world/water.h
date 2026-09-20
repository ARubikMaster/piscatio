#include "release.h"

#ifndef WATER_H

#define WATER_H

#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>

#define COLUMN_WIDTH 4 // we are zooming out by 2 anyways

struct WaterColumn {
    int x;
    int y;
    int w;
    int h;
    float offset;
    float velocity;
    float animOffset;
};

struct WaterArea {
    int x;
    int y;
    int w;
    int h;
    struct WaterColumn *waterColumns;
    bool active;
};

struct WaterArea initWaterArea(int x, int y, int w, int h);

void deInitWaterArea(struct WaterArea *waterArea);

void updateWaterArea(struct WaterArea *waterArea);

void drawWater(struct WaterArea waterArea);

void splashWater(struct WaterArea *waterArea, int x, int w, int f);

Rectangle collideFromArea(struct WaterArea waterArea);

#endif
