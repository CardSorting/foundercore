#include "PacketFlow.h"
#include "SpriteRenderer.h"
#include <cmath>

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
        float dx = p.x2 - p.x1;
        float dy = p.y2 - p.y1;
        float t = p.t;
        float jitterX = routeJitter > 0.01f
            ? sinf(t * 40.0f + p.x1) * routeJitter * 0.8f : 0.0f;
        float jitterY = routeJitter > 0.01f
            ? cosf(t * 35.0f + p.y1) * routeJitter * 0.6f : 0.0f;

        if (liquidCapital) {
            jitterX += sinf(t * 12.0f + p.y1 * 0.1f) * 2.5f;
            jitterY += cosf(t * 10.0f) * 1.8f;
        }

        float x = p.x1 + dx * t + jitterX;
        float y = p.y1 + dy * t + jitterY;

        // Compute gravity — routes bend toward infrastructure centers
        if (gravityPull > 0.01f && gravityCX >= 0) {
            float gx = gravityCX - x;
            float gy = gravityCY - y;
            float bend = gravityPull * t * (1.0f - t) * 4.0f;
            x += gx * bend * 0.08f;
            y += gy * bend * 0.08f;
        }
        int ix = (int)x, iy = (int)y;

        // Routing path — faint infrastructure wire
        int steps = 12;
        for (int s = 0; s < steps; s++) {
            float f = p.t - (float)s * 0.02f;
            if (f < 0.0f) continue;
            int px = (int)(p.x1 + dx * f);
            int py = (int)(p.y1 + dy * f);
            unsigned char a = (unsigned char)(30 + (steps - s) * 8);
            SpriteRenderer::drawPixel(px, py, {p.color.r, p.color.g, p.color.b, a});
        }

        // Packet head — sharp transient, global routing chirp
        SpriteRenderer::drawPixel(ix, iy, p.color);
        SpriteRenderer::drawPixel(ix + 1, iy, p.color);
        SpriteRenderer::drawPixel(ix, iy + 1, {p.color.r, p.color.g, p.color.b, 200});
        SpriteRenderer::drawPixel(ix - 1, iy, {p.color.r, p.color.g, p.color.b, 140});
        SpriteRenderer::drawPixel(ix - 2, iy, {p.color.r, p.color.g, p.color.b, 70});

        // Dead route — terminates abruptly, capital pools at inactive node
        if (!p.loop && p.t >= 0.98f) {
            Color pool = {p.color.r, p.color.g, p.color.b, 90};
            SpriteRenderer::drawCircleOutline(ix, iy, 4, pool);
            SpriteRenderer::drawPixel(ix, iy + 1, {p.color.r, p.color.g, p.color.b, 50});
        }
    }
}

void PacketFlow::setComputeGravity(float cx, float cy, float pull) {
    gravityCX = cx;
    gravityCY = cy;
    gravityPull = pull;
}

void PacketFlow::clear() {
    packets.clear();
    gravityCX = -1.0f;
    gravityCY = -1.0f;
    gravityPull = 0.0f;
    liquidCapital = false;
}