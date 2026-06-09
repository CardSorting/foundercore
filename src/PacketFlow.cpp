#include "PacketFlow.h"
#include "SpriteRenderer.h"

Packet& PacketFlow::add(float x1, float y1, float x2, float y2, float speed, Color c, bool loop) {
    packets.push_back({x1, y1, x2, y2, 0.0f, speed, c, true, loop});
    // Stagger start times
    packets.back().t = (float)(packets.size() % 5) * 0.2f;
    return packets.back();
}

void PacketFlow::addPath(const std::vector<std::pair<float,float>>& points, float speed, Color c, int count) {
    for (int i = 0; i < (int)points.size() - 1; i++) {
        for (int j = 0; j < count; j++) {
            add(points[i].first, points[i].second,
                points[i+1].first, points[i+1].second,
                speed, c, true);
        }
    }
}

void PacketFlow::updateAll(float dt) {
    for (auto& p : packets) {
        if (!p.active) continue;
        p.t += p.speed * dt;
        if (p.t > 1.0f) {
            if (p.loop) p.t -= 1.0f;
            else { p.t = 1.0f; p.active = false; }
        }
    }
}

void PacketFlow::drawAll() {
    for (auto& p : packets) {
        if (!p.active) continue;
        float x = p.x1 + (p.x2 - p.x1) * p.t;
        float y = p.y1 + (p.y2 - p.y1) * p.t;
        int ix = (int)x, iy = (int)y;
        SpriteRenderer::drawPixel(ix, iy, p.color);
        // Trail
        SpriteRenderer::drawPixel(ix-1, iy, {p.color.r, p.color.g, p.color.b, 120});
        SpriteRenderer::drawPixel(ix-2, iy, {p.color.r, p.color.g, p.color.b, 60});
    }
}

void PacketFlow::clear() {
    packets.clear();
}