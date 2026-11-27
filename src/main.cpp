#include <cmath>
#include <vector>

#include "raylib.h"

#include "game.hpp"
#include "environment.hpp"
#include "camera.hpp"
#include "unit.hpp"
#include "ui.hpp"


// Pressing C makes units, adds them to the pile.
static void spawnUnit(Game& game) {
    game.units.push_back(unit(game.nextUnitId++, (Vector2){0, 0}));
}

static void deselectAll(Game& game) {
    for (unit& oneUnit : game.units) {
        oneUnit.selected = false;
    }
}


// Individual select: click a unit to select only that one
static void handleIndivSelect(Game& game) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), game.camera);
    deselectAll(game);
    // Units are stored in ID order, so the first hit is the lowest ID
    for (unit& oneUnit : game.units) {
        if (std::fabs(oneUnit.position.x - mouseWorld.x) < 30 &&
            std::fabs(oneUnit.position.y - mouseWorld.y) < 30) {
            oneUnit.selected = true;
            break;
        }
    }
}




// Swipe select: drag a box, everything inside it gets selected when you let go like in swipe select GD
static void handleSwipeSelect(Game& game) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        game.dragging = true;
        game.dragStart = GetMousePosition();
    }

    if (game.dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        game.dragging = false;
        Vector2 cornerA = GetScreenToWorld2D(game.dragStart, game.camera);
        Vector2 cornerB = GetScreenToWorld2D(GetMousePosition(), game.camera);
        Rectangle box = rectFromCorners(cornerA, cornerB);


        deselectAll(game);
        for (unit& oneUnit : game.units) {
            if (CheckCollisionPointRec(oneUnit.position, box)) {
                oneUnit.selected = true;
            }
        }


    }

}



static void toggleTool(Game& game, Tool tool) {
    game.currentTool = (game.currentTool == tool) ? Tool::None : tool;
    game.dragging = false;
}

// Sending units
static void handleMoveOrder(Game& game) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) return;

    Vector2 target = GetScreenToWorld2D(GetMousePosition(), game.camera);
    for (unit& oneUnit : game.units) {
        if (oneUnit.selected) {
            oneUnit.moveTo(target);
        }
    }

    //

}


static void handleInput(Game& game) {
    if (IsKeyPressed(KEY_C)) {
        spawnUnit(game);
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        deselectAll(game);
        game.dragging = false;
    }


    // number keys work like clicking the hotbar slots like in minecraft
    if (IsKeyPressed(KEY_ONE)) toggleTool(game, Tool::IndivSelect);
    if (IsKeyPressed(KEY_TWO)) toggleTool(game, Tool::SwipeSelect);


    bool overUI = mouseOverUI();
    cameraMovement(game.camera, game.map, game.currentTool == Tool::None && !overUI);
    if (overUI && !game.dragging) {
        return;
    }

    handleMoveOrder(game);

    switch (game.currentTool) {
        case Tool::IndivSelect: handleIndivSelect(game); break;
        case Tool::SwipeSelect: handleSwipeSelect(game); break;
        default: break;
    }
}





int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1200, 800, "Simulation");
    SetTargetFPS(60);

    // raylib closes the window on Escape by default, but we use Escape to deselect
    SetExitKey(KEY_NULL);

    Game game;
    initMap(game.map, 3); // Seed
    initCamera(game.camera);
    initUI();

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        handleInput(game);

        for (unit& oneUnit : game.units) {
            oneUnit.tickUpdate(deltaTime, game.units, game.map);
        }

        BeginDrawing();
        ClearBackground(Color{206, 65, 33, 105});
        // Use the normal color as the bg, just overlay the new drawing on top

        BeginMode2D(game.camera);
            drawBG(game.map, game.camera);
            for (const unit& unitToDraw : game.units) {
                unitToDraw.draw();
            }
        EndMode2D();

        // UI goes last so it sits on top of the map, in screen pixels
        drawUI(game);

        EndDrawing();
    }

    unloadUI();
    CloseWindow();

    return 0;
}