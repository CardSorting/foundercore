#pragma once
#include "raylib.h"
#include <vector>
#include <string>

// [LAYER: PLUMBING] — Palette: GBC-inspired 4–8 color palettes per scene
struct Palette {
    std::vector<Color> colors;

    Palette() = default;
    Palette(std::vector<Color> cols) : colors(std::move(cols)) {}

    Color bg()     const { return colors.empty() ? BLACK : colors[0]; }
    Color fg()     const { return colors.size() < 2 ? WHITE : colors[1]; }
    Color accent() const { return colors.size() < 3 ? WHITE : colors[2]; }
    Color dim()    const { return colors.size() < 4 ? GRAY : colors[3]; }
    Color alt()    const { return colors.size() < 5 ? (colors.size() > 3 ? colors[3] : GRAY) : colors[4]; }
    Color get(int i) const { return i < (int)colors.size() ? colors[i] : BLANK; }

    // Scene-specific palettes
    static Palette panic();      // reds, alerts
    static Palette rewind();     // cool blues
    static Palette giants();     // corporate grays + neon
    static Palette openai();     // green + white
    static Palette mission();    // warm golds
    static Palette compute();    // deep purple + cyan
    static Palette microsoft();  // blue + white
    static Palette chatgpt();    // bright green terminal
    static Palette pivot();      // orange + gold capital
    static Palette racemap();    // multi-color network
};