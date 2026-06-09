#include "ArchaeologyLayer.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include <cmath>
#include <algorithm>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static Color arch(Color c, unsigned char a) {
    return {c.r, c.g, c.b, a};
}

void ArchaeologyLayer::onSceneEnter(int sceneIndex, int fromScene) {
    if (sceneIndex == 4 && !doctrineRecorded) {
        const char* labels[] = {"SAFETY", "ALIGN", "HUMAN"};
        for (int i = 0; i < 3; i++) {
            float angle = (float)i * 2.0f * (float)M_PI / 3.0f;
            DoctrineEcho d{};
            d.x = 80.0f + cosf(angle) * 28.0f;
            d.y = 72.0f + sinf(angle) * 22.0f;
            strncpy(d.label, labels[i], sizeof(d.label) - 1);
            d.alpha = 1.0f;
            doctrineEchoes.push_back(d);
        }
        doctrineRecorded = true;
    }

    if (sceneIndex == 5 && deadRoutes.size() < MAX_DEAD_ROUTES) {
        DeadRouteGhost r{};
        r.x1 = 20; r.y1 = 140; r.x2 = 60; r.y2 = 90;
        r.progress = 0.0f; r.fade = 0.7f;
        deadRoutes.push_back(r);
        r = {};
        r.x1 = 140; r.y1 = 140; r.x2 = 100; r.y2 = 95;
        r.progress = 0.0f; r.fade = 0.6f;
        deadRoutes.push_back(r);
    }

    if (sceneIndex == 8 || sceneIndex == 9) {
        almostFutureTimer = 0.0f;
        almostFutureStrength = 0.0f;
    }
}

void ArchaeologyLayer::onLoopRestart(bool hardReset) {
    if (hardReset) {
        doctrineDecay = 0.0f;
        archiveDepth = 0.0f;
        archivalInstability = 0.0f;
        doctrineRecorded = false;
        fossilNodeFrameShown = false;
        fossilSyncPulseShown = false;
        fossilGlyphShown = false;
        audioDoctrineOnce = false;
        audioStartupOnce = false;
        audioObsoleteIntervalOnce = false;
        extinctSwarms.clear();
        deadRoutes.clear();
        doctrineEchoes.clear();
        fossilMotifs.clear();
    }
}

void ArchaeologyLayer::update(int sceneIndex, float progress, float dt,
                               const TemporalScarring& scar,
                               const InterpretationLayer& interp) {
    float episode = (sceneIndex + progress) / 10.0f;
    archiveDepth = std::min(1.0f, archiveDepth + dt * 0.018f + episode * 0.002f);

    if (sceneIndex > 4)
        doctrineDecay = std::min(1.0f, doctrineDecay + dt * 0.035f);
    if (sceneIndex == 4)
        doctrineDecay = std::max(0.0f, doctrineDecay - dt * 0.5f);

    for (auto& d : doctrineEchoes)
        d.alpha = std::max(0.0f, 1.0f - doctrineDecay * 1.2f);

    for (size_t ri = 0; ri < deadRoutes.size(); ri++) {
        auto& r = deadRoutes[ri];
        if (!r.terminated) {
            r.progress += dt * 0.25f;
            if (r.progress >= 0.65f + (float)(ri % 3) * 0.08f) {
                r.terminated = true;
                r.fade = 0.5f;
            }
        } else {
            r.fade = std::max(0.0f, r.fade - dt * 0.12f);
        }
    }

    for (auto& s : extinctSwarms) {
        s.flicker += dt * (8.0f + s.x * 0.01f);
        if (!s.permanent)
            s.life = std::max(0.0f, s.life - dt * (0.8f + archivalInstability * 0.3f));
        else
            s.life = std::max(0.08f, s.life - dt * 0.02f);
    }
    extinctSwarms.erase(
        std::remove_if(extinctSwarms.begin(), extinctSwarms.end(),
            [](const ExtinctStartup& s) { return !s.permanent && s.life <= 0.01f; }),
        extinctSwarms.end());

    for (auto& f : fossilMotifs) {
        if (!f.extinct)
            f.life = std::max(0.0f, f.life - dt * 0.15f);
        if (f.life <= 0.05f) f.extinct = true;
    }

    // Failed startup swarms — emerge, flicker, vanish forever
    if ((sceneIndex == 8 || sceneIndex == 9) && extinctSwarms.size() < MAX_EXTINCT) {
        float spawnRate = sceneIndex == 8 ? 1.8f : 2.5f;
        almostFutureTimer += dt;
        if (almostFutureTimer > spawnRate) {
            almostFutureTimer = 0.0f;
            ExtinctStartup s{};
            s.x = 18.0f + fmodf(almostFutureTimer * 47.0f + extinctSwarms.size() * 31.0f, 124.0f);
            s.y = 44.0f + fmodf(extinctSwarms.size() * 19.0f, 72.0f);
            s.life = 0.55f + (float)(extinctSwarms.size() % 4) * 0.1f;
            s.flicker = 0.0f;
            extinctSwarms.push_back(s);
        }
    }

    // Almost-future — rival structure briefly organizing then collapsing
    if (sceneIndex == 8 && progress > 0.35f && progress < 0.55f)
        almostFutureStrength = std::min(1.0f, almostFutureStrength + dt * 2.5f);
    else
        almostFutureStrength = std::max(0.0f, almostFutureStrength - dt * 1.8f);

    // Extinct visual fossils — appear once, never return
    if (sceneIndex == 2 && progress > 0.4f && !fossilNodeFrameShown
        && fossilMotifs.size() < MAX_FOSSILS) {
        fossilNodeFrameShown = true;
        fossilMotifs.push_back({0, 48, 72, 1.0f, 2, false});
        pendingOnceMotif = 0.35f;
    }
    if (sceneIndex == 6 && progress > 0.6f && !fossilSyncPulseShown
        && fossilMotifs.size() < MAX_FOSSILS) {
        fossilSyncPulseShown = true;
        fossilMotifs.push_back({1, 80, 48, 1.0f, 6, false});
        if (!audioObsoleteIntervalOnce) {
            pendingOnceMotif = 0.55f;
            audioObsoleteIntervalOnce = true;
        }
    }
    if (sceneIndex == 7 && progress > 0.85f && !fossilGlyphShown
        && fossilMotifs.size() < MAX_FOSSILS) {
        fossilGlyphShown = true;
        fossilMotifs.push_back({2, 120, 90, 1.0f, 7, false});
    }

    if (sceneIndex == 8 && !extinctSwarms.empty() && !audioStartupOnce) {
        pendingOnceMotif = std::max(pendingOnceMotif, 0.4f);
        audioStartupOnce = true;
    }
    if (doctrineDecay > 0.65f && !audioDoctrineOnce) {
        pendingOnceMotif = std::max(pendingOnceMotif, 0.45f);
        audioDoctrineOnce = true;
    }

    // Archival instability — rare historical corruption, not horror
    float glitchChance = archiveDepth * 0.3f + scar.globalWear * 0.2f + doctrineDecay * 0.15f;
    archivalInstability += (glitchChance - archivalInstability) * dt * 0.5f;
    if (archivalInstability > 0.55f && (rand() % 900) == 0)
        archivalInstability = std::min(1.0f, archivalInstability + 0.15f);
    archivalInstability = std::max(0.0f, archivalInstability - dt * 0.08f);

    // Permanent extinct traces for race map
    if (sceneIndex == 9 && progress > 0.3f && extinctSwarms.size() < MAX_EXTINCT) {
        for (int i = 0; i < 3; i++) {
            bool exists = false;
            for (auto& s : extinctSwarms) {
                if (s.permanent && (int)s.x == 24 + i * 38) { exists = true; break; }
            }
            if (!exists) {
                ExtinctStartup s{};
                s.x = 24.0f + i * 38.0f;
                s.y = 100.0f + (float)(i % 2) * 12.0f;
                s.life = 0.25f;
                s.permanent = true;
                extinctSwarms.push_back(s);
            }
        }
    }
}

void ArchaeologyLayer::drawUnderlay(int sceneIndex, float t, float progress,
                                     const Palette& pal) {
    // Dead routing systems — paths leading nowhere
    for (auto& r : deadRoutes) {
        if (r.fade < 0.02f) continue;
        float dx = r.x2 - r.x1, dy = r.y2 - r.y1;
        float end = r.terminated ? r.progress : 1.0f;
        int steps = (int)(end * 14);
        unsigned char baseA = (unsigned char)(r.fade * 35 * (1.0f - doctrineDecay * 0.3f));
        Color routeC = arch(pal.dim(), baseA);
        for (int s = 0; s < steps; s++) {
            float f = (float)s / 14.0f;
            int px = (int)(r.x1 + dx * f);
            int py = (int)(r.y1 + dy * f);
            SpriteRenderer::drawPixel(px, py, routeC);
        }
        if (r.terminated) {
            int tx = (int)(r.x1 + dx * end);
            int ty = (int)(r.y1 + dy * end);
            SpriteRenderer::drawPixel(tx, ty, arch(pal.accent(), (unsigned char)(r.fade * 50)));
            SpriteRenderer::drawCircleOutline(tx, ty, 3, arch(pal.dim(), (unsigned char)(r.fade * 30)));
        }
    }

    // Compute archaeology — buried early paradigms beneath megastructures
    if (sceneIndex >= 5) {
        float bury = std::min((sceneIndex - 4 + progress) * 0.2f, 1.0f);
        Color remnant = arch({45, 90, 65, 255}, (unsigned char)(bury * 40));
        for (int i = 0; i < 4; i++) {
            int rx = 22 + i * 18;
            int ry = 145 - (int)(bury * 8);
            SpriteRenderer::drawRect(rx, ry, 8, 4, remnant);
            SpriteRenderer::drawRectOutline(rx, ry, 8, 4, arch(pal.dim(), (unsigned char)(bury * 25)));
        }
        if (sceneIndex >= 5 && archiveDepth > 0.2f) {
            SpriteRenderer::drawCircleOutline(36, 142, 6,
                arch(pal.dim(), (unsigned char)(archiveDepth * 20)));
            TextBox::drawString("v0", 32, 138, arch(pal.dim(), (unsigned char)(archiveDepth * 60)));
        }
    }

    // Obsolete routing geometry — faded infrastructure maps
    if (archiveDepth > 0.35f && sceneIndex >= 3) {
        Color mapC = arch(pal.dim(), (unsigned char)(archiveDepth * 12));
        for (int x = 20; x < 140; x += 24)
            SpriteRenderer::drawHLine(x, 148, 12, mapC);
    }
}

void ArchaeologyLayer::drawOverlay(int sceneIndex, float t, float progress,
                                    const Palette& pal) {
    // Abandoned alignment language — fragment, fade, weak echoes
    if (doctrineDecay > 0.05f || sceneIndex > 4) {
        for (auto& d : doctrineEchoes) {
            if (d.alpha < 0.03f) continue;
            unsigned char a = (unsigned char)(d.alpha * 80 * (1.0f - doctrineDecay * 0.5f));
            Color frag = arch(pal.fg(), a);
            int fx = (int)d.x + (int)(sinf(t * 0.5f + d.y) * doctrineDecay * 4);
            int fy = (int)d.y + (int)(doctrineDecay * 6);
            if (doctrineDecay > 0.5f) {
                SpriteRenderer::drawRect(fx - 4, fy - 2, 8, 4, arch(pal.accent(), (unsigned char)(a / 2)));
                SpriteRenderer::drawPixel(fx, fy, frag);
            } else {
                SpriteRenderer::drawRectOutline(fx - 8, fy - 3, 16, 6, frag);
                TextBox::drawString(d.label, fx - 7, fy - 2, arch(pal.bg(), a));
            }
        }
    }

    // Failed startup swarms — flicker then disappear
    for (auto& s : extinctSwarms) {
        if (s.life < 0.02f && !s.permanent) continue;
        float flick = sinf(s.flicker * 12.0f) * 0.5f + 0.5f;
        unsigned char a = (unsigned char)((s.permanent ? 0.2f : s.life) * flick * 140);
        int sx = (int)s.x, sy = (int)s.y;
        float sz = 2.0f + (s.permanent ? 1.0f : s.life * 3.0f);
        SpriteRenderer::drawCircle(sx, sy, (int)sz, arch(pal.accent(), a));
        if (!s.permanent && s.life > 0.2f)
            SpriteRenderer::drawCircle(sx, sy, (int)(sz / 2), arch({255, 255, 255, 255}, (unsigned char)(a * 0.6f)));
        if (s.permanent)
            SpriteRenderer::drawPixel(sx, sy + 4, arch(pal.dim(), (unsigned char)(a * 0.5f)));
    }

    // Almost-future — rival structure collapsing
    if (almostFutureStrength > 0.05f && sceneIndex == 8) {
        int ax = 80, ay = 88;
        float str = almostFutureStrength * (1.0f - doctrineDecay * 0.3f);
        for (int i = 0; i < 5; i++) {
            float angle = (float)i / 5 * 2.0f * (float)M_PI + t * 0.3f;
            int nx = ax + (int)(cosf(angle) * (18 * str));
            int ny = ay + (int)(sinf(angle) * (12 * str));
            SpriteRenderer::drawCircle(nx, ny, 2, arch(pal.alt(), (unsigned char)(str * 90)));
        }
        SpriteRenderer::drawCircleOutline(ax, ay, (int)(14 * str),
            arch(pal.fg(), (unsigned char)(str * 40)));
    }

    // Visual fossils — extinct motifs
    for (auto& f : fossilMotifs) {
        if (f.life < 0.02f && f.extinct) continue;
        unsigned char a = (unsigned char)(f.life * 55);
        switch (f.type) {
            case 0:
                SpriteRenderer::drawRectOutline((int)f.x - 6, (int)f.y - 6, 12, 12,
                    arch(pal.dim(), a));
                SpriteRenderer::drawCircleOutline((int)f.x, (int)f.y, 8, arch(pal.accent(), (unsigned char)(a / 2)));
                break;
            case 1:
                for (int p = 0; p < 4; p++)
                    SpriteRenderer::drawHLine((int)f.x - 10 + p * 5, (int)f.y, 4,
                        arch(pal.fg(), (unsigned char)(a * (0.5f + 0.5f * sinf(t * 3 + p)))));
                break;
            case 2:
                SpriteRenderer::drawDiamond((int)f.x, (int)f.y, 3, arch(pal.accent(), a));
                SpriteRenderer::drawVLine((int)f.x, (int)f.y - 5, 10, arch(pal.dim(), (unsigned char)(a / 2)));
                break;
            default: break;
        }
    }

    // Archival glitches — historical corruption
    if (archivalInstability > 0.4f) {
        int glitchY = (int)(fmodf(t * 17.0f, 160.0f));
        Color gc = arch(pal.fg(), (unsigned char)(archivalInstability * 18));
        SpriteRenderer::drawHLine(0, glitchY, 160, gc);
        if (archivalInstability > 0.6f && (int)(t * 3) % 5 == 0) {
            SpriteRenderer::drawRect(0, glitchY - 2, 160, 4,
                arch(pal.bg(), (unsigned char)(archivalInstability * 30)));
        }
    }
    if (archivalInstability > 0.5f && sceneIndex >= 7) {
        for (int i = 0; i < 3; i++) {
            int gx = (int)(fmodf(t * 11.0f + i * 53.0f, 140.0f)) + 10;
            int gy = (int)(fmodf(t * 7.0f + i * 37.0f, 120.0f)) + 20;
            TextBox::drawString("???", gx, gy, arch(pal.dim(), (unsigned char)(archivalInstability * 40)));
        }
    }

    // Final race map — archaeological residue
    if (sceneIndex == 9) {
        float residue = 0.3f + archiveDepth * 0.5f + doctrineDecay * 0.2f;
        Color deadC = arch(pal.dim(), (unsigned char)(residue * 35));
        for (int i = 0; i < 6; i++) {
            int dx = 18 + i * 22;
            int dy = 108 + (int)(sinf(t * 0.4f + i) * 2);
            SpriteRenderer::drawPixel(dx, dy, deadC);
            SpriteRenderer::drawPixel(dx + 1, dy, arch(pal.accent(), (unsigned char)(residue * 20)));
        }
        for (auto& r : deadRoutes) {
            if (r.fade < 0.1f) continue;
            int mx = (int)((r.x1 + r.x2) * 0.5f);
            int my = (int)((r.y1 + r.y2) * 0.5f);
            SpriteRenderer::drawCircleOutline(mx, my, 4, arch(pal.dim(), (unsigned char)(residue * 30)));
        }
        if (doctrineDecay > 0.4f) {
            TextBox::drawString("ALIGN?", 12, 132, arch(pal.dim(), (unsigned char)(residue * 50)));
        }
        SpriteRenderer::drawHLine(8, 142, 144,
            arch(pal.dim(), (unsigned char)(residue * 25)));
    }
}

float ArchaeologyLayer::audioForgottenHarmonic() const {
    return archiveDepth * 0.4f * (1.0f - doctrineDecay * 0.3f);
}

float ArchaeologyLayer::audioAbandonedRhythm() const {
    float swarm = 0.0f;
    for (auto& s : extinctSwarms)
        if (!s.permanent && s.life > 0.1f) swarm += s.life * 0.15f;
    return std::min(swarm, 0.6f) + archiveDepth * 0.15f;
}

float ArchaeologyLayer::audioDoctrineEcho() const {
    if (doctrineDecay < 0.1f) return 0.0f;
    float echo = doctrineDecay * 0.35f;
    for (auto& d : doctrineEchoes)
        echo += d.alpha * 0.08f;
    return std::min(echo, 0.7f);
}

float ArchaeologyLayer::audioArchiveInstability() const {
    return archivalInstability * 0.5f;
}

void ArchaeologyLayer::consumeOnceMotif() {
    pendingOnceMotif = 0.0f;
}

float ArchaeologyLayer::audioOnceMotif() const {
    return pendingOnceMotif;
}
