#pragma once
#include "Palette.h"
#include "TemporalScarring.h"
#include "InterpretationLayer.h"
#include "ArchaeologyLayer.h"
#include <vector>
#include <string>
#include <functional>

// [LAYER: CORE] — SceneDirector: manages scene transitions and state
enum class Transition { NONE, WIPE_RIGHT, WIPE_LEFT, WIPE_DOWN, FLASH };

struct Scene {
    std::string headline;
    Palette palette;
    std::function<void(float t, float dt)> update;
    std::function<void(float t)> draw;
    float duration = 6.0f;
};

struct SceneDirector {
    std::vector<Scene> scenes;
    int current = 0;
    float timer = 0.0f;
    Transition transition = Transition::NONE;
    float transTimer = 0.0f;
    float transDuration = 0.4f;
    bool transitioning = false;
    TemporalScarring scarring;
    InterpretationLayer interpretation;
    ArchaeologyLayer archaeology;

    SceneDirector();
    void addScene(Scene s);
    void next();
    void update(float dt);
    void draw();
    const Scene& active() const;
    bool isLast() const;
    int sceneCount() const;
    float progress() const;    // 0..1 within current scene
};