#pragma once
#include "Palette.h"
#include <vector>
#include <string>
#include <cstdint>

// [LAYER: PLUMBING] — Temporal scarring: the machine remembers too much.
// Surviving institutional artifact — fatigue, residue, temporal scars.

struct PhosphorGhost {
    int x = 0, y = 0;
    Color color{};
    float life = 1.0f;
    float decay = 0.15f;
};

struct MemoryGhost {
    float x = 0, y = 0;
    Color color{};
    float alpha = 0.0f;
    int originScene = -1;
    char label[12] = {};
};

struct BurnMark {
    int x = 0, y = 0, w = 0, h = 0;
    Color color{};
    float intensity = 0.0f;
};

struct TemporalScarring {
    // Cumulative episode wear (0 = fresh cartridge, 1 = exhausted)
    float globalWear = 0.0f;
    float colorPressure = 0.0f;

    // Permanent scars
    float panicScar = 0.0f;
    float chatgptScar = 0.0f;
    float capitalStain = 0.0f;
    bool chatgptThresholdCrossed = false;
    bool panicExperienced = false;

    // Active stress
    float computeStress = 0.0f;
    float scanlineInstability = 0.0f;
    float phosphorPersistence = 0.0f;
    float terminalGlow = 0.0f;
    float thermalHaze = 0.0f;
    float crtCurvature = 0.0f;

    // Lost cartridge
    float cartridgeFlicker = 0.0f;
    float syncDrift = 0.0f;
    float bootInconsistency = 1.0f;
    double episodeClock = 0.0;

    // Signal overload (brief failure → recover)
    float overloadAmount = 0.0f;
    float overloadTimer = 0.0f;

    int highestSceneReached = 0;
    int prevScene = -1;

    std::vector<PhosphorGhost> phosphorGhosts;
    std::vector<MemoryGhost> memoryGhosts;
    std::vector<BurnMark> burnMarks;

    static constexpr int MAX_MEMORY_GHOSTS = 10;
    static constexpr int MAX_PHOSPHOR = 24;
    static constexpr int MAX_BURNS = 8;

    void update(int sceneIndex, float progress, float dt, float sceneTime);
    void onSceneEnter(int sceneIndex, int fromScene);
    void onLoopRestart(bool hardReset);

    void triggerOverload(float intensity);
    void addMemoryGhost(float x, float y, Color c, int scene, const char* label = nullptr);
    void addPhosphorGhost(int x, int y, Color c, float life = 0.6f);
    void addBurnMark(int x, int y, int w, int h, Color c, float intensity);

    float institutionalWeathering() const;
    float packetJitter() const;
    Palette fatiguePalette(const Palette& base) const;

    void drawMemoryGhosts(float t);
    void drawPhosphorResidue(float t);
    void drawBurnMarks();
    void applyCrtLayer(int sceneIndex, float sceneTime, float sceneProgress);
    void drawPremonition(int sceneIndex, float t, float progress);
};
