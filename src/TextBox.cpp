#include "TextBox.h"
#include "SpriteRenderer.h"

// 3x5 bitmap font (GBC-style tiny pixel font)
// Each char is a 3-wide x 5-tall bitmap, packed as 5 rows of 3 bits
// Only uppercase letters, digits, and basic punctuation
struct Glyph {
    unsigned char rows[5]; // each row: bits 2..0 = pixels left to right
};

static const Glyph FONT[128] = {
    // space
    [32] = {{0,0,0,0,0}},
    // !
    [33] = {{2,2,2,0,2}},
    // "
    [34] = {{5,5,0,0,0}},
    // '
    [39] = {{2,2,0,0,0}},
    // -
    [45] = {{0,0,7,0,0}},
    // .
    [46] = {{0,0,0,0,2}},
    // :
    [58] = {{0,2,0,2,0}},
    // 0-9
    [48] = {{7,5,5,5,7}}, // 0
    [49] = {{2,6,2,2,7}}, // 1
    [50] = {{7,1,7,4,7}}, // 2
    [51] = {{7,1,3,1,7}}, // 3
    [52] = {{5,5,7,1,1}}, // 4
    [53] = {{7,4,7,1,7}}, // 5
    [54] = {{7,4,7,5,7}}, // 6
    [55] = {{7,1,1,1,1}}, // 7
    [56] = {{7,5,7,5,7}}, // 8
    [57] = {{7,5,7,1,7}}, // 9
    // A-Z
    [65] = {{7,5,7,5,5}}, // A
    [66] = {{6,5,6,5,6}}, // B
    [67] = {{7,4,4,4,7}}, // C
    [68] = {{6,5,5,5,6}}, // D
    [69] = {{7,4,7,4,7}}, // E
    [70] = {{7,4,7,4,4}}, // F
    [71] = {{7,4,5,5,7}}, // G
    [72] = {{5,5,7,5,5}}, // H
    [73] = {{7,2,2,2,7}}, // I
    [74] = {{1,1,1,5,7}}, // J
    [75] = {{5,6,4,6,5}}, // K
    [76] = {{4,4,4,4,7}}, // L
    [77] = {{5,7,5,5,5}}, // M
    [78] = {{7,5,5,5,5}}, // N
    [79] = {{7,5,5,5,7}}, // O
    [80] = {{7,5,7,4,4}}, // P
    [81] = {{7,5,7,1,1}}, // Q
    [82] = {{7,5,6,5,5}}, // R
    [83] = {{7,4,7,1,7}}, // S
    [84] = {{7,2,2,2,2}}, // T
    [85] = {{5,5,5,5,7}}, // U
    [86] = {{5,5,5,5,2}}, // V
    [87] = {{5,5,5,7,5}}, // W
    [88] = {{5,5,2,5,5}}, // X
    [89] = {{5,5,2,2,2}}, // Y
    [90] = {{7,1,2,4,7}}, // Z
};

void TextBox::drawChar(char ch, int x, int y, Color c) {
    unsigned char uc = (unsigned char)ch;
    if (uc >= 128) return;
    const Glyph& g = FONT[uc];
    for (int row = 0; row < 5; row++) {
        unsigned char bits = g.rows[row];
        if (bits & 4) SpriteRenderer::drawPixel(x,     y + row, c);
        if (bits & 2) SpriteRenderer::drawPixel(x + 1, y + row, c);
        if (bits & 1) SpriteRenderer::drawPixel(x + 2, y + row, c);
    }
}

void TextBox::drawString(const std::string& text, int x, int y, Color c) {
    int cx = x;
    for (char ch : text) {
        drawChar(ch, cx, y, c);
        cx += charW;
    }
}

int TextBox::textWidth(const std::string& text) {
    return (int)text.size() * charW;
}

void TextBox::headline(const std::string& text, int y, const Palette& pal) {
    // Centered, double-height by scaling coordinates
    int w = textWidth(text);
    int x = (160 - w) / 2;
    drawString(text, x, y, pal.fg());
}

void TextBox::caption(const std::string& text, int y, const Palette& pal) {
    int w = textWidth(text);
    int x = (160 - w) / 2;
    drawString(text, x, y, pal.dim());
}

void TextBox::label(const std::string& text, int x, int y, int size, Color c) {
    drawString(text, x, y, c);
}

void TextBox::centerLabel(const std::string& text, int y, Color c) {
    int w = textWidth(text);
    int x = (160 - w) / 2;
    drawString(text, x, y, c);
}