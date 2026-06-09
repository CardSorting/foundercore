#include "SpriteRenderer.h"

void SpriteRenderer::drawPixel(int x, int y, Color c) {
    DrawPixel(x, y, c);
}

void SpriteRenderer::drawRect(int x, int y, int w, int h, Color c) {
    DrawRectangle(x, y, w, h, c);
}

void SpriteRenderer::drawRectOutline(int x, int y, int w, int h, Color c) {
    DrawRectangleLines(x, y, w, h, c);
}

void SpriteRenderer::drawHLine(int x, int y, int len, Color c) {
    DrawRectangle(x, y, len, 1, c);
}

void SpriteRenderer::drawVLine(int x, int y, int len, Color c) {
    DrawRectangle(x, y, 1, len, c);
}

void SpriteRenderer::drawCircle(int cx, int cy, int r, Color c) {
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            if (dx*dx + dy*dy <= r*r)
                DrawPixel(cx + dx, cy + dy, c);
        }
    }
}

void SpriteRenderer::drawCircleOutline(int cx, int cy, int r, Color c) {
    int x = r, y = 0, err = 0;
    while (x >= y) {
        DrawPixel(cx + x, cy + y, c); DrawPixel(cx + y, cy + x, c);
        DrawPixel(cx - y, cy + x, c); DrawPixel(cx - x, cy + y, c);
        DrawPixel(cx - x, cy - y, c); DrawPixel(cx - y, cy - x, c);
        DrawPixel(cx + y, cy - x, c); DrawPixel(cx + x, cy - y, c);
        y++; err += 1 + 2*y;
        if (2*(err - x) + 1 > 0) { x--; err += 1 - 2*x; }
    }
}

void SpriteRenderer::drawGrid(int ox, int oy, int cols, int rows, int cell, Color c) {
    for (int row = 0; row <= rows; row++)
        drawHLine(ox, oy + row * cell, cols * cell, c);
    for (int col = 0; col <= cols; col++)
        drawVLine(ox + col * cell, oy, rows * cell, c);
}

void SpriteRenderer::drawChecker(int ox, int oy, int cols, int rows, int cell, Color a, Color b) {
    for (int row = 0; row < rows; row++)
        for (int col = 0; col < cols; col++)
            drawRect(ox + col*cell, oy + row*cell, cell, cell, (row+col) % 2 == 0 ? a : b);
}

void SpriteRenderer::drawTower(int x, int y, int w, int h, Color c) {
    int baseW = w, topW = w * 2 / 3;
    for (int row = 0; row < h; row++) {
        float t = (float)row / h;
        int curW = baseW - (int)((baseW - topW) * t);
        int ox = x + (baseW - curW) / 2;
        drawHLine(ox, y + row, curW, c);
    }
}

void SpriteRenderer::drawDiamond(int cx, int cy, int size, Color c) {
    for (int dy = -size; dy <= size; dy++) {
        int halfW = size - abs(dy);
        drawHLine(cx - halfW, cy + dy, halfW * 2 + 1, c);
    }
}

void SpriteRenderer::drawChip(int x, int y, int w, int h, Color body, Color pins) {
    drawRect(x, y, w, h, body);
    for (int py = y + 2; py < y + h - 2; py += 4) {
        drawRect(x - 3, py, 3, 2, pins);
        drawRect(x + w, py, 3, 2, pins);
    }
}

void SpriteRenderer::drawStar(int cx, int cy, int r, Color c) {
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            float dist = sqrtf((float)(dx*dx + dy*dy));
            float angle = atan2f((float)dy, (float)dx);
            float modR = r * (0.5f + 0.5f * cosf(angle * 5.0f));
            if (dist <= modR) DrawPixel(cx + dx, cy + dy, c);
        }
    }
}