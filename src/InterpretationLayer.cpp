#include "InterpretationLayer.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static Color sym(Color c, unsigned char a) {
    return {c.r, c.g, c.b, a};
}

void InterpretationLayer::update(int sceneIndex, float progress, float dt,
                                  const TemporalScarring& scar) {
    float episode = (sceneIndex + progress) / 10.0f;

    if (sceneIndex >= 3) awakeningResonance = std::min(1.0f, awakeningResonance + dt * 0.04f);
    if (sceneIndex >= 5) forgePulse = std::min(1.0f, forgePulse + dt * 0.05f);
    if (sceneIndex >= 6) empireStability = std::min(1.0f, empireStability + dt * 0.04f);
    if (scar.chatgptThresholdCrossed || sceneIndex >= 7)
        thresholdMemory = std::min(1.0f, thresholdMemory + dt * 0.06f);

    float targetGravity = 0.0f;
    if (sceneIndex == 5) targetGravity = 0.5f + progress * 0.5f;
    else if (sceneIndex > 5) targetGravity = 0.65f + episode * 0.3f;
    else if (sceneIndex == 4 && progress > 0.6f) targetGravity = progress * 0.25f;
    computeGravity += (targetGravity - computeGravity) * dt * 2.0f;

    float targetCapital = (sceneIndex == 8) ? (0.4f + progress * 0.6f)
                      : (sceneIndex > 8) ? 0.85f : capitalPressure * 0.98f;
    if (sceneIndex >= 7) targetCapital = std::max(targetCapital, thresholdMemory * 0.4f);
    capitalPressure += (targetCapital - capitalPressure) * dt * 2.5f;

    float targetClimate = scar.chatgptScar * 0.6f + episode * 0.5f + scar.globalWear * 0.4f;
    if (sceneIndex == 9) targetClimate = std::min(1.0f, targetClimate + progress * 0.2f);
    climateShift += (targetClimate - climateShift) * dt * 1.8f;

    if (sceneIndex == 5) { computeCenterX = 80; computeCenterY = 120; }
    if (sceneIndex == 4) { awakeningCenterX = 80; awakeningCenterY = 72; }
    if (sceneIndex == 7 && progress > 0.1f) { awakeningCenterX = 80; awakeningCenterY = 62; }
}

void InterpretationLayer::onSceneEnter(int sceneIndex, int fromScene) {
    if (sceneIndex == 4) awakeningCenterX = 80; awakeningCenterY = 52;
    if (sceneIndex == 7) thresholdMemory = std::max(thresholdMemory, 0.15f);
}

void InterpretationLayer::drawRecurringMotifs(int sceneIndex, float t, const Palette& pal) {
    float motif = 0.15f + awakeningResonance * 0.2f + climateShift * 0.15f;
    Color ringC = sym(pal.accent(), (unsigned char)(motif * 40));

    // Recurring civilization ring — appears across scenes
    int ringR = 72 + (int)(sinf(t * 0.3f) * 2);
    SpriteRenderer::drawCircleOutline(80, 80, ringR, sym(ringC, (unsigned char)(motif * 25)));

    // Lattice memory — institutional grid echo
    if (sceneIndex > 2 || awakeningResonance > 0.1f) {
        Color grid = sym(pal.dim(), (unsigned char)(8 + climateShift * 12));
        SpriteRenderer::drawGrid(0, 0, 16, 16, 10, grid);
    }

    // Awakening resonance echo — white symmetry from OpenAI
    if (awakeningResonance > 0.2f) {
        for (int i = 0; i < 4; i++) {
            float a = (float)i / 4 * 2.0f * (float)M_PI + t * 0.2f;
            int px = (int)awakeningCenterX + (int)(cosf(a) * (18 + awakeningResonance * 10));
            int py = (int)awakeningCenterY + (int)(sinf(a) * (14 + awakeningResonance * 8));
            SpriteRenderer::drawPixel(px, py, sym({230, 240, 245, 255},
                (unsigned char)(awakeningResonance * 35)));
        }
    }

    // Forge thermal halo bleeds into calm scenes
    if (forgePulse > 0.15f && sceneIndex != 5) {
        Color halo = sym({55, 210, 100, 255}, (unsigned char)(forgePulse * 18));
        SpriteRenderer::drawHLine(0, 150, 160, halo);
    }

    // Threshold terminal glow infects later scenes
    if (thresholdMemory > 0.1f) {
        Color tg = sym({230, 240, 235, 255}, (unsigned char)(thresholdMemory * 14));
        SpriteRenderer::drawRect(0, 0, 160, 2, tg);
    }
}

void InterpretationLayer::drawAwakeningSymbol(int cx, int cy, float strength, float t,
                                               const Palette& pal) {
    SpriteRenderer::drawOpenAINode(cx, cy, OpenAIPhase::RESEARCH, t, pal);
    // Expanding white resonance — new star appearing
    int rings = 2 + (int)(strength * 3);
    for (int r = 0; r < rings; r++) {
        float rad = 12.0f + r * 8.0f + sinf(t * 1.5f + r) * 3.0f * strength;
        SpriteRenderer::drawCircleOutline(cx, cy, (int)rad,
            sym({240, 248, 255, 255}, (unsigned char)(strength * 50 / (r + 1))));
    }
    // Symmetry cross — geometric research node
    SpriteRenderer::drawHLine(cx - 6, cy, 13, sym(pal.fg(), (unsigned char)(strength * 60)));
    SpriteRenderer::drawVLine(cx, cy - 6, 13, sym(pal.fg(), (unsigned char)(strength * 60)));
}

void InterpretationLayer::drawForgeSymbol(float rise, float heat, float t, const Palette& pal) {
    SpriteRenderer::drawGpuWall(10, rise, heat, t, pal);
    // Industrial tectonics — synchronized electrical rhythm
    for (int col = 0; col < 10; col++) {
        int bx = 12 + col * 15;
        float beat = sinf(t * 4.0f + col * 0.5f) * 0.5f + 0.5f;
        SpriteRenderer::drawVLine(bx, 30, (int)(30 + rise * 80),
            sym(pal.accent(), (unsigned char)(beat * heat * 80)));
    }
    // Thermal vent geometry — compute forge identity
    for (int x = 0; x < 160; x += 12) {
        if (heat > 0.3f)
            SpriteRenderer::drawPixel(x, 28 - (int)(heat * 4),
                sym({200, 80, 45, 255}, (unsigned char)(heat * 50)));
    }
    // Gravity well at forge center
    SpriteRenderer::drawCircleOutline((int)computeCenterX, (int)computeCenterY,
        8 + (int)(heat * 12), sym(pal.accent(), (unsigned char)(heat * 40)));
    TextBox::drawString("FORGE", 68, 14, sym(pal.dim(), 120));
}

void InterpretationLayer::drawEmpireBeams(float lockIn, float t, const Palette& pal) {
    // Descending infrastructure beams — cloud empire
    for (int i = 0; i < 5; i++) {
        int bx = 14 + i * 6;
        int len = (int)(20 + lockIn * 55);
        float pulse = sinf(t * 2.0f + i * 0.4f) * 0.5f + 0.5f;
        SpriteRenderer::drawVLine(bx, 20, len,
            sym(pal.accent(), (unsigned char)(lockIn * 70 * pulse)));
        SpriteRenderer::drawVLine(bx + 1, 20, len,
            sym(pal.fg(), (unsigned char)(lockIn * 40 * pulse)));
    }
    // Modular violet architecture blocks
    if (lockIn > 0.2f) {
        for (int b = 0; b < 4; b++)
            SpriteRenderer::drawRect(10 + b * 8, 22, 6, 6 + (int)(lockIn * 8),
                sym(pal.alt(), (unsigned char)(lockIn * 90)));
    }
    // Stable synchronization pulse along pipeline
    for (int s = 0; s < 6; s++) {
        int px = 40 + s * 14 + (int)(sinf(t * 3.0f) * 2);
        SpriteRenderer::drawPixel(px, 48, sym(pal.fg(), (unsigned char)(lockIn * 100)));
    }
}

void InterpretationLayer::drawSignalColony(float t, float progress, const Palette& pal) {
    int count = (int)(progress * 14) + 2;
    for (int i = 0; i < count; i++) {
        float seed = (float)i * 1.7f;
        float x = 20 + fmodf(seed * 23.0f, 120.0f);
        float y = 44 + fmodf(seed * 17.0f, 60.0f);
        float drift = sinf(t * 3.0f + seed) * 2.0f;
        float sz = 2.0f + sinf(t * 4.0f + i) * 1.5f;
        SpriteRenderer::drawCircle((int)(x + drift), (int)y, (int)sz, pal.accent());
        SpriteRenderer::drawPixel((int)x, (int)y - 4,
            sym(pal.fg(), (unsigned char)(80 + progress * 80)));
        // Emergent directional motion
        if (progress > 0.4f) {
            int dx = (int)(cosf(t + seed) * 4);
            int dy = (int)(sinf(t * 1.2f + seed) * 3);
            SpriteRenderer::drawPixel((int)x + dx, (int)y + dy,
                sym(pal.accent(), 100));
        }
    }
    // Colony chatter lattice
    if (progress > 0.5f)
        SpriteRenderer::drawAlertLattice(16, 96, 128, 14, pal, t * 1.2f);
}

void InterpretationLayer::drawThresholdRupture(int cx, int cy, float strength, float t,
                                                const Palette& pal) {
    // Civilization-wide signal activation — threshold event
    for (int wave = 0; wave < 4; wave++) {
        float rad = 15.0f + wave * 12.0f + strength * 30.0f + sinf(t * 2.0f) * 4.0f;
        SpriteRenderer::drawCircleOutline(cx, cy, (int)rad,
            sym({240, 250, 245, 255}, (unsigned char)(strength * 60 / (wave + 1))));
    }
    // Synchronized user resonance rays
    for (int i = 0; i < 12; i++) {
        float a = (float)i / 12 * 2.0f * (float)M_PI + t * 0.8f;
        for (int s = 5; s < (int)(20 + strength * 40); s += 4) {
            int px = cx + (int)(cosf(a) * s);
            int py = cy + (int)(sinf(a) * s);
            SpriteRenderer::drawPixel(px, py, sym(pal.fg(),
                (unsigned char)(strength * 70 * (1.0f - (float)s / 60.0f))));
        }
    }
    // Global packet cascade ring
    SpriteRenderer::drawAdoptionRing(cx, cy, 25.0f + strength * 40.0f, strength, pal);
}

void InterpretationLayer::drawCapitalWeather(float t, float progress, const Palette& pal) {
    // Gold routing floods — liquid environmental pressure
    Color gold = {255, 200, 50, (unsigned char)(capitalPressure * 60)};
    for (int y = 0; y < 160; y += 8) {
        float wave = sinf(t * 2.0f + y * 0.1f) * capitalPressure * 8.0f;
        SpriteRenderer::drawHLine((int)wave, y, 160 - (int)fabsf(wave), gold);
    }
    // Accumulation pools
    for (int p = 0; p < 3; p++) {
        int px = 30 + p * 45;
        int py = 130 + (int)(sinf(t + p) * 3);
        SpriteRenderer::drawCircle(px, py, 4 + (int)(progress * 4),
            sym(gold, (unsigned char)(100 + progress * 80)));
    }
    // Overflow bursts
    if (progress > 0.6f && (int)(t * 4) % 3 == 0) {
        SpriteRenderer::drawDiamond(80, 120, 3 + (int)(progress * 2), gold);
    }
}

void InterpretationLayer::drawCivilizationalForces(float t, float progress, const Palette& pal) {
    // Forces not logos — massive interconnected equilibrium
    struct Force { float x, y; Color c; OpenAIPhase phase; };
    Force forces[] = {
        {80, 36, pal.accent(), OpenAIPhase::NEXUS},
        {80, 118, pal.alt(), OpenAIPhase::COMPUTE},
        {26, 70, {230,190,45,255}, OpenAIPhase::RESEARCH},
        {134, 70, {195,105,48,255}, OpenAIPhase::RESEARCH},
        {46, 26, {85,140,220,255}, OpenAIPhase::RESEARCH},
        {114, 26, pal.dim(), OpenAIPhase::RESEARCH},
    };

    // Infrastructure pressure field
    for (int y = 0; y < 160; y += 6)
        for (int x = 0; x < 160; x += 6) {
            float dx = x - 80, dy = y - 72;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < 50.0f + climateShift * 20.0f) {
                float pressure = (1.0f - dist / 70.0f) * climateShift;
                if (pressure > 0.1f)
                    SpriteRenderer::drawPixel(x, y, sym(pal.dim(),
                        (unsigned char)(pressure * 25)));
            }
        }

    SpriteRenderer::drawNetworkWeb(pal, t);

    for (auto& f : forces) {
        if (f.phase == OpenAIPhase::NEXUS)
            drawAwakeningSymbol((int)f.x, (int)f.y, 0.8f + climateShift * 0.2f, t, pal);
        else {
            float sz = 5.0f + sinf(t * 0.5f + f.x) * 2.0f;
            SpriteRenderer::drawCircle((int)f.x, (int)f.y, (int)sz, f.c);
            SpriteRenderer::drawCircleOutline((int)f.x, (int)f.y, (int)sz + 3,
                sym(f.c, (unsigned char)(climateShift * 50)));
        }
    }

    // Unstable equilibrium ring — race ongoing
    SpriteRenderer::drawCircleOutline(80, 72, 38 + (int)(sinf(t * 0.4f) * 3),
        sym(pal.accent(), (unsigned char)(80 + progress * 40)));

    if (climateShift > 0.5f)
        SpriteRenderer::drawAlertLattice(10, 108, 140, 12, pal, t * 0.6f);
}

void InterpretationLayer::drawSymbolicFraming(int sceneIndex, float t, float progress,
                                               const Palette& pal) {
    switch (sceneIndex) {
        case 3: { // Awakening node — new star resonance overlay
            float appear = std::min(progress / 1.4f, 1.0f);
            if (appear > 0.5f) {
                int ox = (int)(-18 + 98 * appear);
                int oy = 52;
                float str = std::min((appear - 0.5f) / 0.5f, 1.0f);
                for (int r = 0; r < 3; r++)
                    SpriteRenderer::drawCircleOutline(ox, oy, 10 + r * 7 + (int)(str * 6),
                        sym({240, 248, 255, 255}, (unsigned char)(str * 45 / (r + 1))));
            }
            break;
        }
        case 5: { // Compute forge overlay — industrial tectonics
            float rise = std::min(t / 3.5f, 1.0f);
            float heat = std::min(t / 4.0f, 1.0f) + forgePulse * 0.15f;
            for (int col = 0; col < 10; col++) {
                int bx = 12 + col * 15;
                float beat = sinf(t * 4.0f + col * 0.5f) * 0.5f + 0.5f;
                SpriteRenderer::drawVLine(bx, 30, (int)(30 + rise * 80),
                    sym(pal.accent(), (unsigned char)(beat * heat * 70)));
            }
            SpriteRenderer::drawCircleOutline((int)computeCenterX, (int)computeCenterY,
                8 + (int)(heat * 14), sym(pal.accent(), (unsigned char)(heat * 45)));
            break;
        }
        case 6: {
            float lockIn = std::max(0.0f, std::min((t - 0.5f) / 1.5f, 1.0f));
            drawEmpireBeams(lockIn, t, pal);
            break;
        }
        case 7: {
            float burst = std::max(0.0f, std::min((t - 1.2f) / 2.0f, 1.0f));
            if (burst > 0.05f)
                drawThresholdRupture(80, 62, burst, t, pal);
            break;
        }
        case 8:
            drawSignalColony(t, progress, pal);
            drawCapitalWeather(t, progress, pal);
            break;
        case 9:
            drawCivilizationalForces(t, progress, pal);
            drawCapitalWeather(t, progress, pal);
            break;
        default:
            break;
    }
}

void InterpretationLayer::drawClimateLayer(int sceneIndex, float t, const Palette& pal,
                                            const TemporalScarring& scar) {
    if (climateShift < 0.15f && sceneIndex < 7) return;

    // AI race as climate — world permanently changed
    Color climate = sym(pal.fg(), (unsigned char)(climateShift * 12));
    for (int i = 0; i < (int)(climateShift * 20); i++) {
        int x = (int)(fmodf(t * 30.0f + i * 17.0f, 160.0f));
        int y = (int)(fmodf(t * 22.0f + i * 23.0f, 160.0f));
        SpriteRenderer::drawPixel(x, y, climate);
    }

    if (scar.chatgptScar > 0.3f) {
        Color persist = sym({230, 240, 235, 255}, (unsigned char)(scar.chatgptScar * 10));
        SpriteRenderer::drawHLine(0, 1, 160, persist);
        SpriteRenderer::drawHLine(0, 158, 160, persist);
    }

    if (sceneIndex >= 8) {
        SpriteRenderer::drawAlertLattice(4, 4, 152, 10, pal, t * 0.5f);
    }
}

float InterpretationLayer::audioAwakeningEcho() const {
    return awakeningResonance * (0.3f + thresholdMemory * 0.4f);
}

float InterpretationLayer::audioForgeInvasion() const {
    return forgePulse * (0.4f + computeGravity * 0.3f);
}

float InterpretationLayer::audioEmpirePulse() const {
    return empireStability * 0.5f;
}

float InterpretationLayer::audioClimateDensity() const {
    return climateShift * 0.6f + capitalPressure * 0.3f;
}
