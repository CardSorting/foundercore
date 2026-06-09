#include "TemporalScarring.h"
#include "SpriteRenderer.h"
#include <cmath>
#include <algorithm>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static Color fadeA(Color c, unsigned char a) {
    return {c.r, c.g, c.b, a};
}

void TemporalScarring::addMemoryGhost(float x, float y, Color c, int scene, const char* label) {
    if ((int)memoryGhosts.size() >= MAX_MEMORY_GHOSTS)
        memoryGhosts.erase(memoryGhosts.begin());
    MemoryGhost g;
    g.x = x; g.y = y; g.color = c;
    g.alpha = 0.35f;
    g.originScene = scene;
    if (label) {
        strncpy(g.label, label, sizeof(g.label) - 1);
        g.label[sizeof(g.label) - 1] = '\0';
    }
    memoryGhosts.push_back(g);
}

void TemporalScarring::addPhosphorGhost(int x, int y, Color c, float life) {
    if ((int)phosphorGhosts.size() >= MAX_PHOSPHOR)
        phosphorGhosts.erase(phosphorGhosts.begin());
    phosphorGhosts.push_back({x, y, c, life, 0.08f + chatgptScar * 0.04f});
}

void TemporalScarring::addBurnMark(int x, int y, int w, int h, Color c, float intensity) {
    if ((int)burnMarks.size() >= MAX_BURNS)
        burnMarks.erase(burnMarks.begin());
    burnMarks.push_back({x, y, w, h, c, intensity});
}

void TemporalScarring::triggerOverload(float intensity) {
    overloadAmount = std::min(1.0f, intensity);
    overloadTimer = 0.35f + intensity * 0.25f;
}

void TemporalScarring::onLoopRestart(bool hardReset) {
    if (hardReset) {
        *this = TemporalScarring{};
        bootInconsistency = 1.0f;
        return;
    }
    bootInconsistency = 0.6f;
    syncDrift = std::max(syncDrift, 0.15f);
}

void TemporalScarring::onSceneEnter(int sceneIndex, int fromScene) {
    prevScene = fromScene;

    // Memory ghosts — haunted prior states
    switch (fromScene) {
        case 3: addMemoryGhost(80, 52, {50, 140, 220, 255}, 3, "OPENAI"); break;
        case 5: addMemoryGhost(80, 18, {55, 210, 100, 255}, 5, "GPU"); break;
        case 6: addMemoryGhost(80, 45, {175, 155, 235, 255}, 6, "PIPE"); break;
        case 7: {
            addMemoryGhost(80, 62, {230, 240, 235, 255}, 7, "CHAT");
            for (int i = 0; i < 5; i++)
                addPhosphorGhost(20 + i * 28, 40 + (i % 3) * 8, {75, 220, 95, 255}, 0.75f);
            addBurnMark(6, 18, 148, 94, {80, 200, 90, 255}, 0.55f);
            break;
        }
        case 8: addMemoryGhost(40, 58, {255, 200, 50, 255}, 8, "VC"); break;
        default: break;
    }

    if (sceneIndex > highestSceneReached)
        highestSceneReached = sceneIndex;

    bootInconsistency = std::max(0.0f, bootInconsistency - 0.35f);
}

void TemporalScarring::update(int sceneIndex, float progress, float dt, float sceneTime) {
    episodeClock += dt;

    int totalScenes = 10;
    float episodePos = (sceneIndex + progress) / (float)totalScenes;
    globalWear = std::min(1.0f, globalWear + dt * 0.012f);
    globalWear = std::max(globalWear, episodePos * 0.85f);
    colorPressure = std::min(1.0f, episodePos * 0.9f + chatgptScar * 0.35f);

    // Panic scar — permanent scanline instability
    if (sceneIndex == 0) {
        if (progress > 0.25f) panicExperienced = true;
        if (progress > 0.4f && progress < 0.42f) triggerOverload(0.5f);
        if (progress > 0.6f) {
            addBurnMark(20, 24, 112, 82, {220, 45, 50, 255}, 0.3f);
            triggerOverload(0.35f);
        }
    }
    if (panicExperienced)
        panicScar = std::min(1.0f, panicScar + dt * 0.08f);
    scanlineInstability = panicScar * 0.6f + chatgptScar * 0.5f + globalWear * 0.25f;

    // ChatGPT rupture — never fully calm again
    if (sceneIndex == 7) {
        if (progress > 0.12f) chatgptThresholdCrossed = true;
        if (progress > 0.15f && progress < 0.17f) triggerOverload(0.85f);
        if (progress > 0.5f && progress < 0.52f) triggerOverload(0.55f);
        if (progress > 0.7f && progress < 0.72f) triggerOverload(0.7f);
        terminalGlow = 0.3f + progress * 0.7f;
        phosphorPersistence = progress * 0.8f;
    }
    if (chatgptThresholdCrossed || sceneIndex > 7)
        chatgptScar = std::min(1.0f, chatgptScar + dt * 0.06f);

    // Compute infrastructure fatigue
    float targetStress = 0.0f;
    if (sceneIndex == 5) targetStress = 0.5f + progress * 0.5f;
    else if (sceneIndex == 8) targetStress = 0.4f + progress * 0.45f;
    else if (sceneIndex == 9) targetStress = 0.35f + progress * 0.3f;
    else targetStress = computeStress * 0.92f;
    computeStress += (targetStress - computeStress) * dt * 2.5f;

    thermalHaze = computeStress * 0.7f + (sceneIndex == 5 ? progress * 0.4f : 0.0f);
    crtCurvature = computeStress * 0.35f;

    // Capital stain
    if (sceneIndex == 8 || sceneIndex == 9)
        capitalStain = std::min(1.0f, capitalStain + dt * 0.05f);

    // Lost cartridge — contact flicker, sync drift
    cartridgeFlicker = 0.03f + globalWear * 0.05f + chatgptScar * 0.04f;
    syncDrift = globalWear * 0.12f + chatgptScar * 0.08f + sinf((float)episodeClock * 0.3f) * 0.02f;
    bootInconsistency = std::max(0.0f, bootInconsistency - dt * 0.15f);

    // Phosphor ghost decay — slow, never fully gone after ChatGPT
    float minLife = chatgptScar * 0.12f;
    for (auto& g : phosphorGhosts) {
        g.life -= g.decay * dt;
        if (g.life < minLife) g.life = minLife;
    }

    // Memory ghost fade
    for (auto& g : memoryGhosts) {
        float floor = 0.08f + chatgptScar * 0.06f;
        g.alpha = std::max(floor, g.alpha - dt * 0.015f);
    }

    // Burn marks intensify then stabilize
    for (auto& b : burnMarks)
        b.intensity = std::min(0.7f, b.intensity + dt * 0.02f);

    // Overload recovery
    if (overloadTimer > 0.0f) {
        overloadTimer -= dt;
        if (overloadTimer <= 0.0f) {
            overloadTimer = 0.0f;
            overloadAmount *= 0.3f;
        }
    } else {
        overloadAmount *= (1.0f - dt * 4.0f);
    }

    phosphorPersistence = std::max(phosphorPersistence, chatgptScar * 0.45f);
    terminalGlow = std::max(terminalGlow, chatgptScar * 0.35f);
}

float TemporalScarring::institutionalWeathering() const {
    return std::min(1.0f, globalWear * 0.7f + capitalStain * 0.3f + (highestSceneReached > 5 ? 0.2f : 0.0f));
}

float TemporalScarring::packetJitter() const {
    return computeStress * 2.5f + overloadAmount * 4.0f + chatgptScar * 0.8f;
}

Palette TemporalScarring::fatiguePalette(const Palette& base) const {
    Palette p = base;
    if (p.colors.empty()) return p;

    auto heat = [&](Color c, float amount) -> Color {
        return {
            (unsigned char)std::min(255, (int)(c.r + amount * 35)),
            (unsigned char)std::max(0, (int)(c.g - amount * 8)),
            (unsigned char)std::max(0, (int)(c.b - amount * 12)),
            c.a
        };
    };

    auto brighten = [&](Color c, float amount) -> Color {
        return {
            (unsigned char)std::min(255, (int)(c.r + amount * 25)),
            (unsigned char)std::min(255, (int)(c.g + amount * 25)),
            (unsigned char)std::min(255, (int)(c.b + amount * 25)),
            c.a
        };
    };

    float cp = colorPressure;
    for (auto& c : p.colors) {
        if (cp > 0.3f) c = heat(c, cp * 0.4f);
        if (chatgptScar > 0.2f && &c - &p.colors[0] >= 2)
            c = brighten(c, chatgptScar * 0.15f);
    }
    return p;
}

void TemporalScarring::drawMemoryGhosts(float t) {
    for (auto& g : memoryGhosts) {
        unsigned char a = (unsigned char)(g.alpha * 80);
        Color c = fadeA(g.color, a);
        int ix = (int)g.x + (int)(sinf(t * 0.5f + g.x) * syncDrift * 3);
        int iy = (int)g.y + (int)(cosf(t * 0.4f + g.y) * syncDrift * 2);
        SpriteRenderer::drawCircle(ix, iy, 2, c);
        SpriteRenderer::drawPixel(ix, iy, fadeA(g.color, (unsigned char)(a * 0.5f)));
        if (g.label[0] && g.alpha > 0.12f) {
            // Faint dissolved label — metadata remnant
            Color lc = fadeA(g.color, (unsigned char)(g.alpha * 40));
            SpriteRenderer::drawPixel(ix + 3, iy - 2, lc);
            SpriteRenderer::drawPixel(ix + 4, iy - 2, lc);
        }
    }
}

void TemporalScarring::drawPhosphorResidue(float t) {
    for (auto& g : phosphorGhosts) {
        unsigned char a = (unsigned char)(g.life * 90);
        Color c = fadeA(g.color, a);
        SpriteRenderer::drawPixel(g.x, g.y, c);
        SpriteRenderer::drawPixel(g.x + 1, g.y, fadeA(g.color, (unsigned char)(a * 0.6f)));
        SpriteRenderer::drawPixel(g.x, g.y + 1, fadeA(g.color, (unsigned char)(a * 0.4f)));
        // Phosphor smear
        if (phosphorPersistence > 0.2f)
            SpriteRenderer::drawHLine(g.x - 2, g.y, 5, fadeA(g.color, (unsigned char)(a * 0.25f)));
    }
}

void TemporalScarring::drawBurnMarks() {
    for (auto& b : burnMarks) {
        unsigned char a = (unsigned char)(b.intensity * 35);
        Color c = fadeA(b.color, a);
        SpriteRenderer::drawRectOutline(b.x, b.y, b.w, b.h, c);
        SpriteRenderer::drawRect(b.x + 2, b.y + 2, b.w - 4, b.h - 4,
            fadeA(b.color, (unsigned char)(a * 0.4f)));
    }
}

void TemporalScarring::drawPremonition(int sceneIndex, float t, float progress) {
    float strength = 0.0f;
    if (sceneIndex == 0 && progress < 0.15f) {
        strength = 1.0f - progress / 0.15f;
        Color flash = {200, 30, 30, (unsigned char)(12 * strength)};
        SpriteRenderer::drawVLine(0, 0, 160, flash);
        SpriteRenderer::drawVLine(159, 0, 160, flash);
    } else if (sceneIndex == 4 && progress > 0.7f) {
        strength = (progress - 0.7f) / 0.3f;
        Color heat = {220, 50, 30, (unsigned char)(18 * strength)};
        for (int x = 0; x < 160; x += 8)
            SpriteRenderer::drawPixel(x, 155 - (int)(strength * 6), heat);
    } else if (sceneIndex == 7 && progress > 0.75f) {
        strength = (progress - 0.75f) / 0.25f;
        for (int i = 0; i < 4; i++) {
            int gx = 30 + i * 28;
            int gy = 90 + (int)(sinf(t * 3 + i) * 2);
            SpriteRenderer::drawPixel(gx, gy, {255, 180, 40, (unsigned char)(40 * strength)});
        }
    }
}

void TemporalScarring::applyCrtLayer(int sceneIndex, float sceneTime, float sceneProgress) {
    float globalT = (float)GetTime() + syncDrift * 10.0f;
    float drift = sinf(globalT * 0.4f) * 0.5f + 0.5f;
    float fatigue = sinf(globalT * 0.07f) * 0.5f + 0.5f;
    float flicker = 1.0f - cartridgeFlicker * (sinf(globalT * 17.0f) * 0.5f + 0.5f);
    if (bootInconsistency > 0.1f)
        flicker *= 0.88f + bootInconsistency * 0.12f * sinf(globalT * 31.0f);

    // Scanline drift — worsens with panic scar
    float scanAmp = 1.0f + scanlineInstability * 2.5f;
    for (int y = 0; y < 160; y += 2) {
        int offset = (int)(sinf(globalT * (1.1f + scanlineInstability) + y * 0.08f) * scanAmp);
        unsigned char alpha = (unsigned char)(8 + scanlineInstability * 10 + (y % 4 == 0 ? 6 : 0));
        SpriteRenderer::drawHLine(offset, y, 160 - abs(offset), {0, 0, 0, alpha});
    }

    // Phosphor persistence — ChatGPT leaves afterimages
    float smearRate = 6.0f + phosphorPersistence * 14.0f;
    for (int y = 3; y < 160; y += (int)(11 - phosphorPersistence * 4)) {
        float smear = sinf(globalT * 0.6f + y * 0.05f) * 0.5f + 0.5f;
        Color ph = {(unsigned char)(40 + (int)(chatgptScar * 20)), 60, 50,
                    (unsigned char)(smearRate + smear * 8)};
        SpriteRenderer::drawHLine(0, y, 160, ph);
    }

    // CRT curvature warp during compute stress
    if (crtCurvature > 0.05f) {
        for (int y = 0; y < 160; y += 5) {
            float edge = (float)y / 160.0f - 0.5f;
            int warp = (int)(edge * edge * crtCurvature * 12.0f * (y < 80 ? -1 : 1));
            SpriteRenderer::drawHLine(warp, y, 160 - abs(warp) * 2,
                {0, 0, 0, (unsigned char)(crtCurvature * 25)});
        }
    }

    // Thermal haze
    if (thermalHaze > 0.1f) {
        for (int y = 130; y < 160; y += 3) {
            Color haze = {220, 80, 40, (unsigned char)(thermalHaze * 18)};
            SpriteRenderer::drawHLine((int)(sinf(globalT + y) * 2), y, 150, haze);
        }
    }

    // RGB separation — elevated after panic + ChatGPT
    float chroma = scanlineInstability + chatgptScar * 0.4f;
    if (chroma > 0.15f || sceneIndex == 7 || sceneIndex == 0) {
        unsigned char ca = (unsigned char)(8 + chroma * 18 + drift * 8);
        for (int y = 0; y < 160; y += 5) {
            int shift = (int)(syncDrift * 4);
            SpriteRenderer::drawPixel(1 + shift, y, {180, 40, 40, ca});
            SpriteRenderer::drawPixel(158 - shift, y, {40, 80, 180, ca});
        }
    }

    // Terminal bloom — permanent elevation post-ChatGPT
    float bloom = terminalGlow;
    if (sceneIndex == 7) bloom = std::max(bloom, 0.35f + sceneProgress * 0.25f);
    if (sceneIndex == 0) bloom = std::max(bloom, 0.2f);
    if (bloom > 0.05f) {
        Color b = {80, 200, 90, (unsigned char)(12 * bloom * flicker)};
        SpriteRenderer::drawRect(0, 0, 160, 3, b);
        SpriteRenderer::drawRect(0, 157, 160, 3, b);
    }

    // Capital stain residue
    if (capitalStain > 0.1f) {
        Color stain = {255, 190, 40, (unsigned char)(capitalStain * 12)};
        SpriteRenderer::drawHLine(0, 154, 160, stain);
    }

    // Vignette — institutional weight increases
    int vig = 6 + (int)(globalWear * 3);
    for (int i = 0; i < vig; i++) {
        unsigned char va = (unsigned char)(10 + i * 4 + globalWear * 8);
        SpriteRenderer::drawHLine(0, i, 160, {0, 0, 0, va});
        SpriteRenderer::drawHLine(0, 159 - i, 160, {0, 0, 0, va});
        SpriteRenderer::drawVLine(i, 0, 160, {0, 0, 0, va});
        SpriteRenderer::drawVLine(159 - i, 0, 160, {0, 0, 0, va});
    }

    // Burn-in grid — deepens with wear
    Color burn = {30, 40, 35, (unsigned char)(4 + fatigue * 5 + globalWear * 8)};
    SpriteRenderer::drawGrid(0, 0, 16, 16, 10, burn);

    // Cartridge contact flicker
    if (flicker < 0.97f) {
        Color flick = {0, 0, 0, (unsigned char)((1.0f - flicker) * 50)};
        SpriteRenderer::drawRect(0, 0, 160, 160, flick);
    }

    // Scene exhaustion overlay
    float exhaust = 0.0f;
    if (sceneIndex == 5) exhaust = 0.06f + sceneProgress * 0.12f + computeStress * 0.1f;
    else if (sceneIndex == 8) exhaust = 0.08f + sceneProgress * 0.14f;
    else if (sceneIndex == 9) exhaust = 0.1f + sceneProgress * 0.15f + globalWear * 0.1f;
    else exhaust = globalWear * 0.04f + chatgptScar * 0.05f;
    if (exhaust > 0.01f) {
        SpriteRenderer::drawRect(0, 0, 160, 160, {20, 10, 30, (unsigned char)(exhaust * 80)});
    }

    // Signal overload — brief machine failure
    if (overloadAmount > 0.05f) {
        float o = overloadAmount * (overloadTimer > 0 ? 1.0f : 0.4f);
        // CRT roll
        int roll = (int)(sinf(globalT * 40.0f) * o * 8.0f);
        for (int y = 0; y < 160; y += 1) {
            Color rollC = {200, 200, 210, (unsigned char)(o * 30)};
            SpriteRenderer::drawHLine(roll, y, 160 - abs(roll), rollC);
        }
        // White phosphor burst
        if (overloadTimer > 0.15f) {
            Color burst = {255, 255, 255, (unsigned char)(o * 60)};
            SpriteRenderer::drawRect(0, 0, 160, 160, burst);
        }
        // Geometry desync — offset column tears
        for (int x = 0; x < 160; x += 13) {
            int tear = (int)(o * 6 * sinf(globalT * 20 + x));
            SpriteRenderer::drawVLine(x, tear, 160 - abs(tear), {255, 255, 255, (unsigned char)(o * 25)});
        }
    }
}
