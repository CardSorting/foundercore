#pragma once
#include "raylib.h"
#include "Palette.h"
#include <vector>
#include <string>

// [LAYER: CORE] — NodeSprite: animated nodes that pulse, bounce, orbit
struct Node {
    float x, y;
    float size = 4.0f;
    float pulsePhase = 0.0f;
    float pulseSpeed = 2.0f;
    float pulseAmp = 0.3f;
    Color color;
    std::string label;
    bool visible = true;

    float drawSize(float t) const;
    void update(float dt);
};

struct NodeSprite {
    std::vector<Node> nodes;

    Node& add(float x, float y, float size, Color c, const std::string& label = "");
    void updateAll(float dt);
    void drawAll();
    void clear();
    Node& get(int i);
    int count() const;

    // Layout helpers
    void grid(float ox, float oy, int cols, int rows, float spacing, float size, Color c);
    void ring(float cx, float cy, float radius, int count, float size, Color c);
    void orbit(Node& center, std::vector<Node>& satellites, float radius, float t);
};