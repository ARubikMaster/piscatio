#include "release.h"

#include <raylib.h>

struct MapElement {
    Texture texture;
    int x;
    int y;
    int z_order;
    bool active;
};

struct MapElement initMapElement(Texture texture, int x, int y, int z_order) {
    struct MapElement mapElement;

    mapElement.texture = texture;
    mapElement.x = x;
    mapElement.y = y;
    mapElement.z_order = z_order;
    mapElement.active = true;
    
    return mapElement;
}

void drawMapElement(struct MapElement mapElement) {
    DrawTexture(mapElement.texture, mapElement.x, mapElement.y, WHITE);
}

int compareByZ(const void *a, const void* b) {
    return (((struct MapElement*)a)->z_order - ((struct MapElement*)b)->z_order);
}
