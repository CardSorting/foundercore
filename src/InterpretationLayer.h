#pragma once
#include "Palette.h"
#include "TemporalScarring.h"

// [LAYER: PLUMBING] — Machine interpretation: history compressed into symbolic forms.
// The cartridge editorializes through recurring civilization motifs.

enum class HistoricalForce {
    AWAKENING_NODE,
    COMPUTE_FORGE,
    CLOUD_EMPIRE,
    SIGNAL_COLONY,
    THRESHOLD_RUPTURE
};

struct InterpretationLayer {
    float computeGravity = 0.0f;
    float capitalPressure = 0.0f;
    float climateShift = 0.0f;
    float awakeningResonance = 0.0f;
    float forgePulse = 0.0f;
    float empireStability = 0.0f;
    float thresholdMemory = 0.0f;

    float computeCenterX = 80.0f;
    float computeCenterY = 100.0f;
    float awakeningCenterX = 80.0f;
    float awakeningCenterY = 52.0f;

    void update(int sceneIndex, float progress, float dt, const TemporalScarring& scar);
    void onSceneEnter(int sceneIndex, int fromScene);

    void drawRecurringMotifs(int sceneIndex, float t, const Palette& pal);
    void drawSymbolicFraming(int sceneIndex, float t, float progress, const Palette& pal);
    void drawClimateLayer(int sceneIndex, float t, const Palette& pal,
                          const TemporalScarring& scar);

    void drawAwakeningSymbol(int cx, int cy, float strength, float t, const Palette& pal);
    void drawForgeSymbol(float rise, float heat, float t, const Palette& pal);
    void drawEmpireBeams(float lockIn, float t, const Palette& pal);
    void drawSignalColony(float t, float progress, const Palette& pal);
    void drawThresholdRupture(int cx, int cy, float strength, float t, const Palette& pal);
    void drawCapitalWeather(float t, float progress, const Palette& pal);
    void drawCivilizationalForces(float t, float progress, const Palette& pal);

    float audioAwakeningEcho() const;
    float audioForgeInvasion() const;
    float audioEmpirePulse() const;
    float audioClimateDensity() const;
};
