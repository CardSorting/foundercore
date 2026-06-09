#include "SpriteRenderer.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void SpriteRenderer::drawPixel(int x, int y, Color c) {
    if (x >= 0 && x < 160 && y >= 0 && y < 160) DrawPixel(x, y, c);
}

void SpriteRenderer::drawRect(int x, int y, int w, int h, Color c) {
    DrawRectangle(x, y, w, h, c);
}

void SpriteRenderer::drawRectOutline(int x, int y, int w, int h, Color c) {
    DrawRectangleLines(x, y, w, h, c);
}

void SpriteRenderer::drawHLine(int x, int y, int len, Color c) {
    if (len > 0) DrawRectangle(x, y, len, 1, c);
}

void SpriteRenderer::drawVLine(int x, int y, int len, Color c) {
    if (len > 0) DrawRectangle(x, y, 1, len, c);
}

void SpriteRenderer::drawCircle(int cx, int cy, int r, Color c) {
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            if (dx*dx + dy*dy <= r*r)
                drawPixel(cx + dx, cy + dy, c);
        }
    }
}

void SpriteRenderer::drawCircleOutline(int cx, int cy, int r, Color c) {
    int x = r, y = 0, err = 0;
    while (x >= y) {
        drawPixel(cx + x, cy + y, c); drawPixel(cx + y, cy + x, c);
        drawPixel(cx - y, cy + x, c); drawPixel(cx - x, cy + y, c);
        drawPixel(cx - x, cy - y, c); drawPixel(cx - y, cy - x, c);
        drawPixel(cx + y, cy - x, c); drawPixel(cx + x, cy - y, c);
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

void SpriteRenderer::drawMegaTower(int x, int y, int w, int h, Color body, Color core,
                                    float t, bool litCore, float weathering) {
    drawTower(x, y, w, h, body);
    int midY = y + h / 2;
    drawHLine(x + 2, midY - 4, w - 4, {body.r, body.g, body.b, 200});
    drawHLine(x + 2, midY + 4, w - 4, {body.r, body.g, body.b, 200});

    // Weathering — ecosystem industrializes
    if (weathering > 0.15f) {
        for (int i = 0; i < (int)(weathering * 5); i++) {
            int sx = x + 2 + (i * 7) % (w - 4);
            int sy = y + 4 + (i * 11) % (h - 8);
            drawPixel(sx, sy, {body.r, (unsigned char)(body.g * 0.7f), body.b, 180});
        }
        if (weathering > 0.4f) {
            drawHLine(x, y + 2, w, {220, 50, 30, (unsigned char)(weathering * 50)});
            drawPixel(x + w/2, y - 2, {255, 180, 40, (unsigned char)(weathering * 80)});
        }
    }

    if (litCore) {
        int cx = x + w / 2;
        int cy = midY + (int)(sinf(t * 2.0f) * 1.0f);
        float pulse = sinf(t * (3.5f + weathering * 2.0f)) * 0.5f + 0.5f;
        int coreR = 3 + (int)(pulse * (2 + weathering * 2));
        drawCircle(cx, cy, coreR, core);
        drawCircle(cx, cy, 1 + (int)(weathering), {255, 255, 255, 220});
        if (weathering > 0.5f) {
            for (int i = 0; i < 3; i++)
                drawPixel(cx + (i - 1) * 4, cy - 6, shimmer(core, t + i, 6.0f));
        }
    }
    drawVLine(x + w/2, y - 4, 4, body);
    drawPixel(x + w/2, y - 5, core);
}

void SpriteRenderer::drawDiamond(int cx, int cy, int size, Color c) {
    for (int dy = -size; dy <= size; dy++) {
        int halfW = size - abs(dy);
        drawHLine(cx - halfW, cy + dy, halfW * 2 + 1, c);
    }
}

void SpriteRenderer::drawChip(int x, int y, int w, int h, Color body, Color pins) {
    drawRect(x, y, w, h, body);
    drawRectOutline(x, y, w, h, pins);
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
            if (dist <= modR) drawPixel(cx + dx, cy + dy, c);
        }
    }
}

Color SpriteRenderer::shimmer(Color c, float t, float speed) {
    float s = sinf(t * speed) * 0.5f + 0.5f;
    return {c.r, c.g, c.b, (unsigned char)(c.a * (0.7f + s * 0.3f))};
}

Color SpriteRenderer::heatColor(const Palette& pal, float heat) {
    Color cold = pal.dim();
    Color hot = {220, 50, 30, 255};
    return {
        (unsigned char)(cold.r + (hot.r - cold.r) * heat),
        (unsigned char)(cold.g + (hot.g - cold.g) * heat),
        (unsigned char)(cold.b + (hot.b - cold.b) * heat),
        255
    };
}

void SpriteRenderer::drawOpenAINode(int cx, int cy, OpenAIPhase phase, float t, const Palette& pal) {
    float pulse = sinf(t * (phase == OpenAIPhase::PUBLIC ? 4.0f : 2.5f)) * 0.5f + 0.5f;
    int baseR = 4;
    Color core = pal.accent();
    Color halo = pal.get(4);

    switch (phase) {
        case OpenAIPhase::RESEARCH:
            baseR = 5;
            drawCircle(cx, cy, baseR + (int)(pulse), shimmer(core, t, 2.0f));
            drawCircle(cx, cy, 2, {240, 240, 250, 220});
            for (int i = 0; i < 4; i++) {
                float a = (float)i / 4 * 2.0f * (float)M_PI + t * 0.5f;
                int lx = cx + (int)(cosf(a) * 10);
                int ly = cy + (int)(sinf(a) * 10);
                drawPixel(lx, ly, shimmer(core, t + i, 3.0f));
            }
            break;
        case OpenAIPhase::COMPUTE:
            baseR = 6;
            drawCircle(cx, cy, baseR + (int)(pulse * 2), core);
            drawCircle(cx, cy, 3, {255, 255, 255, 200});
            drawVLine(cx, cy + baseR, 12, pal.dim());
            drawHLine(cx - 8, cy + baseR + 8, 16, pal.alt());
            for (int i = 0; i < 3; i++)
                drawPixel(cx - 6 + i * 6, cy + baseR + 10, shimmer(pal.accent(), t + i, 5.0f));
            break;
        case OpenAIPhase::PUBLIC:
            baseR = 7;
            drawCircle(cx, cy, baseR + (int)(pulse * 3), {240, 250, 245, 200});
            drawCircle(cx, cy, baseR, core);
            drawCircle(cx, cy, 3, {255, 255, 255, 240});
            for (int i = 0; i < 8; i++) {
                float a = (float)i / 8 * 2.0f * (float)M_PI + t;
                int rad = 14 + (int)(pulse * 6);
                drawPixel(cx + (int)(cosf(a)*rad), cy + (int)(sinf(a)*rad), pal.fg());
            }
            break;
        case OpenAIPhase::NEXUS:
            baseR = 8;
            drawCircle(cx, cy, baseR + (int)(pulse * 2), core);
            drawCircle(cx, cy, 4, {255, 255, 255, 220});
            drawCircleOutline(cx, cy, baseR + 4, {core.r, core.g, core.b, 100});
            for (int i = 0; i < 6; i++) {
                float a = (float)i / 6 * 2.0f * (float)M_PI;
                int len = 18;
                for (int s = baseR + 2; s < len; s += 2)
                    drawPixel(cx + (int)(cosf(a) * s), cy + (int)(sinf(a) * s),
                              {halo.r, halo.g, halo.b, 80});
            }
            break;
    }
}

void SpriteRenderer::drawGpuRack(int x, int y, int rackW, int rackH, int stacks,
                                  float heat, float t, const Palette& pal) {
    for (int s = 0; s < stacks; s++) {
        int ry = y - s * (rackH + 3);
        Color body = pal.dim();
        drawRect(x, ry, rackW, rackH, body);
        drawRectOutline(x, ry, rackW, rackH, pal.fg());

        // Diagnostic LEDs — machine life
        for (int led = 0; led < 5; led++) {
            bool on = ((int)(t * 6) + led + s) % 4 != 0;
            if (on) drawPixel(x + 2 + led * 2, ry + 2, shimmer(pal.accent(), t + led, 8.0f));
        }

        // Slot lines — industrial steel
        drawHLine(x + 1, ry + rackH/2, rackW - 2, {body.r, body.g, body.b, 180});

        // Thermal vent
        if (heat > 0.15f) {
            Color h = heatColor(pal, heat);
            drawHLine(x + 2, ry - 1, rackW - 4, {h.r, h.g, h.b, 120});
            if (heat > 0.5f) drawPixel(x + rackW/2, ry - 2, h);
        }
    }
    // Cooling pipe + cable artery
    int totalH = stacks * (rackH + 3);
    drawVLine(x - 2, y - totalH + rackH, totalH, pal.alt());
    drawHLine(x + rackW, y - totalH/2, 4, pal.fg());
}

void SpriteRenderer::drawGpuWall(int cols, float rise, float heat, float t, const Palette& pal) {
    int rackW = 12, rackH = 10;
    for (int col = 0; col < cols; col++) {
        int stacks = 3 + (int)(rise * 5.0f);
        if (stacks > 9) stacks = 9;
        int bx = 6 + col * 15;
        int by = 145 - (int)(rise * 20.0f);
        if (by < 28) by = 28;
        float colHeat = heat * (0.7f + (float)(col % 3) * 0.1f);
        drawGpuRack(bx, by, rackW, rackH, stacks, colHeat, t + col * 0.3f, pal);
    }
    // Floor grid — compute geography
    drawHLine(4, 148, 152, {pal.fg().r, pal.fg().g, pal.fg().b, 60});
}

void SpriteRenderer::drawCloudPipeline(int x1, int y, int len, const Palette& pal, float t) {
    int drift = (int)(sinf(t * 2.5f) * 1.0f);
    Color pipe = pal.alt();
    drawHLine(x1, y + drift, len, pipe);
    drawHLine(x1, y + drift + 1, len, {pipe.r, pipe.g, pipe.b, 160});
    // Sync nodes along pipeline
    for (int i = 0; i < 4; i++) {
        int px = x1 + 10 + i * (len / 4);
        drawRect(px, y + drift - 1, 3, 3, shimmer(pal.fg(), t + i, 4.0f));
    }
}

void SpriteRenderer::drawSacredTerminal(int x, int y, int w, int h, const Palette& pal,
                                       float t, float glow) {
    Color border = pal.fg();
    // Chunky institutional frame — 3px sacred border
    drawRect(x - 3, y - 3, w + 6, h + 6, border);
    drawRect(x - 1, y - 1, w + 2, h + 2, {border.r, border.g, border.b, 200});
    drawRect(x, y, w, h, pal.bg());

    // Corner brackets — terminal authority
    drawHLine(x, y, 6, border);
    drawVLine(x, y, 6, border);
    drawHLine(x + w - 6, y, 6, border);
    drawVLine(x + w - 1, y, 6, border);
    drawHLine(x, y + h - 1, 6, border);
    drawVLine(x, y + h - 6, 6, border);
    drawHLine(x + w - 6, y + h - 1, 6, border);
    drawVLine(x + w - 1, y + h - 6, 6, border);

    // Inner glow — inevitable, restrained
    if (glow > 0.01f) {
        Color bloom = {pal.accent().r, pal.accent().g, pal.accent().b,
                       (unsigned char)(20 + glow * 35)};
        drawRect(x + 3, y + 3, w - 6, h - 6, bloom);
    }

    // Status LEDs
    for (int i = 0; i < 3; i++)
        drawPixel(x + 4 + i * 3, y + 2, shimmer(pal.accent(), t + i, 6.0f));
}

void SpriteRenderer::drawAlertLattice(int x, int y, int w, int h, const Palette& pal, float t) {
    float pulse = sinf(t * 6.0f) * 0.5f + 0.5f;
    Color alert = {pal.fg().r, pal.fg().g, pal.fg().b, (unsigned char)(180 + pulse * 75)};
    for (int i = 0; i < 5; i++) {
        int lx = x + i * (w / 4);
        drawDiamond(lx, y + h/2, 3 + (int)(pulse * 2), alert);
    }
    drawRectOutline(x, y, w, h, {alert.r, alert.g, alert.b, 100});
}

void SpriteRenderer::drawNetworkWeb(const Palette& pal, float t) {
    struct Hub { int x, y; };
    Hub hubs[] = {{80,38}, {80,112}, {28,72}, {132,72}, {48,28}, {112,28}};
    Color line = {pal.dim().r, pal.dim().g, pal.dim().b, 90};
    int connections[][2] = {{0,1},{0,2},{0,3},{0,4},{0,5},{2,3},{1,2},{1,3},{4,0},{5,0}};
    for (auto& c : connections) {
        int x1 = hubs[c[0]].x, y1 = hubs[c[0]].y;
        int x2 = hubs[c[1]].x, y2 = hubs[c[1]].y;
        int steps = abs(x2 - x1) + abs(y2 - y1);
        if (steps < 1) steps = 1;
        for (int s = 0; s <= steps; s++) {
            float f = (float)s / steps;
            int px = x1 + (int)((x2 - x1) * f);
            int py = y1 + (int)((y2 - y1) * f);
            if (s % 2 == 0) drawPixel(px, py, shimmer(line, t + s * 0.05f, 3.0f));
        }
    }
}

void SpriteRenderer::drawAdoptionRing(int cx, int cy, float radius, float strength,
                                       const Palette& pal) {
    int r = (int)radius;
    drawCircleOutline(cx, cy, r, {pal.accent().r, pal.accent().g, pal.accent().b,
                                  (unsigned char)(60 + strength * 120)});
    if (strength > 0.5f)
        drawCircleOutline(cx, cy, r - 3, {pal.fg().r, pal.fg().g, pal.fg().b,
                                          (unsigned char)(40 + strength * 80)});
}

void SpriteRenderer::drawTokenCascade(int cx, int cy, float burst, float t, const Palette& pal) {
    const char* tokens[] = {"T", "K", "N", ".", "+"};
    for (int i = 0; i < 12; i++) {
        float a = (float)i / 12 * 2.0f * (float)M_PI + t * 2.0f;
        float rad = 8.0f + burst * 28.0f;
        int tx = cx + (int)(cosf(a) * rad);
        int ty = cy + (int)(sinf(a) * rad);
        Color tc = {pal.get(4).r, pal.get(4).g, pal.get(4).b,
                    (unsigned char)(100 + burst * 155)};
        drawDiamond(tx, ty, 1 + (int)(burst * 2), tc);
    }
}

void SpriteRenderer::drawInstitutionalFrame(int sceneIndex, const Palette& pal, float t) {
    Color frame = {pal.dim().r, pal.dim().g, pal.dim().b, 40};
    drawRectOutline(2, 2, 156, 156, frame);
    // Scene metadata strip — Bloomberg terminal logic
    drawHLine(4, 152, 152, {pal.fg().r, pal.fg().g, pal.fg().b, 25});
    int tick = (int)(t * 2) % 4;
    drawPixel(6 + tick * 2, 153, shimmer(pal.accent(), t, 5.0f));
}
