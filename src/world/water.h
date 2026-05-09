#ifndef WATER_H

#define WATER_H

#include<raylib.h>
#include<raymath.h>
#include<stdlib.h>
#include<stdio.h>

#define COLUMN_WIDTH 2

struct WaterColumn {
    int x;
    int y;
    int w;
    int h;
    float offset;
    float velocity;
};

struct WaterArea {
    int x;
    int y;
    int w;
    int h;
    struct WaterColumn *waterColumns;
};

struct WaterArea initWaterArea(int x, int y, int w, int h);

void deInitWaterArea(struct WaterArea *waterArea);

void updateWaterArea(struct WaterArea *waterArea);

void drawWater(struct WaterArea waterArea);

#endif
