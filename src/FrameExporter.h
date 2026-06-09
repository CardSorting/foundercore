#pragma once
#include "raylib.h"
#include <string>

// [LAYER: INFRASTRUCTURE] — FrameExporter: PNG frame export at 1024x1024
struct FrameExporter {
    int frameCount = 0;
    std::string outputDir = "export";
    int exportW = 1024;
    int exportH = 1024;

    // Captures the current 160x160 render texture and scales to 1024x1024 PNG
    bool capture(RenderTexture2D& source, const char* prefix = "frame");
    bool captureScreen(int screenW, int screenH, const char* prefix = "frame");
};