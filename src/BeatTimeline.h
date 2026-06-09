#pragma once
#include <cstdint>
#include <cmath>

// [LAYER: PLUMBING] — BeatTimeline: fixed-timestep animation clock, 60bpm beats
struct BeatTimeline {
    double time = 0.0;          // total elapsed
    double dt = 0.0;            // delta this frame
    float bpm = 120.0f;         // beats per minute
    double fixedStep = 1.0 / 60.0;
    double accumulator = 0.0;

    int beat()    const { return (int)(time * (bpm / 60.0)); }
    float phase() const { return fmodf((float)time * (bpm / 60.0f), 1.0f); }
    float pulse() const;        // 0..1..0 on each beat
    bool  onBeat(int div = 1) const;
    float saw(float period) const;
    float sine(float period) const;
    float lerp(float a, float b, float t) const;
    float easeInOut(float t) const;
    void  advance(double rawDt);
};