#include "PixelCanvas.h"

PixelCanvas::PixelCanvas() {}

PixelCanvas::~PixelCanvas() {
    if (initialized) UnloadRenderTexture(target);
}

void PixelCanvas::init() {
    if (initialized) return;
    target = LoadRenderTexture(internalW, internalH);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    initialized = true;
}

void PixelCanvas::begin() {
    BeginTextureMode(target);
    ClearBackground(BLANK);
}

void PixelCanvas::end() {
    EndTextureMode();
}

void PixelCanvas::drawToScreen(int screenW, int screenH) {
    // Center the 160x160 * scale rendering in the window
    int drawW = internalW * scale;
    int drawH = internalH * scale;
    int ox = (screenW - drawW) / 2;
    int oy = (screenH - drawH) / 2;

    Rectangle src = { 0, 0, (float)internalW, (float)-internalH }; // flip Y for OpenGL
    Rectangle dst = { (float)ox, (float)oy, (float)drawW, (float)drawH };
    DrawTexturePro(target.texture, src, dst, {0,0}, 0.0f, WHITE);
}

bool PixelCanvas::exportPNG(const char* path) {
    Image img = LoadImageFromTexture(target.texture);
    ImageResizeNN(&img, exportW, exportH);
    bool ok = ExportImage(img, path);
    UnloadImage(img);
    return ok;
}

Image PixelCanvas::captureImage() {
    return LoadImageFromTexture(target.texture);
}