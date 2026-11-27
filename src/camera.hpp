#pragma once
#include "raylib.h"

#include "environment.hpp"

void initCamera(Camera2D& camera);
// allowDragPan: false while a hotbar tool is using the mouse. Keys and zoom always work
void cameraMovement(Camera2D& camera, const GameMap& map, bool allowDragPan);