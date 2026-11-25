#include <cmath>
#include <vector>

#include "raylib.h"

#include "game.hpp"
#include "environment.hpp"
#include "camera.hpp"
#include "unit.hpp"


bool selectingOrNo;

// Pressing C makes units, adds them to the pile.
// Hold 2 / 3 / 4 while pressing C to pick the type (see allUnitTypes), otherwise its a scout.

static void spawnUnit(Game& game) {
    game.units.push_back(unit(game.nextUnitId++, (Vector2){0, 0}));
}


static void handleInput(Game& game) {
    
    if (IsKeyPressed(KEY_C)) {
        spawnUnit(game);
    }

    if (IsKeyPressed(KEY_Z)) {
        selectingOrNo = !selectingOrNo;
    }

    // Clicking on a unit and not in pan/zoom mode, if we're within a certain radius of some units then it picks the lowest value one
    // Works similar to geometry dash selection
    if (selectingOrNo) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), game.camera);

            // Only select the first ID unit to pick one
            // dont clear because you're supposed to be able to select more than one.
            for (unit& oneUnit : game.units) {
                if (std::fabs(oneUnit.position.x - mouseWorld.x) < 30 &&
                    std::fabs(oneUnit.position.y - mouseWorld.y) < 30) {
                    oneUnit.selected = true;
                    break;

                }

            }
        }
    } else {
        cameraMovement(game.camera, game.map);
    }
}





int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1200, 800, "Simulation");
    SetTargetFPS(60);

    Game game;
    initMap(game.map, 3); // Seed
    initCamera(game.camera);

    selectingOrNo = false;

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

        EndDrawing();
    }

    CloseWindow();

    return 0;
}