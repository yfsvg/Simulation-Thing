// There will be a constant risk of breakdown, an incredibly small chance for each bot every few ticks.
// Going through slopes or rough environment will speed up the breakdown process by just increasing risk to simulate bots falling over and stuff


// Certain areas dicated by perlin noise will be sloped upwards or downwards. 
// There will be a separate map that determines the rockiness and sandiness of certain areas like minecraft biomes, each coming with their own risks.

#include <vector>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

#include "raylib.h"

#include "environment.hpp"

// Contour settings
static const float contourInterval = 0.05f; // height difference between two lines (heights go 0..1)
static const int majorLineEvery = 5; // every Nth line is drawn thicker, like on a real topo map


// lines are black, transparent behind the red/gradient martian bg
static const Color minorLineColor = {0, 0, 0, 60};
static const Color majorLineColor = {0, 0, 0, 110};

static const Color terrainLow = {163, 42, 32, 255};
static const Color terrainMid = {206, 65, 33, 255};
static const Color terrainHigh = {247, 118, 34, 255};
static const int terrainSteps = 9;




// Generating perlin noise for contour lines for the player
PerlinNoise::PerlinNoise(unsigned int seed) {

    std::iota(perm, perm + 256, 0);
    std::mt19937 gen(seed);
    std::shuffle(perm, perm + 256, gen);
    for (int i = 0; i < 256; i++) {
        perm[256 + i] = perm[i];

    }
}



// Smooths the blend between grid points so you don't see the grid in the noise
static float fade(float t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static float lerpf(float a, float b, float t) {
    return a + t * (b - a);
}


// Picks one of 8 directions from the hash and dots it with the offset (x, y)
static float grad(int hash, float x, float y) {
    switch (hash & 7) {
        case 0: return  x + y;
        case 1: return -x + y;
        case 2: return  x - y;
        case 3: return -x - y;
        case 4: return  x;
        case 5: return -x;
        case 6: return  y;
        default: return -y;
    }
}




float PerlinNoise::noise(float x, float y) const {
    // Find grid location
    int xi = (int)std::floor(x) & 255;
    int yi = (int)std::floor(y) & 255;

    float xf = x - std::floor(x);
    float yf = y - std::floor(y);

    float u = xf * xf * xf * (xf * (xf * 6.0f - 15.0f) + 10.0f);
    float v = yf * yf * yf * (yf * (yf * 6.0f - 15.0f) + 10.0f);


    // Hash each corner of the square
    int aa = perm[perm[xi] + yi];
    int ab = perm[perm[xi] + yi + 1];
    int ba = perm[perm[xi + 1] + yi];
    int bb = perm[perm[xi + 1] + yi + 1];


    // blending evrey grid arrow together
    float top = lerpf(grad(aa, xf, yf), grad(ba, xf - 1.0f, yf), u);
    float bottom = lerpf(grad(ab, xf, yf - 1.0f), grad(bb, xf - 1.0f, yf - 1.0f), u);
    return lerpf(top, bottom, v);
}



float PerlinNoise::fractal(float x, float y, int octaves, float persistence, float lacunarity) const {
    float total = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    float maxAmplitude = 0.0f;

    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, y * frequency) * amplitude;
        maxAmplitude += amplitude;
        amplitude *= persistence; // each layer is weaker and 
        frequency *= lacunarity; // 
    }

    return total / maxAmplitude;
}






static void buildHeightMap(GameMap& map, unsigned int seed) {
    PerlinNoise perlin(seed);

    // Defines how big the hills are. one noise cell is the same as featureSize world units.
    const float featureSize = 2500.0f;
    const int octaves = 5;

    
    int cornerCols = map.cols + 1;
    int cornerRows = map.rows + 1;
    map.heightMap.assign(cornerRows * cornerCols, 0.0f);


    for (int row = 0; row < cornerRows; row++) {
        for (int col = 0; col < cornerCols; col++) {
            float worldX = col * map.tileSize - map.width * 0.5f;
            float worldY = row * map.tileSize - map.height * 0.5f;
            map.heightMap[row * cornerCols + col] = perlin.fractal(worldX / featureSize, worldY / featureSize, octaves);
        }
    }


    // Stretch the result so the lowest point is 0 and the highest is 1
    auto [lowest, highest] = std::minmax_element(map.heightMap.begin(), map.heightMap.end());
    float low = *lowest;
    float range = std::max(*highest - low, 0.0001f);
    for (float& h : map.heightMap) {
        h = (h - low) / range;
    }
}






// Marching squares for contour lines drawing
static Vector2 edgeCrossing(Vector2 posA, float a, Vector2 posB, float b, float level) {
    float t = (level - a) / (b - a);
    return { posA.x + (posB.x - posA.x) * t, posA.y + (posB.y - posA.y) * t };
}
// works out the bit of every contour line that passes through one tile
static void buildTileContours(GameMap& map, int row, int col) {
    float x0 = col * map.tileSize - map.width * 0.5f;
    float y0 = row * map.tileSize - map.height * 0.5f;
    float x1 = x0 + map.tileSize;
    float y1 = y0 + map.tileSize;

    Vector2 posTL = {x0, y0}, posTR = {x1, y0}, posBR = {x1, y1}, posBL = {x0, y1};
    float hTL = map.heightAt(row, col);
    float hTR = map.heightAt(row, col + 1);
    float hBR = map.heightAt(row + 1, col + 1);
    float hBL = map.heightAt(row + 1, col);

    float lowest = std::min({hTL, hTR, hBR, hBL});
    float highest = std::max({hTL, hTR, hBR, hBL});


    // Only check the levels that actually fall inside this tile's height range
    int firstLevel = (int)std::ceil(lowest / contourInterval);
    int lastLevel = (int)std::floor(highest / contourInterval);


    for (int levelIndex = std::max(firstLevel, 1); levelIndex <= lastLevel; levelIndex++) {
        float level = levelIndex * contourInterval;

        // Find where the line crosses each edge (top, right, bottom, left)
        Vector2 crossings[4];
        int count = 0;
        if ((hTL < level) != (hTR < level)) crossings[count++] = edgeCrossing(posTL, hTL, posTR, hTR, level);
        if ((hTR < level) != (hBR < level)) crossings[count++] = edgeCrossing(posTR, hTR, posBR, hBR, level);
        if ((hBR < level) != (hBL < level)) crossings[count++] = edgeCrossing(posBR, hBR, posBL, hBL, level);
        if ((hBL < level) != (hTL < level)) crossings[count++] = edgeCrossing(posBL, hBL, posTL, hTL, level);

        bool isMajor = (levelIndex % majorLineEvery == 0);

        if (count == 2) {
            map.contourSegments.push_back({crossings[0], crossings[1], isMajor});

        } else if (count == 4) {
            // Saddle fix: opposite corners are high, the other two are low. Use the middle
            // height to decide which way the two lines bend so they don't cross each other.
            float center = (hTL + hTR + hBR + hBL) * 0.25f;
            if ((center < level) == (hTL < level)) {
                map.contourSegments.push_back({crossings[0], crossings[1], isMajor});
                map.contourSegments.push_back({crossings[2], crossings[3], isMajor});
            } else {
                map.contourSegments.push_back({crossings[0], crossings[3], isMajor});
                map.contourSegments.push_back({crossings[1], crossings[2], isMajor});
            }
        }
    }
}



static void buildContours(GameMap& map) {
    map.contourSegments.clear();
    map.contourTileStart.assign(map.rows * map.cols + 1, 0);
    for (int row = 0; row < map.rows; row++) {
        for (int col = 0; col < map.cols; col++) {
            map.contourTileStart[map.tileIndex(row, col)] = (int)map.contourSegments.size();
            buildTileContours(map, row, col);
        }
    }
    map.contourTileStart.back() = (int)map.contourSegments.size();
}


static Color mixColor(Color a, Color b, float t) {
    return {
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        255
    };
}

// Height 0..1 in, flat band colour out
static Color terrainColor(float height01) {
    // Snap to the nearest of terrainSteps evenly spaced values: -1, -0.75, ..., 0, ..., 1
    int step = (int)std::round(height01 * (terrainSteps - 1));
    float h = (float)step / (terrainSteps - 1) * 2.0f - 1.0f;

    // Below 0 mix between low and mid, above 0 between mid and high
    if (h < 0.0f) return mixColor(terrainLow, terrainMid, h + 1.0f);
    return mixColor(terrainMid, terrainHigh, h);
}

static void buildTerrainTexture(GameMap& map) {
    std::vector<Color> pixels(map.rows * map.cols);

    for (int row = 0; row < map.rows; row++) {
        for (int col = 0; col < map.cols; col++) {
            // A tile's height is the average of its 4 corners

        

            float h = (map.heightAt(row, col) + map.heightAt(row, col + 1) +
                       map.heightAt(row + 1, col) + map.heightAt(row + 1, col + 1)) * 0.25f;
            pixels[map.tileIndex(row, col)] = terrainColor(h);
        }
    }

    Image image = {pixels.data(), map.cols, map.rows, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    map.terrainTexture = LoadTextureFromImage(image);
    SetTextureFilter(map.terrainTexture, TEXTURE_FILTER_POINT); // hard edges between bands
}





void initMap(GameMap& map, unsigned int seed) {
    map.cols = (int)(map.width / map.tileSize);
    map.rows = (int)(map.height / map.tileSize);
    map.explored.assign(map.rows * map.cols, false);

    buildHeightMap(map, seed);
    buildContours(map);
    buildTerrainTexture(map);

    // Fog texture starts fully dark, gets filled in properly on the first drawBG
    Image fogImage = GenImageColor(map.cols, map.rows, BLANK);
    map.fogTexture = LoadTextureFromImage(fogImage);
    UnloadImage(fogImage);
    SetTextureFilter(map.fogTexture, TEXTURE_FILTER_POINT);
    map.fogPixels.assign(map.rows * map.cols, BLANK);
    map.fogDirty = true;
}



// mark newly wandered areas as explored with a radius of vision tiles
void markExplored(GameMap& map, Vector2 position, int vision) {
    int centerCol = (int)((position.x + map.width * 0.5f) / map.tileSize);
    int centerRow = (int)((position.y + map.height * 0.5f) / map.tileSize);

    for (int row = std::max(0, centerRow - vision); row <= std::min(map.rows - 1, centerRow + vision); ++row) {
        for (int col = std::max(0, centerCol - vision); col <= std::min(map.cols - 1, centerCol + vision); ++col) {

            int dx = col - centerCol;
            int dy = row - centerRow;
            int tile = map.tileIndex(row, col);

            if (dx * dx + dy * dy <= vision * vision && !map.explored[tile]) {
                map.explored[tile] = true;
                map.fogDirty = true;
            }
        }
    }
}


void drawBG(GameMap& map, const Camera2D& camera) {
    DrawTexturePro(map.terrainTexture, {0, 0, (float)map.cols, (float)map.rows},
                   {-map.width * 0.5f, -map.height * 0.5f, map.width, map.height}, {0, 0}, 0, WHITE);


    // Only draw the part of the map that's actually on screen.
    // Convert the screen corners into world space, then clamp to the map edges.
    Vector2 viewTopLeft = GetScreenToWorld2D({0, 0}, camera);
    Vector2 viewBottomRight = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, camera);

    float minX = std::max(viewTopLeft.x, map.width * -0.5f);
    float maxX = std::min(viewBottomRight.x, map.width * 0.5f);
    float minY = std::max(viewTopLeft.y, map.height * -0.5f);
    float maxY = std::min(viewBottomRight.y, map.height * 0.5f);

    // Visible range of tiles
    int firstCol = std::max(0, (int)((minX + map.width * 0.5f) / map.tileSize));
    int lastCol = std::min(map.cols - 1, (int)((maxX + map.width * 0.5f) / map.tileSize));
    int firstRow = std::max(0, (int)((minY + map.height * 0.5f) / map.tileSize));
    int lastRow = std::min(map.rows - 1, (int)((maxY + map.height * 0.5f) / map.tileSize));

    // Divide by zoom so lines stay the same thickness on screen at any zoom level.
    // When zoomed far out the thin lines just turn into noise, so only the major ones are drawn.
    float lineThickness = 1.0f / camera.zoom;

    for (int row = firstRow; row <= lastRow; row++) {
        for (int col = firstCol; col <= lastCol; col++) {

            int tile = map.tileIndex(row, col);

            for (int i = map.contourTileStart[tile]; i < map.contourTileStart[tile + 1]; i++) {
                const ContourSegment& seg = map.contourSegments[i];

                if (seg.major) DrawLineEx(seg.a, seg.b, lineThickness * 1.5f, majorLineColor);
                else {
                    DrawLineEx(seg.a, seg.b, lineThickness, minorLineColor);
                    // How do we blur?
                }
            }
        }
    }



    // Darken unexplored tiles with the fog
    if (map.fogDirty) {
        for (int i = 0; i < map.rows * map.cols; i++) {
            map.fogPixels[i] = map.explored[i] ? BLANK : Color{0, 0, 0, 100};
        }
        UpdateTexture(map.fogTexture, map.fogPixels.data());
        map.fogDirty = false;
    }
    DrawTexturePro(map.fogTexture, {0, 0, (float)map.cols, (float)map.rows},
                   {-map.width * 0.5f, -map.height * 0.5f, map.width, map.height}, {0, 0}, 0, WHITE);

    // Draw center
    DrawRectangle(-10, -10, 20, 20, WHITE);
}
