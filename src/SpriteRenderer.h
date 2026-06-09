#pragma once
#include "raylib.h"
#include "Palette.h"
#include <vector>
#include <string>

// [LAYER: PLUMBING] — SpriteRenderer: pixel-perfect sprite drawing on the 160x160 canvas
struct SpriteRenderer {

    // Chunky pixel shapes
    static void drawPixel(int x, int y, Color c);
    static void drawRect(int x, int y, int w, int h, Color c);
    static void drawRectOutline(int x, int y, int w, int h, Color c);
    static void drawHLine(int x, int y, int len, Color c);
    static void drawVLine(int x, int y, int len, Color c);
    static void drawCircle(int cx, int cy, int r, Color c);
    static void drawCircleOutline(int cx, int cy, int r, Color c);

    // Tilemap-style backgrounds
    static void drawGrid(int ox, int oy, int cols, int rows, int cell, Color c);
    static void drawChecker(int ox, int oy, int cols, int rows, int cell, Color a, Color b);

    // Silhouettes
    static void drawTower(int x, int y, int w, int h, Color c);
    static void drawDiamond(int cx, int cy, int size, Color c);
    static void drawChip(int x, int y, int w, int h, Color body, Color pins);
    static void drawStar(int cx, int cy, int r, Color c);
};