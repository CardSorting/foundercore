#include "NodeSprite.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float Node::drawSize(float t) const {
    float pulse = sinf(t * pulseSpeed * 2.0f * (float)M_PI + pulsePhase) * pulseAmp;
    return size * (1.0f + pulse);
}

void Node::update(float dt) {
    // nodes are stateless beyond what drawSize computes from global t
}

Node& NodeSprite::add(float x, float y, float size, Color c, const std::string& label) {
    nodes.push_back({x, y, size, (float)(nodes.size() * 0.7f), 2.0f, 0.3f, c, label, true});
    return nodes.back();
}

void NodeSprite::updateAll(float dt) {
    for (auto& n : nodes) n.update(dt);
}

void NodeSprite::drawAll() {
    for (auto& n : nodes) {
        if (!n.visible) continue;
        float sz = n.drawSize((float)GetTime());
        int isz = (int)sz;
        SpriteRenderer::drawCircle((int)n.x, (int)n.y, isz, n.color);
        // Core glow
        SpriteRenderer::drawCircle((int)n.x, (int)n.y, isz/2, {255,255,255,180});
        if (!n.label.empty()) {
            TextBox::drawString(n.label, (int)n.x + isz + 3, (int)n.y - 3, n.color);
        }
    }
}

void NodeSprite::clear() {
    nodes.clear();
}

Node& NodeSprite::get(int i) {
    return nodes[i];
}

int NodeSprite::count() const {
    return (int)nodes.size();
}

void NodeSprite::grid(float ox, float oy, int cols, int rows, float spacing, float size, Color c) {
    for (int r = 0; r < rows; r++)
        for (int co = 0; co < cols; co++)
            add(ox + co * spacing, oy + r * spacing, size, c);
}

void NodeSprite::ring(float cx, float cy, float radius, int count, float size, Color c) {
    for (int i = 0; i < count; i++) {
        float angle = (float)i / count * 2.0f * (float)M_PI;
        float nx = cx + cosf(angle) * radius;
        float ny = cy + sinf(angle) * radius;
        add(nx, ny, size, c);
    }
}

void NodeSprite::orbit(Node& center, std::vector<Node>& satellites, float radius, float t) {
    for (int i = 0; i < (int)satellites.size(); i++) {
        float angle = t * 1.5f + (float)i / satellites.size() * 2.0f * (float)M_PI;
        satellites[i].x = center.x + cosf(angle) * radius;
        satellites[i].y = center.y + sinf(angle) * radius;
    }
}