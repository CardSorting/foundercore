#pragma once
#include "raylib.h"
#include "Palette.h"
#include <vector>

// [LAYER: CORE] — PacketFlow: tiny animated packets flowing along paths
struct Packet {
    float x1, y1, x2, y2; // start → end
    float t = 0.0f;       // 0..1 progress
    float speed = 0.5f;
    Color color;
    bool active = true;
    bool loop = true;
};

struct PacketFlow {
    std::vector<Packet> packets;
    float routeJitter = 0.0f;
    float gravityCX = -1.0f;
    float gravityCY = -1.0f;
    float gravityPull = 0.0f;
    bool liquidCapital = false;

    Packet& add(float x1, float y1, float x2, float y2, float speed, Color c, bool loop = true);
    void addPath(const std::vector<std::pair<float,float>>& points, float speed, Color c, int count = 3);
    void updateAll(float dt);
    void drawAll();
    void clear();
    void setRouteJitter(float jitter) { routeJitter = jitter; }
    void setComputeGravity(float cx, float cy, float pull);
    void setLiquidCapital(bool on) { liquidCapital = on; }
};