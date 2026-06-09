#pragma once
#include "raylib.h"
#include <cstdint>
#include <string>
#include <vector>
#include <functional>

// [LAYER: CORE] — PixelCanvas: 160x160 internal render texture, nearest-neighbor scaling
struct PixelCanvas {
    RenderTexture2D target{};
    bool initialized = false;
    int internalW = 160;
    int internalH = 160;
    int scale = 3;         // preview scale (480x480 into 512x512 window)
    int exportW = 1024;
    int exportH = 1024;

    PixelCanvas();
    ~PixelCanvas();
    void init();           // call after InitWindow — needs an OpenGL context
    void begin();
    void end();
    void drawToScreen(int screenW, int screenH);
    bool exportPNG(const char* path);
    Image captureImage();
};