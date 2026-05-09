#include "water.h"
#include<raylib.h>
#include<raymath.h>
#include<stdlib.h>
#include<stdio.h>

#define COLUMN_WIDTH 2 // we are zooming out by 2 anyways

struct WaterColumn {
    int x;
    int y;
    int w;
    int h;
    float offset;
    float velocity;
};

struct WaterColumn initWaterColumn(int x, int y, int w, int h) {
    struct WaterColumn waterColumn;

    waterColumn.x = x;
    waterColumn.y = y;
    waterColumn.w = w;
    waterColumn.h = h;
    waterColumn.offset = 0.0f;
    waterColumn.velocity = 0.0f;

    return waterColumn;
}

struct WaterArea {
    int x;
    int y;
    int w;
    int h;
    struct WaterColumn *waterColumns;
};

struct WaterArea initWaterArea(int x, int y, int w, int h) {
    struct WaterArea waterArea;
    waterArea.x = x;
    waterArea.y = y;
    waterArea.w = w;
    waterArea.h = h;

    int columnCount = w/COLUMN_WIDTH;

    waterArea.waterColumns = malloc(columnCount * sizeof(struct WaterColumn));
    if (waterArea.waterColumns == NULL) {
        printf("FAILED TO INITIALIZE WATER COLUMNS");
        return waterArea;
    }

    for (int i=0; i < columnCount; i++) {
       waterArea.waterColumns[i] = initWaterColumn(x + i*COLUMN_WIDTH, waterArea.y, COLUMN_WIDTH, waterArea.h); 
    }

    for (int i = w/4-100; i < w/4+100; i++) {
        struct WaterColumn *waterColumn = &waterArea.waterColumns[i];
        waterColumn->velocity = -20;
    }

    return waterArea;
}

void deInitWaterArea(struct WaterArea *waterArea) {
    free(waterArea->waterColumns);
    waterArea->waterColumns = NULL;
}

void updateWaterArea(struct WaterArea *waterArea) {
    int columnCount = waterArea->w/COLUMN_WIDTH;

    float k = 0.025f; // constant
    float d = 0.025f; // dampening
    float spread = 0.5f; // do not go past 0.5f

    for (int i = 0; i < columnCount; i++) {
        struct WaterColumn *waterColumn = &waterArea->waterColumns[i];

        float x = waterColumn->offset;
        float acceleration = -k * x - d*waterColumn->velocity;

        waterColumn->velocity += acceleration;
        waterColumn->offset += waterColumn->velocity;
    }

    float leftDeltas[columnCount];
    float rightDeltas[columnCount];

    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < columnCount; i++) {
            struct WaterColumn *wC = &waterArea->waterColumns[i];
            if (i > 0) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i-1];
                leftDeltas[i] = spread * ((wC->offset) - (dWC->offset));
                dWC->velocity += leftDeltas[i];
            }
            if (i < columnCount - 1) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i+1];
                rightDeltas[i] = spread * ((wC->offset) - (dWC->offset));
                dWC->velocity += rightDeltas[i];
            }
        }
        for (int i = 0; i < columnCount; i++) {
            if (i > 0) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i-1];
                dWC->offset += leftDeltas[i];
            }
            if (i < columnCount-1) {
                struct WaterColumn *dWC = &waterArea->waterColumns[i+1];
                dWC->offset += rightDeltas[i];
            }
        }
    }
}

void drawWater(struct WaterArea waterArea) {
    int columnCount = waterArea.w/COLUMN_WIDTH;

    for (int i = 0; i < columnCount; i++) {
        struct WaterColumn waterColumn = waterArea.waterColumns[i];

        DrawRectangle(waterArea.x + COLUMN_WIDTH*i, waterArea.y - waterColumn.offset, 
                COLUMN_WIDTH, waterArea.h + waterColumn.offset, BLUE);
    }
}
