#include "BeatTimeline.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float BeatTimeline::pulse() const {
    float p = phase();
    // sharp pulse: triangle wave
    if (p < 0.5f) return p * 2.0f;
    return (1.0f - p) * 2.0f;
}

bool BeatTimeline::onBeat(int div) const {
    double b = time * (bpm / 60.0);
    return fmod(b, 1.0 / div) < 0.05;
}

float BeatTimeline::saw(float period) const {
    return fmodf((float)time, period) / period;
}

float BeatTimeline::sine(float period) const {
    return (sinf((float)time * 2.0f * (float)M_PI / period) + 1.0f) * 0.5f;
}

float BeatTimeline::lerp(float a, float b, float t) const {
    return a + (b - a) * t;
}

float BeatTimeline::easeInOut(float t) const {
    return t < 0.5f ? 2.0f * t * t : 1.0f - powf(-2.0f * t + 2.0f, 2.0f) / 2.0f;
}

void BeatTimeline::advance(double rawDt) {
    dt = std::min(rawDt, 0.1); // cap to avoid spiral of death
    time += dt;
}