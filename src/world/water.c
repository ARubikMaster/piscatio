#include "release.h"

#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>

#include "../helper.h"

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

struct WaterColumn initWaterColumn(int x, int y, int w, int h) {
    struct WaterColumn waterColumn;

    waterColumn.x = x;
    waterColumn.y = y;
    waterColumn.w = w;
    waterColumn.h = h;
    waterColumn.offset = 0.0f;
    waterColumn.velocity = 0.0f;
    waterColumn.animOffset = sin(((double)(x) + currentTime) / 10);

    return waterColumn;
}

struct WaterArea {
    int x;
    int y;
    int w;
    int h;
    struct WaterColumn *waterColumns;
    bool active;
};

struct WaterArea initWaterArea(int x, int y, int w, int h) {
    struct WaterArea waterArea;
    waterArea.x = x;
    waterArea.y = y;
    waterArea.w = w;
    waterArea.h = h;
    waterArea.active = true;

    int columnCount = w / COLUMN_WIDTH;

    waterArea.waterColumns = malloc(columnCount * sizeof(struct WaterColumn));
    if (waterArea.waterColumns == NULL) {
        printf("FAILED TO INITIALIZE WATER COLUMNS");
        return waterArea;
    }

    for (int i = 0; i < columnCount; i++) {
        waterArea.waterColumns[i] = initWaterColumn(
            x + i * COLUMN_WIDTH, waterArea.y, COLUMN_WIDTH, waterArea.h);
    }

    return waterArea;
}

void deInitWaterArea(struct WaterArea *waterArea) {
    free(waterArea->waterColumns);
    waterArea->waterColumns = NULL;
}

void updateWaterArea(struct WaterArea *waterArea) {
    int columnCount = waterArea->w / COLUMN_WIDTH;

    float k = 0.025f;    // constant
    float d = 0.025f;    // dampening
    float spread = 0.5f; // do not go past 0.5f

    for (int i = 0; i < columnCount; i++) {
        struct WaterColumn *waterColumn = &waterArea->waterColumns[i];

        float x = waterColumn->offset;
        float acceleration = -k * x - d * waterColumn->velocity;

        waterColumn->velocity += acceleration;
        waterColumn->offset += waterColumn->velocity;
        waterColumn->animOffset =
            sin(((double)(waterColumn->x)) / 8 - currentTime * 5) * 3;
    }

    float leftDeltas[columnCount];
    float rightDeltas[columnCount];

    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < columnCount; i++) {
            struct WaterColumn *wC = &waterArea->waterColumns[i];
            if (i > 0) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i - 1];
                leftDeltas[i] = spread * ((wC->offset) - (dWC->offset));
                dWC->velocity += leftDeltas[i];
            }
            if (i < columnCount - 1) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i + 1];
                rightDeltas[i] = spread * ((wC->offset) - (dWC->offset));
                dWC->velocity += rightDeltas[i];
            }
        }
        for (int i = 0; i < columnCount; i++) {
            if (i > 0) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i - 1];
                dWC->offset += leftDeltas[i];
            }
            if (i < columnCount - 1) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i + 1];
                dWC->offset += rightDeltas[i];
            }
        }
    }
}

void drawWater(struct WaterArea waterArea) {
    int columnCount = waterArea.w / COLUMN_WIDTH;

    for (int i = 0; i < columnCount; i++) {
        struct WaterColumn waterColumn = waterArea.waterColumns[i];

        DrawRectangle(waterArea.x + COLUMN_WIDTH * i,
                      waterArea.y - waterColumn.offset + waterColumn.animOffset,
                      COLUMN_WIDTH,
                      waterArea.h + waterColumn.offset - waterColumn.animOffset,
                      (Color){32, 159, 210, 255});
        DrawRectangle(waterArea.x + COLUMN_WIDTH * i,
                      waterArea.y - waterColumn.offset + waterColumn.animOffset,
                      COLUMN_WIDTH, 8, (Color){255, 255, 255, 255});
    }
}

void splashWater(struct WaterArea *waterArea, int x, int w, int f) {
    int columnCount = waterArea->w / COLUMN_WIDTH;

    for (int i = 0; i < columnCount; i++) {
        if (i < x / COLUMN_WIDTH)
            continue;
        if (i > (x + w) / COLUMN_WIDTH)
            continue;

        struct WaterColumn *column = &waterArea->waterColumns[i];

        if (abs(f) > abs((int)column->velocity))
            column->velocity = -f;
    }
}

bool isCollide(struct WaterArea waterArea, Rectangle rect) {
    if (rect.x + rect.width < waterArea.x)
        return false;
    if (rect.x > waterArea.w + waterArea.w)
        return false;
    if (rect.y + rect.height < waterArea.y)
        return false;
    if (rect.y > waterArea.y + waterArea.w)
        return false;

    return true;
}

Rectangle collideFromArea(struct WaterArea waterArea) {
    Rectangle rect;
    rect.x = waterArea.x;
    rect.y = waterArea.y + 100;
    rect.width = waterArea.w;
    rect.height = waterArea.h - 100;

    return rect;
}
