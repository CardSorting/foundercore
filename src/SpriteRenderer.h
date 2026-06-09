#pragma once
#include "raylib.h"
#include "Palette.h"
#include <vector>
#include <string>

// [LAYER: PLUMBING] — Sacred institutional pixel machinery

enum class OpenAIPhase {
    RESEARCH,
    COMPUTE,
    PUBLIC,
    NEXUS
};

struct SpriteRenderer {

    static void drawPixel(int x, int y, Color c);
    static void drawRect(int x, int y, int w, int h, Color c);
    static void drawRectOutline(int x, int y, int w, int h, Color c);
    static void drawHLine(int x, int y, int len, Color c);
    static void drawVLine(int x, int y, int len, Color c);
    static void drawCircle(int cx, int cy, int r, Color c);
    static void drawCircleOutline(int cx, int cy, int r, Color c);
    static void drawGrid(int ox, int oy, int cols, int rows, int cell, Color c);
    static void drawChecker(int ox, int oy, int cols, int rows, int cell, Color a, Color b);

    // Institutional silhouettes
    static void drawTower(int x, int y, int w, int h, Color c);
    static void drawMegaTower(int x, int y, int w, int h, Color body, Color core,
                              float t, bool litCore, float weathering = 0.0f);
    static void drawDiamond(int cx, int cy, int size, Color c);
    static void drawChip(int x, int y, int w, int h, Color body, Color pins);
    static void drawStar(int cx, int cy, int r, Color c);

    // OpenAI visual evolution
    static void drawOpenAINode(int cx, int cy, OpenAIPhase phase, float t, const Palette& pal);

    // Infrastructure megastructures
    static void drawGpuRack(int x, int y, int rackW, int rackH, int stacks,
                            float heat, float t, const Palette& pal);
    static void drawGpuWall(int cols, float rise, float heat, float t, const Palette& pal);
    static void drawCloudPipeline(int x1, int y, int len, const Palette& pal, float t);
    static void drawSacredTerminal(int x, int y, int w, int h, const Palette& pal,
                                   float t, float glow);
    static void drawAlertLattice(int x, int y, int w, int h, const Palette& pal, float t);
    static void drawNetworkWeb(const Palette& pal, float t);
    static void drawAdoptionRing(int cx, int cy, float radius, float strength,
                                 const Palette& pal);
    static void drawTokenCascade(int cx, int cy, float burst, float t, const Palette& pal);
    static void drawInstitutionalFrame(int sceneIndex, const Palette& pal, float t);

    static Color shimmer(Color c, float t, float speed);
    static Color heatColor(const Palette& pal, float heat);
};
