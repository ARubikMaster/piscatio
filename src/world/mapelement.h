#include "release.h"

#ifndef MAPELEMENT_H
#define MAPELEMENT_H

#include <raylib.h>

struct MapElement {
    Texture texture;
    int x;
    int y;
    int z_order;
    bool active;
};

struct MapElement initMapElement(Texture texture, int x, int y, int z_order);

void drawMapElement(struct MapElement mapElement);

int compareByZ(const void *a, const void* b);

#endif
