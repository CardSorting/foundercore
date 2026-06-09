#pragma once
#include "raylib.h"
#include "Palette.h"
#include <vector>
#include <string>

// [LAYER: CORE] — TimelineBar: horizontal timeline ticker at bottom
struct TimelineBar {
    struct Event {
        std::string label;
        int year;
        float position; // 0..1
    };

    std::vector<Event> events;
    float scrollPos = 0.0f;
    float scrollSpeed = 0.0f;
    bool reverse = false;

    void addEvent(const std::string& label, int year, float pos);
    void setScroll(float speed, bool rev = false);
    void update(float dt);
    void draw(int y, int w, const Palette& pal);
};