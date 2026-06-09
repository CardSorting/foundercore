#include "FrameExporter.h"
#include <cstdio>
#include <string>

bool FrameExporter::capture(RenderTexture2D& source, const char* prefix) {
    Image img = LoadImageFromTexture(source.texture);
    ImageResizeNN(&img, exportW, exportH);

    char buf[256];
    snprintf(buf, sizeof(buf), "%s/%s_%04d.png", outputDir.c_str(), prefix, frameCount++);
    bool ok = ExportImage(img, buf);
    UnloadImage(img);
    return ok;
}

bool FrameExporter::captureScreen(int screenW, int screenH, const char* prefix) {
    Image img = LoadImageFromScreen();
    ImageResizeNN(&img, exportW, exportH);

    char buf[256];
    snprintf(buf, sizeof(buf), "%s/%s_%04d.png", outputDir.c_str(), prefix, frameCount++);
    bool ok = ExportImage(img, buf);
    UnloadImage(img);
    return ok;
}