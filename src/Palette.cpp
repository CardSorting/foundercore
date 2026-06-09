#include "Palette.h"

// GBC-inspired: each scene gets 4–8 colors

Palette Palette::panic() {
    return {{
        {18, 18, 24, 255},     // dark bg
        {220, 60, 60, 255},    // alert red
        {255, 200, 60, 255},   // warning yellow
        {240, 240, 240, 255},  // text white
        {100, 100, 120, 255},  // dim gray
    }};
}

Palette Palette::rewind() {
    return {{
        {12, 16, 32, 255},     // deep blue bg
        {80, 140, 220, 255},   // cool blue
        {40, 200, 180, 255},   // teal accent
        {180, 200, 230, 255},  // light text
        {40, 60, 100, 255},    // dim
    }};
}

Palette Palette::giants() {
    return {{
        {20, 20, 28, 255},     // dark
        {60, 60, 80, 255},     // tower gray
        {100, 220, 100, 255},  // neon green AI core
        {180, 180, 200, 255},  // text
        {255, 180, 40, 255},   // Google yellow
        {80, 160, 255, 255},   // Meta blue
    }};
}

Palette Palette::openai() {
    return {{
        {16, 24, 16, 255},     // dark green
        {60, 200, 80, 255},    // OpenAI green
        {240, 240, 240, 255},  // white
        {80, 120, 80, 255},    // dim green
        {200, 240, 200, 255},  // pale
    }};
}

Palette Palette::mission() {
    return {{
        {24, 20, 12, 255},     // warm dark
        {240, 180, 50, 255},   // gold
        {220, 120, 40, 255},   // orange
        {200, 180, 140, 255},  // warm text
        {80, 60, 30, 255},     // dim brown
    }};
}

Palette Palette::compute() {
    return {{
        {14, 10, 28, 255},     // deep purple
        {100, 60, 200, 255},   // purple
        {40, 220, 220, 255},   // cyan
        {180, 160, 220, 255},  // text
        {220, 80, 200, 255},   // magenta accent
    }};
}

Palette Palette::microsoft() {
    return {{
        {14, 18, 28, 255},     // dark
        {40, 120, 220, 255},   // Microsoft blue
        {240, 240, 240, 255},  // white
        {60, 80, 140, 255},    // dim blue
        {40, 200, 200, 255},   // cloud cyan
    }};
}

Palette Palette::chatgpt() {
    return {{
        {16, 20, 16, 255},     // dark terminal
        {80, 240, 100, 255},   // bright green
        {200, 240, 200, 255},  // light green text
        {40, 100, 50, 255},    // dim green
        {240, 220, 60, 255},   // token gold
    }};
}

Palette Palette::pivot() {
    return {{
        {20, 16, 12, 255},     // dark
        {240, 140, 40, 255},   // orange
        {255, 210, 60, 255},   // gold/capital
        {220, 200, 180, 255},  // text
        {200, 60, 40, 255},    // alert red
    }};
}

Palette Palette::racemap() {
    return {{
        {10, 14, 20, 255},     // dark
        {80, 200, 120, 255},   // OpenAI green
        {60, 140, 240, 255},   // Microsoft blue
        {240, 200, 60, 255},   // Google yellow
        {200, 120, 60, 255},   // Anthropic orange
        {100, 160, 240, 255},  // Meta blue
        {160, 160, 180, 255},  // text
    }};
}