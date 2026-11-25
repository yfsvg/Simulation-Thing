#pragma once
#include <vector>

#include "raylib.h"

// Classic 2D Perlin noise. Same seed = same map every time.
class PerlinNoise {
    public:
        explicit PerlinNoise(unsigned int seed);

        // One layer of noise, roughly in the -1 to 1 range
        float noise(float x, float y) const;

        // Several layers stacked on top of each other (big hills + smaller bumps)
        float fractal(float x, float y, int octaves, float persistence = 0.5f, float lacunarity = 2.0f) const;

    private:
        int perm[512];
};


// One piece of a contour line. Worked out once when the map is made, then just drawn.
struct ContourSegment {
    Vector2 a, b;
    bool major;
};


struct GameMap {
    float width = 10000;
    float height = 10000;

    // Each tile explored will be 25 units.
    int tileSize = 25;
    int cols = 0;
    int rows = 0;

    // Flat grid, one entry per tile. Use tileIndex() to look up a tile.
    std::vector<bool> explored;

    // Terrain height at every tile CORNER, normalized to 0..1.
    // There's one more row/column of corners than tiles, so use heightAt() to read it.
    std::vector<float> heightMap;
    Texture2D terrainTexture = {};

    // Contour segments grouped by tile: tile i has [contourTileStart[i], contourTileStart[i + 1])
    std::vector<ContourSegment> contourSegments;
    std::vector<int> contourTileStart;

    // Only re-uploaded on frames where a new tile actually got explored.
    Texture2D fogTexture = {};
    std::vector<Color> fogPixels;
    bool fogDirty = true;

    int tileIndex(int row, int col) const { return row * cols + col; }
    float heightAt(int cornerRow, int cornerCol) const { return heightMap[cornerRow * (cols + 1) + cornerCol]; }
};

// Call after InitWindow (it makes the fog texture). Change the seed for a different map.
void initMap(GameMap& map, unsigned int seed);
void markExplored(GameMap& map, Vector2 position, int vision);

void drawBG(GameMap& map, const Camera2D& camera);
