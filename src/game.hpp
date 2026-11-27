#pragma once
#include <vector>

#include "raylib.h"

#include "environment.hpp"
#include "unit.hpp"

enum class Tool {
    None,
    IndivSelect,
    SwipeSelect,
    Build,
    Edit
};


// Shared state
struct Game {
    Camera2D camera = {};
    GameMap map;
    std::vector<unit> units;

    int nextUnitId = 1;

    // Which hotbar tool is picked
    Tool currentTool = Tool::None;

    // Swipe select: where the drag started (screen pixels), and whether one is happening
    bool dragging = false;
    Vector2 dragStart = {};
};

// Turns two opposite corners (dragged in any direction) into a Rectangle
inline Rectangle rectFromCorners(Vector2 a, Vector2 b) {
    float x = (a.x < b.x) ? a.x : b.x;
    float y = (a.y < b.y) ? a.y : b.y;
    return {x, y, (a.x > b.x ? a.x - b.x : b.x - a.x), (a.y > b.y ? a.y - b.y : b.y - a.y)};
}