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
    int inventoryWidth =
        uiScale * ((WIDTH * SLOT_SIZE + (WIDTH - 1) * SLOT_SPACING));
    int inventoryHeight =
        uiScale * ((HEIGHT * SLOT_SIZE + (HEIGHT - 1) * SLOT_SPACING));

    int startX = screenWidth / 2 - inventoryWidth / 2;
    int startY = screenHeight / 2 - inventoryHeight / 2;

    DrawRectangleRounded((Rectangle){startX - 10 * uiScale,
                                     startY - 10 * uiScale,
                                     inventoryWidth + 20 * uiScale,
                                     inventoryHeight + 20 * uiScale},
                         0.2f, 10, (Color){158, 137, 103, 255});
    DrawRectangleRoundedLinesEx(
        (Rectangle){startX - 10 * uiScale, startY - 10 * uiScale,
                    inventoryWidth + 20 * uiScale,
                    inventoryHeight + 20 * uiScale},
        0.2f, 10, 10 * uiScale, (Color){89, 68, 34, 255});
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // DrawTextureEx(
            //     slotTexture,
            //     (Vector2){startX + x * (SLOT_SIZE + SLOT_SPACING) * uiScale,
            //               startY + y * (SLOT_SIZE + SLOT_SPACING) * uiScale},
            //     0.0f, (float)uiScale, WHITE);
            DrawRectangleRoundedLinesEx(
                (Rectangle){startX + x * (SLOT_SIZE + SLOT_SPACING * uiScale),
                            startY + y * (SLOT_SIZE + SLOT_SPACING * uiScale),
                                          SLOT_SIZE * uiScale,
                                          SLOT_SIZE * uiScale},
                0.4f, 5, 3*uiScale, (Color){89, 68, 34, 255});
        }
    }
}
