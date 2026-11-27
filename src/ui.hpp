#pragma once
#include "raylib.h"

#include "game.hpp"

void initUI();   // Call after InitWindow, loads the hotbar icons
void unloadUI(); // Call before CloseWindow
void drawUI(Game& game);

// True when the mouse is over the hotbar, so clicks there don't also hit the map
bool mouseOverUI();
