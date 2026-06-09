#pragma once
#include "raylib.h"
#include "Palette.h"
#include <string>

// [LAYER: CORE] — TextBox: renders headlines, captions, and metadata
struct TextBox {
    static void headline(const std::string& text, int y, const Palette& pal);
    static void caption(const std::string& text, int y, const Palette& pal);
    static void label(const std::string& text, int x, int y, int size, Color c);
    static void centerLabel(const std::string& text, int y, Color c);
    static void drawChar(char ch, int x, int y, Color c);
    static void drawString(const std::string& text, int x, int y, Color c);

    // 3x5 pixel font (tiny GBC style)
    static constexpr int charW = 4;   // 3px char + 1px spacing
    static constexpr int charH = 6;   // 5px char + 1px spacing
    static int textWidth(const std::string& text);
};