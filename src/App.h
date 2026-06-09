#pragma once
#include "raylib.h"
#include "PixelCanvas.h"
#include "Palette.h"
#include "SceneDirector.h"
#include "BeatTimeline.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include "TimelineBar.h"
#include "NodeSprite.h"
#include "PacketFlow.h"
#include "FrameExporter.h"
#include "AudioEngine.h"
#include <string>

// [LAYER: CORE] — App: main loop, ties all modules together
struct App {
    int screenW = 512;
    int screenH = 512;
    std::string title = "Foundercore — AI Race Pilot";

    PixelCanvas canvas;
    SceneDirector director;
    BeatTimeline beat;
    SpriteRenderer sprites;
    TextBox textBox;
    TimelineBar timeline;
    NodeSprite nodes;
    PacketFlow packets;
    FrameExporter exporter;
    AudioEngine audio;

    bool running = true;
    bool exportNext = false;
    int exportFrame = 0;
    float autoAdvance = 8.0f;   // seconds per scene
    float sceneTimer = 0.0f;

    App();
    void run();
    void update(float dt);
    void draw();
    void handleInput();
};