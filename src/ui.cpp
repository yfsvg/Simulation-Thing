#include <cmath>

#include "raylib.h"

#include "game.hpp"
#include "ui.hpp"

// Hotbar layout, in screen pixels
static const int slotCount = 4;
static const float slotSize = 64.0f;
static const float slotGap = 8.0f;
static const float bottomMargin = 16.0f;

// Contains the four icons and options, in this order. Located down below, on the bottom side
/*
    1. indivSelect.png: Individual selection. Select one, and all the others unselect.
    2. swipeSelect.png: Camera stops panning in accordance to dragging, although you can still use keys or trackpad swiping.
    3. build.png: The grid appears, and you can place down stuff. Not functional now.
    4. edit.png: the grid appears again, and you can edit stuff that already exists
*/
static const Tool slotTools[slotCount] = {Tool::IndivSelect, Tool::SwipeSelect, Tool::Build, Tool::Edit};
static const char* slotIconPaths[slotCount] = {
    "assets/icons/indivSelect.png",
    "assets/icons/swipeSelect.png",
    "assets/icons/build.png",
    "assets/icons/edit.png"
};
static Texture2D slotIcons[slotCount];




// only the two selection tools work for now
bool slotEnabled(int slot) {
    if (slotTools[slot] == Tool::IndivSelect || slotTools[slot] == Tool::SwipeSelect) {
        return true;
    }
    return false;
}

// where a slot sits on screen, worked out every frame so it stays centered when the window is resized
Rectangle slotRect(int slot) {
    float totalWidth = slotCount * slotSize + (slotCount - 1) * slotGap;
    float startX = (GetScreenWidth() - totalWidth) / 2.0f;
    float startY = GetScreenHeight() - slotSize - bottomMargin;

    Rectangle slotBox = { startX + slot * (slotSize + slotGap), startY, slotSize, slotSize };
    return slotBox;
    
}






void initUI() {
    for (int i = 0; i < slotCount; i++) {
        slotIcons[i] = LoadTexture(slotIconPaths[i]);
        SetTextureFilter(slotIcons[i], TEXTURE_FILTER_POINT);
    }
}

void unloadUI() {
    for (int i = 0; i < slotCount; i++) {
        UnloadTexture(slotIcons[i]);
    }
}

bool mouseOverUI() {
    for (int i = 0; i < slotCount; i++) {
        if (CheckCollisionPointRec(GetMousePosition(), slotRect(i))) {
            return true;
        }
    }
    return false;
}



void drawHotbar(Game& game) {
    for (int i = 0; i < slotCount; i++) {
        Rectangle slotBox = slotRect(i);
        bool hovered = CheckCollisionPointRec(GetMousePosition(), slotBox);
        bool active = (game.currentTool == slotTools[i]);

        // clicking a working slot picks that tool, clicking it again puts it away
        if (hovered && slotEnabled(i) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (active) {
                game.currentTool = Tool::None;
            } else {
                game.currentTool = slotTools[i];
            }
            game.dragging = false;
            active = !active;
        }

        if (active) {
            DrawRectangleRec(slotBox, Fade(WHITE, 0.35f));
            DrawRectangleLinesEx(slotBox, 2, WHITE);
        } else if (hovered && slotEnabled(i)) {
            DrawRectangleRec(slotBox, Fade(WHITE, 0.2f));
            DrawRectangleLinesEx(slotBox, 2, Fade(WHITE, 0.3f));
        } else {
            DrawRectangleRec(slotBox, Fade(BLACK, 0.47f));
            DrawRectangleLinesEx(slotBox, 2, Fade(WHITE, 0.3f));
        }

        // icon is as big as it can be inside the padding without stretching, then centered (like css contain)
        Texture2D icon = slotIcons[i];
        float iconPadding = 8.0f;
        float iconBoxSize = slotBox.width - iconPadding * 2;
        float iconScale = fminf(iconBoxSize / icon.width, iconBoxSize / icon.height);
        float iconWidth = icon.width * iconScale;
        float iconHeight = icon.height * iconScale;

        Rectangle iconSource = { 0, 0, (float)icon.width, (float)icon.height };
        Rectangle iconDestination = {
            slotBox.x + (slotBox.width - iconWidth) / 2.0f,
            slotBox.y + (slotBox.height - iconHeight) / 2.0f,
            iconWidth,
            iconHeight
        };

        // tools that don't work yet are faded out
        if (slotEnabled(i)) {
            DrawTexturePro(icon, iconSource, iconDestination, {0, 0}, 0, WHITE);
        } else {
            DrawTexturePro(icon, iconSource, iconDestination, {0, 0}, 0, Fade(WHITE, 0.27f));
        }
    }
}




// the see-through box while swipe selecting
void drawSelectionBox(const Game& game) {
    if (game.dragging) {
        Rectangle selectionBox = rectFromCorners(game.dragStart, GetMousePosition());
        DrawRectangleRec(selectionBox, Fade(WHITE, 0.15f));
        DrawRectangleLinesEx(selectionBox, 1, WHITE);
    }
}

void drawSidebar() {
    // Provides info for what you are selecting. If nothing is selected, then it eases out of the screen using an X variable

    // If you're selecting a unit, it shows you the battery (HP left on it), name, ugprades, etc.
    // There will be options for selecting a building but not there yet
}



void drawUI(Game& game) {
    drawSelectionBox(game);
    drawHotbar(game);
    drawSidebar();
}