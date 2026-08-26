#include "inventory.h"
#include <raylib.h>

#include "../helper.h"

#define WIDTH 4
#define HEIGHT 3

#define SLOT_SIZE 80
#define SLOT_SPACING 14

Texture slotTexture;

struct Item {
    char *name;
    int count;
    int ID;
};

struct Item initItem(char *name, int count, int ID) {
    struct Item item;
    item.name = name;
    item.count = count;
    item.ID = ID;

    return item;
}

struct Inventory {
    struct Item slots[WIDTH * HEIGHT];
    bool visible;
};

struct Inventory initInventory() {
    struct Inventory inventory;

    struct Item empty =
        initItem("[null]", 0, emptyID); // yes that is a murder drones reference

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        inventory.slots[i] = empty;
    }

    inventory.visible = false;

    slotTexture = LoadTexture("assets/art/ui/inventory.png");

    return inventory;
}

void inventoryAddItem(struct Inventory *inventory, struct Item item,
                      int index) { // if index is -1, it auto-places it
    if (index == -1) {
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            if (inventory->slots[i].ID == emptyID) {
                inventory->slots[i] = item;
                return;
            }
        }
    }

    inventory->slots[index] = item;
}

void drawInventory(struct Inventory inventory) {
    if (!inventory.visible)
        return;

    int screenWidth = GetRenderWidth();
    int screenHeight = GetRenderHeight();

    int startX = screenWidth / 2 -
                 uiScale * ((SLOT_SIZE * (float)WIDTH / 2.0f) -
                            (SLOT_SPACING * ((float)WIDTH / 2.0f - 1)));
    int startY = screenHeight / 2 -
                 uiScale * ((SLOT_SIZE * (float)HEIGHT / 2.0f) -
                            (SLOT_SPACING * ((float)HEIGHT / 2.0f - 1)));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // DrawRectangle(startX + x*(SLOT_SIZE+SLOT_SPACING), startY +
            // y*(SLOT_SIZE+SLOT_SPACING),
            //         SLOT_SIZE * uiScale, SLOT_SIZE * uiScale, (Color){100,
            //         100, 100, 255});
            DrawTextureEx(slotTexture,
                          (Vector2){startX + x * (SLOT_SIZE + SLOT_SPACING) * uiScale,
                                    startY + y * (SLOT_SIZE + SLOT_SPACING) * uiScale},
                          0.0f, (float)uiScale, WHITE);
        }
    }
}
