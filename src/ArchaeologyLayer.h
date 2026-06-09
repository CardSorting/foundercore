#pragma once
#include "Palette.h"
#include "TemporalScarring.h"
#include "InterpretationLayer.h"
#include <vector>
#include <cstdint>

// [LAYER: PLUMBING] — Machine archaeology: dead futures preserved as archival residue.
// The cartridge remembers what almost happened.

struct ExtinctStartup {
    float x = 0, y = 0;
    float life = 1.0f;
    float flicker = 0.0f;
    bool permanent = false;
};

struct DeadRouteGhost {
    float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    float progress = 0.0f;
    float fade = 1.0f;
    bool terminated = false;
};

struct DoctrineEcho {
    float x = 0, y = 0;
    char label[12] = {};
    float alpha = 1.0f;
};

struct FossilMotif {
    int type = 0;
    float x = 0, y = 0;
    float life = 1.0f;
    int spawnScene = -1;
    bool extinct = false;
};

struct ArchaeologyLayer {
    float doctrineDecay = 0.0f;
    float archiveDepth = 0.0f;
    float archivalInstability = 0.0f;
    float almostFutureStrength = 0.0f;
    float almostFutureTimer = 0.0f;

    bool doctrineRecorded = false;
    bool fossilNodeFrameShown = false;
    bool fossilSyncPulseShown = false;
    bool fossilGlyphShown = false;
    bool audioDoctrineOnce = false;
    bool audioStartupOnce = false;
    bool audioObsoleteIntervalOnce = false;
    float pendingOnceMotif = 0.0f;

    void consumeOnceMotif();

    std::vector<ExtinctStartup> extinctSwarms;
    std::vector<DeadRouteGhost> deadRoutes;
    std::vector<DoctrineEcho> doctrineEchoes;
    std::vector<FossilMotif> fossilMotifs;

    static constexpr int MAX_EXTINCT = 16;
    static constexpr int MAX_DEAD_ROUTES = 10;
    static constexpr int MAX_FOSSILS = 8;

    void update(int sceneIndex, float progress, float dt,
                const TemporalScarring& scar, const InterpretationLayer& interp);
    void onSceneEnter(int sceneIndex, int fromScene);
    void onLoopRestart(bool hardReset);

    void drawUnderlay(int sceneIndex, float t, float progress, const Palette& pal);
    void drawOverlay(int sceneIndex, float t, float progress, const Palette& pal);

    float audioForgottenHarmonic() const;
    float audioAbandonedRhythm() const;
    float audioDoctrineEcho() const;
    float audioArchiveInstability() const;
    float audioOnceMotif() const;
};
