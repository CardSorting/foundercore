#include "TimelineBar.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include <cmath>

void TimelineBar::addEvent(const std::string& label, int year, float pos) {
    events.push_back({label, year, pos});
}

void TimelineBar::setScroll(float speed, bool rev) {
    scrollSpeed = speed;
    reverse = rev;
}

void TimelineBar::update(float dt) {
    scrollPos += scrollSpeed * dt;
    if (scrollPos > 1.0f) scrollPos -= 1.0f;
    if (scrollPos < 0.0f) scrollPos += 1.0f;
}

void TimelineBar::draw(int y, int w, const Palette& pal) {
    // Background bar
    SpriteRenderer::drawRect(0, y, w, 10, pal.bg());
    SpriteRenderer::drawHLine(0, y, w, pal.dim());
    SpriteRenderer::drawHLine(0, y + 9, w, pal.dim());

    // Tick marks for events
    for (auto& ev : events) {
        float ex = (reverse ? (1.0f - ev.position) : ev.position);
        ex = fmodf(ex + scrollPos, 1.0f);
        int tx = (int)(ex * w);
        if (tx >= 0 && tx < w) {
            SpriteRenderer::drawVLine(tx, y + 1, 8, pal.accent());
            // Year label below
            std::string yr = std::to_string(ev.year);
            TextBox::drawString(yr, tx - TextBox::textWidth(yr)/2, y + 11, pal.fg());
        }
    }
}