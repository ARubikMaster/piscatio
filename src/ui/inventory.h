#include "release.h"

#ifndef INVENTORY_H
#define INVENTORY_H

#include <raylib.h>

#include "../helper.h"

#define WIDTH 4
#define HEIGHT 3

#define SLOT_SIZE 80
#define SLOT_SPACING 14

struct Item {
    char *name;
    int count;
    int ID;
};

struct Item initItem(char *name, int count, int ID);

struct Inventory {
    struct Item slots[WIDTH * HEIGHT];
    bool visible;
};

struct Inventory initInventory();

void inventoryAddItem(struct Inventory *inventory, struct Item item, int index); // if index is -1, it auto-places it

void drawInventory(struct Inventory inventory);

#endif
