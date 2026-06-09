#include "AudioEngine.h"
#include "SceneDirector.h"
#include "BeatTimeline.h"
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <algorithm>

// [LAYER: INFRASTRUCTURE] AudioEngine — procedural GBC-style sound system
// Every sound is synthesized from scratch using pulse, triangle, sine,
// sawtooth, noise, and FM waveforms — no external audio files needed.

// ════════════════════════════════════════════════════════════════════
// WAVEFORM SYNTHESIS
// ════════════════════════════════════════════════════════════════════

float AudioEngine::synthPulse(double phase, double duty) {
    return (fmod(phase, 1.0) < duty) ? 1.0f : -1.0f;
}

float AudioEngine::synthTriangle(double phase) {
    double p = fmod(phase, 1.0);
    if (p < 0.0) p += 1.0;
    return (float)(p < 0.5 ? (4.0 * p - 1.0) : (3.0 - 4.0 * p));
}

float AudioEngine::synthSawtooth(double phase) {
    double p = fmod(phase, 1.0);
    if (p < 0.0) p += 1.0;
    return (float)(2.0 * p - 1.0);
}

float AudioEngine::synthSine(double phase) {
    return (float)sin(2.0 * M_PI * phase);
}

float AudioEngine::synthNoise() {
    return (float)rand() / (float)(RAND_MAX / 2) - 1.0f;
}

float AudioEngine::synthFM(double carrier, double modulator, double index) {
    double mod = index * sin(2.0 * M_PI * modulator);
    return (float)sin(2.0 * M_PI * (carrier + mod));
}

float AudioEngine::applyEnvelope(float sample, float envTime, const Envelope& env, float dur) {
    float amp = 0.0f;
    float totalAttack = env.attack;
    float totalDecay  = env.attack + env.decay;
    float sustainEnd  = dur - env.release;
    if (sustainEnd < totalDecay) sustainEnd = totalDecay;

    if (envTime < totalAttack) {
        // Attack
        amp = (totalAttack > 0.001f) ? (envTime / totalAttack) : 1.0f;
    } else if (envTime < totalDecay) {
        // Decay
        float t = (envTime - totalAttack) / (env.decay > 0.001f ? env.decay : 0.001f);
        amp = 1.0f - t * (1.0f - env.sustain);
    } else if (envTime < sustainEnd) {
        // Sustain
        amp = env.sustain;
    } else {
        // Release
        float t = (envTime - sustainEnd) / (env.release > 0.001f ? env.release : 0.001f);
        amp = env.sustain * (1.0f - std::min(t, 1.0f));
    }
    return sample * amp;
}

// ════════════════════════════════════════════════════════════════════
// SOUND GENERATION
// ════════════════════════════════════════════════════════════════════

Sound AudioEngine::generateSound(const std::vector<float>& samples) {
    int count = (int)samples.size();
    // Convert float samples to 16-bit signed PCM
    short* pcm = (short*)malloc(count * sizeof(short));
    for (int i = 0; i < count; i++) {
        float s = samples[i];
        if (s > 1.0f) s = 1.0f;
        if (s < -1.0f) s = -1.0f;
        pcm[i] = (short)(s * 32767.0f);
    }
    Wave wave = {};
    wave.frameCount = (unsigned int)count;
    wave.sampleRate = SAMPLE_RATE;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = pcm;
    Sound snd = LoadSoundFromWave(wave);
    free(pcm);
    return snd;
}

void AudioEngine::generateAllSFX() {
    // Helper lambdas — all synthesis is procedural
    auto makeWave = [this](float duration, auto synthFn) -> std::vector<float> {
        int n = (int)(SAMPLE_RATE * duration);
        std::vector<float> buf(n);
        double phase = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            buf[i] = synthFn(phase, t);
            phase += 1.0 / SAMPLE_RATE; // phase increment handled inside synthFn
        }
        return buf;
    };

    // ─── UI_TICK: 8ms crisp pulse click ───
    {
        float dur = 0.008f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 1200.0, 1.0);
            float s = synthPulse(ph, 0.5);
            // Sharp attack, instant decay
            float env = expf(-t * 400.0f);
            buf[i] = s * env * 0.6f;
        }
        sfxBank[(int)SFX::UI_TICK] = generateSound(buf);
    }

    // ─── UI_SNAP: 25ms triangle pitch sweep down ───
    {
        float dur = 0.025f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 800.0f - 400.0f * (t / dur); // 800→400 sweep
            phase += freq / SAMPLE_RATE;
            float s = synthTriangle(phase);
            float env = expf(-t * 80.0f);
            buf[i] = s * env * 0.5f;
        }
        sfxBank[(int)SFX::UI_SNAP] = generateSound(buf);
    }

    // ─── UI_ALERT: 80ms double ping ───
    {
        float dur = 0.08f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            // First ping: 0-30ms
            if (t < 0.03f) {
                double ph = fmod(t * 1000.0, 1.0);
                s = synthPulse(ph, 0.5) * expf(-t * 60.0f);
            }
            // Second ping: 40-70ms
            if (t > 0.04f && t < 0.07f) {
                float lt = t - 0.04f;
                double ph = fmod(lt * 1500.0, 1.0);
                s = synthPulse(ph, 0.5) * expf(-lt * 80.0f);
            }
            buf[i] = s * 0.5f;
        }
        sfxBank[(int)SFX::UI_ALERT] = generateSound(buf);
    }

    // ─── UI_BLOP: 60ms FM bell activation ───
    {
        float dur = 0.12f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double carrier = 0.0, modulator = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            carrier  += 440.0 / SAMPLE_RATE;
            modulator += 880.0 / SAMPLE_RATE;
            float index = 3.0f * expf(-t * 15.0f); // FM index decays
            float s = synthFM(carrier, modulator, index);
            float env = expf(-t * 12.0f);
            buf[i] = s * env * 0.45f;
        }
        sfxBank[(int)SFX::UI_BLOP] = generateSound(buf);
    }

    // ─── UI_BLIP: 15ms packet blip ───
    {
        float dur = 0.015f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 600.0, 1.0);
            float s = synthPulse(ph, 0.25);
            float env = expf(-t * 200.0f);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::UI_BLIP] = generateSound(buf);
    }

    // ─── EVENT_BLOOM: 300ms rich FM harmonic burst ───
    {
        float dur = 0.5f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double c1 = 0, c2 = 0, c3 = 0, mod = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            c1 += 440.0 / SAMPLE_RATE;
            c2 += 660.0 / SAMPLE_RATE; // perfect 5th
            c3 += 880.0 / SAMPLE_RATE; // octave
            mod += 1320.0 / SAMPLE_RATE; // 3rd harmonic modulator
            float index = 4.0f * expf(-t * 6.0f);
            float s1 = synthFM(c1, mod, index * 0.5f);
            float s2 = synthSine(c2) * expf(-t * 4.0f);
            float s3 = synthSine(c3) * expf(-t * 5.0f);
            // Slow attack, long decay
            float env = (1.0f - expf(-t * 10.0f)) * expf(-t * 3.0f);
            buf[i] = (s1 + s2 + s3) * env * 0.35f;
        }
        sfxBank[(int)SFX::EVENT_BLOOM] = generateSound(buf);
    }

    // ─── EVENT_SHOCKWAVE: 600ms sub-bass hit + expanding bell ───
    {
        float dur = 0.8f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double subPhase = 0, bellPhase = 0, bellMod = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            // Sub bass: 40Hz triangle, fast attack, long decay
            subPhase += 40.0 / SAMPLE_RATE;
            float sub = synthTriangle(subPhase) * expf(-t * 3.0f);
            // Expanding FM bell
            bellPhase += 880.0 / SAMPLE_RATE;
            bellMod += 1760.0 / SAMPLE_RATE;
            float bellIdx = 2.0f * expf(-t * 8.0f);
            float bell = synthFM(bellPhase, bellMod, bellIdx) * expf(-t * 5.0f);
            float env = (1.0f - expf(-t * 30.0f)); // very fast attack
            buf[i] = (sub * 0.6f + bell * 0.4f) * env * 0.5f;
        }
        sfxBank[(int)SFX::EVENT_SHOCKWAVE] = generateSound(buf);
    }

    // ─── EVENT_PIPELINE: 500ms low sweep + sustain ───
    {
        float dur = 0.7f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 60.0f + 140.0f * std::min(t / 0.4f, 1.0f); // 60→200Hz sweep
            phase += freq / SAMPLE_RATE;
            float s = synthSawtooth(phase) * 0.3f + synthSine(phase) * 0.5f;
            float env = (1.0f - expf(-t * 8.0f)) * expf(-t * 1.5f);
            buf[i] = s * env * 0.5f;
        }
        sfxBank[(int)SFX::EVENT_PIPELINE] = generateSound(buf);
    }

    // ─── EVENT_LOCK: 200ms 4 descending mechanical clicks ───
    {
        float dur = 0.2f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        float clickTimes[] = {0.0f, 0.05f, 0.1f, 0.15f};
        float clickFreqs[] = {1200.0f, 1000.0f, 800.0f, 600.0f};
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            for (int c = 0; c < 4; c++) {
                float ct = t - clickTimes[c];
                if (ct >= 0.0f && ct < 0.02f) {
                    double ph = fmod(ct * clickFreqs[c], 1.0);
                    s += synthPulse(ph, 0.5) * expf(-ct * 150.0f) * 0.4f;
                }
            }
            buf[i] = s;
        }
        sfxBank[(int)SFX::EVENT_LOCK] = generateSound(buf);
    }

    // ─── EVENT_SPARKLE: 200ms cascade of high sines ───
    {
        float dur = 0.25f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phases[8] = {};
        float freqs[] = {2000, 2500, 3000, 3500, 4000, 4200, 4800, 5000};
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            for (int k = 0; k < 8; k++) {
                float onset = k * 0.015f;
                if (t >= onset) {
                    float lt = t - onset;
                    phases[k] += freqs[k] / SAMPLE_RATE;
                    s += synthSine(phases[k]) * expf(-lt * 20.0f) * 0.15f;
                }
            }
            buf[i] = s;
        }
        sfxBank[(int)SFX::EVENT_SPARKLE] = generateSound(buf);
    }

    // ─── TRANSITION_SWEEP: 200ms reverse + forward sweep ───
    {
        float dur = 0.35f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float mid = dur * 0.5f;
            float freq;
            if (t < mid) {
                // Reverse sweep: 2000→200Hz
                float rt = t / mid;
                freq = 2000.0f - 1800.0f * rt;
            } else {
                // Forward confirm: 400→800Hz
                float ft = (t - mid) / mid;
                freq = 400.0f + 400.0f * ft;
            }
            phase += freq / SAMPLE_RATE;
            float s = synthTriangle(phase);
            float env = (t < mid)
                ? (0.3f + 0.7f * (t / mid))
                : expf(-(t - mid) * 15.0f);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::TRANSITION_SWEEP] = generateSound(buf);
    }

    // ─── TRANSITION_CONFIRM: 120ms rising two-tone ───
    {
        float dur = 0.15f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 600.0f + 600.0f * (t / dur); // 600→1200Hz
            phase += freq / SAMPLE_RATE;
            float s = synthSine(phase);
            float env = expf(-t * 12.0f);
            buf[i] = s * env * 0.45f;
        }
        sfxBank[(int)SFX::TRANSITION_CONFIRM] = generateSound(buf);
    }

    // ─── COUNTER_TICK: 10ms stepped pulse ───
    {
        float dur = 0.01f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 900.0, 1.0);
            float s = synthPulse(ph, 0.5);
            float env = 1.0f - (t / dur);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::COUNTER_TICK] = generateSound(buf);
    }

    // ─── HEARTBEAT: 300ms sub-bass double pulse ───
    {
        float dur = 0.4f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            // First pulse: 0-80ms
            if (t < 0.08f) {
                phase += 50.0 / SAMPLE_RATE;
                s = synthTriangle(phase) * expf(-t * 25.0f);
            }
            // Second pulse: 120-200ms (softer)
            if (t > 0.12f && t < 0.2f) {
                float lt = t - 0.12f;
                phase += 45.0 / SAMPLE_RATE;
                s = synthTriangle(phase) * expf(-lt * 30.0f) * 0.7f;
            }
            buf[i] = s * 0.5f;
        }
        sfxBank[(int)SFX::HEARTBEAT] = generateSound(buf);
    }

    // ─── SCENE-SPECIFIC SFX ───

    // SCENE1_PULSE: alert acceleration
    {
        float dur = 0.4f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float rate = 4.0f + 12.0f * (t / dur); // accelerating pulses
            float pulseEnv = (fmodf(t * rate, 1.0f) < 0.3f) ? 1.0f : 0.0f;
            phase += 800.0 / SAMPLE_RATE;
            float s = synthPulse(phase, 0.5) * pulseEnv;
            float env = (1.0f - expf(-t * 20.0f)) * expf(-t * 2.0f);
            buf[i] = s * env * 0.35f;
        }
        sfxBank[(int)SFX::SCENE1_PULSE] = generateSound(buf);
    }

    // SCENE2_REWIND: tape rewind texture
    {
        float dur = 0.6f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 2000.0f - 1800.0f * (t / dur); // descending pitch
            phase += freq / SAMPLE_RATE;
            float s = synthNoise() * 0.3f + synthTriangle(phase) * 0.5f;
            // Speeding amplitude modulation (like tape speeding up)
            float modRate = 5.0f + 30.0f * (t / dur);
            float mod = (sinf(2.0f * (float)M_PI * modRate * t) + 1.0f) * 0.5f;
            float env = expf(-t * 2.0f);
            buf[i] = s * mod * env * 0.35f;
        }
        sfxBank[(int)SFX::SCENE2_REWIND] = generateSound(buf);
    }

    // SCENE3_HUM: institutional low hum
    {
        float dur = 1.0f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p60 = 0, p120 = 0, p180 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p60  += 60.0 / SAMPLE_RATE;
            p120 += 120.0 / SAMPLE_RATE;
            p180 += 180.0 / SAMPLE_RATE;
            float s = synthSine(p60) * 0.5f
                    + synthSine(p120) * 0.3f
                    + synthSine(p180) * 0.2f;
            // Slow breathing modulation
            float mod = 0.7f + 0.3f * sinf(2.0f * (float)M_PI * 0.2f * t);
            float env = (1.0f - expf(-t * 3.0f)) * (t < 0.8f ? 1.0f : expf(-(t-0.8f)*10.0f));
            buf[i] = s * mod * env * 0.3f;
        }
        sfxBank[(int)SFX::SCENE3_HUM] = generateSound(buf);
    }

    // SCENE4_BLOOM: hopeful node emergence
    {
        float dur = 0.8f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0, p3 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            // F-A-C major triad (F=349Hz, A=440Hz, C=523Hz)
            p1 += 349.0 / SAMPLE_RATE;
            p2 += 440.0 / SAMPLE_RATE;
            p3 += 523.0 / SAMPLE_RATE;
            // Staggered entry
            float s1 = synthSine(p1) * (1.0f - expf(-t * 8.0f));
            float s2 = synthSine(p2) * (t > 0.1f ? (1.0f - expf(-(t-0.1f)*8.0f)) : 0.0f);
            float s3 = synthSine(p3) * (t > 0.2f ? (1.0f - expf(-(t-0.2f)*8.0f)) : 0.0f);
            float env = expf(-t * 1.5f);
            buf[i] = (s1 + s2 * 0.8f + s3 * 0.6f) * env * 0.3f;
        }
        sfxBank[(int)SFX::SCENE4_BLOOM] = generateSound(buf);
    }

    // SCENE5_MELODY: calm idealistic motif
    {
        float dur = 1.2f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        // 4 notes: C-E-G-C (simple ascending)
        float noteFreqs[] = {261.6f, 329.6f, 392.0f, 523.2f};
        float noteTime = 0.28f;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            int noteIdx = std::min((int)(t / noteTime), 3);
            phase += noteFreqs[noteIdx] / SAMPLE_RATE;
            float noteT = fmodf(t, noteTime);
            float s = synthTriangle(phase);
            float env = expf(-noteT * 5.0f) * (1.0f - expf(-noteT * 50.0f));
            buf[i] = s * env * 0.35f;
        }
        sfxBank[(int)SFX::SCENE5_MELODY] = generateSound(buf);
    }

    // SCENE6_INDUSTRIAL: rhythmic bass + server texture
    {
        float dur = 0.8f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double bassPhase = 0, noisePhase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            // Rhythmic bass: 110 BPM thuds
            float beatT = fmodf(t, 60.0f / 110.0f);
            bassPhase += 55.0 / SAMPLE_RATE;
            float bass = synthTriangle(bassPhase) * expf(-beatT * 15.0f);
            // Server rack noise
            float noise = synthNoise() * 0.15f;
            // Band-pass-ish: reduce highs
            float lpFactor = 0.3f + 0.7f * (1.0f - t / dur);
            buf[i] = (bass * 0.5f + noise * lpFactor) * 0.4f;
        }
        sfxBank[(int)SFX::SCENE6_INDUSTRIAL] = generateSound(buf);
    }

    // SCENE7_SWELL: massive cloud-tone chord swell
    {
        float dur = 1.0f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0, p3 = 0;
        // Bb major: Bb=233Hz, F=349Hz, Bb=466Hz
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 233.0 / SAMPLE_RATE;
            p2 += 349.0 / SAMPLE_RATE;
            p3 += 466.0 / SAMPLE_RATE;
            float s = synthSine(p1) * 0.4f + synthTriangle(p2) * 0.35f + synthSine(p3) * 0.3f;
            // Slow attack, sustained
            float env = (1.0f - expf(-t * 2.0f)) * expf(-std::max(0.0f, t - 0.6f) * 4.0f);
            buf[i] = s * env * 0.35f;
        }
        sfxBank[(int)SFX::SCENE7_SWELL] = generateSound(buf);
    }

    // SCENE8_WAKEUP: CRT power-on simulation
    {
        float dur = 0.5f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0, flyback = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            // Degauss thump: low triangle, fast attack
            phase += 30.0 / SAMPLE_RATE;
            float thump = synthTriangle(phase) * expf(-t * 20.0f) * (t < 0.1f ? 1.0f : 0.0f);
            // Flyback whine: 15.7kHz sine, fading in
            flyback += 15700.0 / SAMPLE_RATE;
            float whine = synthSine(flyback) * (1.0f - expf(-t * 10.0f)) * expf(-t * 3.0f) * 0.15f;
            // Static burst at onset
            float staticBurst = synthNoise() * expf(-t * 40.0f) * 0.3f;
            buf[i] = (thump * 0.5f + whine + staticBurst) * 0.45f;
        }
        sfxBank[(int)SFX::SCENE8_WAKEUP] = generateSound(buf);
    }

    // SCENE9_ALERT_STORM: dense overlapping alerts
    {
        float dur = 0.8f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            // Multiple alert voices at different pitches and timings
            float alertFreqs[] = {800, 1000, 1200, 1500, 600, 900};
            for (int a = 0; a < 6; a++) {
                float onset = a * 0.08f;
                if (t >= onset) {
                    float lt = t - onset;
                    float repRate = 6.0f + a * 2.0f; // different repetition rates
                    float pulseEnv = (fmodf(lt * repRate, 1.0f) < 0.3f) ? 1.0f : 0.0f;
                    double ph = fmod(lt * alertFreqs[a], 1.0);
                    s += synthPulse(ph, 0.5) * pulseEnv * 0.12f;
                }
            }
            float env = (1.0f - expf(-t * 10.0f)) * expf(-t * 1.0f);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::SCENE9_ALERT_STORM] = generateSound(buf);
    }

    // SCENE10_DRONE: strategic sustained fifth
    {
        float dur = 2.0f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 55.0 / SAMPLE_RATE;     // A1
            p2 += 82.5 / SAMPLE_RATE;    // perfect 5th above
            float s = synthSine(p1) * 0.5f + synthSine(p2) * 0.4f;
            // Slow breathing
            float breath = 0.7f + 0.3f * sinf(2.0f * (float)M_PI * 0.15f * t);
            float env = (1.0f - expf(-t * 1.0f)) * (t < 1.5f ? 1.0f : expf(-(t-1.5f)*3.0f));
            buf[i] = s * breath * env * 0.3f;
        }
        sfxBank[(int)SFX::SCENE10_DRONE] = generateSound(buf);
    }
}

// ════════════════════════════════════════════════════════════════════
// SCENE AUDIO PROFILES
// ════════════════════════════════════════════════════════════════════

AmbientProfile AudioEngine::ambientForScene(int scene) {
    AmbientProfile p;
    switch (scene) {
        case 0: // Panic
            p = {0.15f, 0.25f, 8.0f, 0.12f, 60.0f, 1200.0f, 900.0f};
            break;
        case 1: // Rewind
            p = {0.08f, 0.18f, 3.0f, 0.05f, 60.0f, 600.0f, 500.0f};
            break;
        case 2: // Giants
            p = {0.05f, 0.08f, 1.5f, 0.15f, 60.0f, 400.0f, 1200.0f};
            break;
        case 3: // OpenAI
            p = {0.03f, 0.05f, 2.0f, 0.02f, 50.0f, 800.0f, 700.0f};
            break;
        case 4: // Mission
            p = {0.02f, 0.04f, 1.0f, 0.03f, 50.0f, 600.0f, 500.0f};
            break;
        case 5: // Compute
            p = {0.12f, 0.15f, 4.0f, 0.10f, 60.0f, 500.0f, 800.0f};
            break;
        case 6: // Microsoft
            p = {0.10f, 0.10f, 3.0f, 0.08f, 55.0f, 600.0f, 600.0f};
            break;
        case 7: // ChatGPT
            p = {0.06f, 0.12f, 5.0f, 0.04f, 50.0f, 1000.0f, 800.0f};
            break;
        case 8: // Pivot
            p = {0.18f, 0.20f, 10.0f, 0.15f, 60.0f, 1500.0f, 1000.0f};
            break;
        case 9: // Race Map
            p = {0.08f, 0.06f, 2.5f, 0.08f, 55.0f, 700.0f, 500.0f};
            break;
        default:
            p = {0.03f, 0.05f, 1.0f, 0.02f, 60.0f, 600.0f, 500.0f};
            break;
    }
    return p;
}

MusicProfile AudioEngine::musicForScene(int scene) {
    MusicProfile m;
    // D minor base: D=146.83, A=220.0
    switch (scene) {
        case 0: // Panic — Dm, fast
            m = {140.0f, 146.83f, 220.0f, 1.0f, 0.0f, 0.2f, 0.3f,
                 {1.0f, 0.944f, 1.0f, 0.89f, 1.0f, 0.944f, 1.06f, 1.0f}, 8};
            break;
        case 1: // Rewind — Am, slowing
            m = {80.0f, 110.0f, 165.0f, 0.0f, 0.0f, 0.25f, 0.15f,
                 {1.0f, 1.5f, 1.33f, 1.0f, 1.5f, 1.33f, 1.0f, 1.0f}, 4};
            break;
        case 2: // Giants — Dm, sparse
            m = {70.0f, 146.83f, 220.0f, 0.0f, 0.0f, 0.3f, 0.1f,
                 {1.0f, 1.0f, 1.0f, 1.0f}, 4};
            break;
        case 3: // OpenAI — F major, hopeful
            m = {90.0f, 174.6f, 261.6f, 0.5f, 1.0f, 0.3f, 0.3f,
                 {1.0f, 1.26f, 1.5f, 1.0f, 1.26f, 1.5f, 1.19f, 1.0f}, 8};
            break;
        case 4: // Mission — C major, calm
            m = {80.0f, 130.8f, 196.0f, 0.0f, 1.0f, 0.35f, 0.2f,
                 {1.0f, 1.25f, 1.5f, 2.0f, 1.5f, 1.25f, 1.0f, 1.0f}, 8};
            break;
        case 5: // Compute — Dm, heavy
            m = {110.0f, 73.4f, 110.0f, 1.0f, 0.0f, 0.2f, 0.5f,
                 {1.0f, 1.0f, 1.19f, 1.0f, 1.0f, 1.0f, 1.19f, 1.0f}, 8};
            break;
        case 6: // Microsoft — Bb major, broad
            m = {95.0f, 116.5f, 174.6f, 0.5f, 0.0f, 0.35f, 0.35f,
                 {1.0f, 1.5f, 1.0f, 1.5f, 1.33f, 1.5f, 1.0f, 1.33f}, 8};
            break;
        case 7: // ChatGPT — Dm→F, rising energy
            m = {120.0f, 146.83f, 220.0f, 1.0f, 1.0f, 0.3f, 0.4f,
                 {1.0f, 1.26f, 1.5f, 2.0f, 1.5f, 1.26f, 1.5f, 2.0f}, 8};
            break;
        case 8: // Pivot — Dm, chaotic
            m = {150.0f, 146.83f, 220.0f, 1.0f, 1.0f, 0.15f, 0.2f,
                 {1.0f, 1.06f, 1.19f, 1.0f, 1.33f, 1.06f, 1.19f, 1.41f}, 8};
            break;
        case 9: // Race Map — Dm, resolved
            m = {85.0f, 146.83f, 220.0f, 0.5f, 0.0f, 0.3f, 0.25f,
                 {1.0f, 1.5f, 1.0f, 1.33f, 1.0f, 1.5f, 1.33f, 1.0f}, 8};
            break;
        default:
            m = {90.0f, 146.83f, 220.0f, 0.0f, 0.0f, 0.2f, 0.2f,
                 {1.0f, 1.0f, 1.5f, 1.0f}, 4};
            break;
    }
    return m;
}

float AudioEngine::intensityForScene(int scene, float progress) {
    // Base intensity per scene + progress modifier
    float base[] = {0.7f, 0.3f, 0.2f, 0.4f, 0.3f, 0.6f, 0.65f, 0.8f, 0.9f, 0.5f};
    float b = (scene >= 0 && scene < 10) ? base[scene] : 0.3f;
    // Scenes build toward their climax
    float pMod = 0.0f;
    if (scene == 0) pMod = progress * 0.2f;        // builds during panic
    else if (scene == 7) pMod = progress * 0.2f;    // builds during ChatGPT
    else if (scene == 8) pMod = progress * 0.1f;    // peak at pivot
    else if (scene == 9) pMod = -progress * 0.3f;   // decays during race map
    return std::max(0.0f, std::min(1.0f, b + pMod));
}

// ════════════════════════════════════════════════════════════════════
// VOICE ALLOCATION
// ════════════════════════════════════════════════════════════════════

int AudioEngine::allocateVoice() {
    // Find a free voice, or steal the oldest
    int oldest = 0;
    float oldestTime = 0.0f;
    for (int i = 0; i < VOICE_COUNT; i++) {
        if (!voices[i].active) return i;
        if (voices[i].elapsed > oldestTime) {
            oldestTime = voices[i].elapsed;
            oldest = i;
        }
    }
    voices[oldest].active = false;
    return oldest;
}

void AudioEngine::playVoice(int idx, float freq, float dur, int waveType,
                             const Envelope& env, float volume, float pan) {
    auto& v = voices[idx];
    v.active = true;
    v.phase = 0.0;
    v.freq = freq;
    v.duration = dur;
    v.elapsed = 0.0f;
    v.envTime = 0.0f;
    v.envelope = env;
    v.waveType = waveType;
    v.volume = volume;
    v.pan = pan;
    v.fmModPhase = 0.0;
    v.pitchSweepRate = 0.0f;
}

// ════════════════════════════════════════════════════════════════════
// SFX PLAYBACK
// ════════════════════════════════════════════════════════════════════

void AudioEngine::playSFX(SFX id, float volume, float pitch, float pan) {
    if (!initialized || muted) return;
    int idx = (int)id;
    if (idx < 0 || idx >= SFX_COUNT) return;
    SetSoundVolume(sfxBank[idx], volume * sfxVolume * masterVolume);
    SetSoundPitch(sfxBank[idx], pitch);
    SetSoundPan(sfxBank[idx], pan);
    PlaySound(sfxBank[idx]);
}

void AudioEngine::triggerSceneEvent(int sceneIndex, float progress) {
    // Trigger scene-specific event sounds at key moments
    switch (sceneIndex) {
        case 0: // Panic — accelerating alerts
            if (progress > 0.2f && progress < 0.22f)
                playSFX(SFX::SCENE1_PULSE, 0.6f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::SCENE1_PULSE, 0.8f, 1.1f);
            if (progress > 0.8f && progress < 0.82f)
                playSFX(SFX::SCENE1_PULSE, 1.0f, 1.2f);
            break;
        case 1: // Rewind — tape texture
            if (progress > 0.1f && progress < 0.12f)
                playSFX(SFX::SCENE2_REWIND, 0.6f);
            break;
        case 2: // Giants — institutional hum
            if (progress > 0.15f && progress < 0.17f)
                playSFX(SFX::SCENE3_HUM, 0.4f);
            break;
        case 3: // OpenAI — node bloom
            if (progress > 0.2f && progress < 0.22f)
                playSFX(SFX::SCENE4_BLOOM, 0.7f);
            if (progress > 0.6f && progress < 0.62f)
                playSFX(SFX::EVENT_BLOOM, 0.5f, 1.2f);
            break;
        case 4: // Mission — hopeful melody
            if (progress > 0.1f && progress < 0.12f)
                playSFX(SFX::SCENE5_MELODY, 0.5f);
            break;
        case 5: // Compute — industrial pulse
            if (progress > 0.15f && progress < 0.17f)
                playSFX(SFX::SCENE6_INDUSTRIAL, 0.6f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::SCENE6_INDUSTRIAL, 0.7f, 1.1f);
            break;
        case 6: // Microsoft — pipeline + swell + lock
            if (progress > 0.3f && progress < 0.32f)
                playSFX(SFX::EVENT_PIPELINE, 0.6f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::SCENE7_SWELL, 0.7f);
            if (progress > 0.6f && progress < 0.62f)
                playSFX(SFX::EVENT_LOCK, 0.5f);
            break;
        case 7: // ChatGPT — wake up, sparkle, shockwave
            if (progress > 0.05f && progress < 0.07f)
                playSFX(SFX::SCENE8_WAKEUP, 0.6f);
            if (progress > 0.4f && progress < 0.42f)
                playSFX(SFX::EVENT_SPARKLE, 0.6f);
            if (progress > 0.65f && progress < 0.67f)
                playSFX(SFX::EVENT_SHOCKWAVE, 0.8f);
            break;
        case 8: // Pivot — alert storm
            if (progress > 0.2f && progress < 0.22f)
                playSFX(SFX::SCENE9_ALERT_STORM, 0.6f);
            if (progress > 0.6f && progress < 0.62f)
                playSFX(SFX::SCENE9_ALERT_STORM, 0.8f, 1.15f);
            break;
        case 9: // Race Map — strategic drone
            if (progress > 0.1f && progress < 0.12f)
                playSFX(SFX::SCENE10_DRONE, 0.5f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::HEARTBEAT, 0.4f);
            break;
    }
}

// ════════════════════════════════════════════════════════════════════
// REAL-TIME AUDIO RENDERING
// ════════════════════════════════════════════════════════════════════

void AudioEngine::render(float* samples, int frameCount) {
    for (int i = 0; i < frameCount; i++) {
        float sample = 0.0f;

        // ─── Ambient Layer ───
        {
            float amb = 0.0f;
            double dt = 1.0 / SAMPLE_RATE;

            // CRT / Electrical hum
            ambientPhase += currentAmbient.humFreq * dt;
            if (ambientPhase > 1000.0) ambientPhase -= 1000.0;
            float hum = synthSine(ambientPhase) * 0.4f
                       + synthSine(ambientPhase * 2.0) * 0.3f
                       + synthSine(ambientPhase * 3.0) * 0.2f;
            amb += hum * currentAmbient.humLevel;

            // 60Hz buzz
            ambientBuzzPhase += 60.0 * dt;
            if (ambientBuzzPhase > 1000.0) ambientBuzzPhase -= 1000.0;
            float buzz = synthTriangle(ambientBuzzPhase) * currentAmbient.buzzLevel * 0.3f;
            amb += buzz;

            // Filtered noise layer
            noiseSample = noiseSample * 0.95f + synthNoise() * 0.05f; // simple LP
            amb += noiseSample * currentAmbient.noiseLevel;

            // Faint data pulses
            ambientPulseTimer += dt;
            if (currentAmbient.pulseRate > 0.0f) {
                float interval = 1.0f / currentAmbient.pulseRate;
                if (ambientPulseTimer >= interval) {
                    ambientPulseTimer -= interval;
                    // Trigger a tiny pulse voice
                    int v = allocateVoice();
                    Envelope e = {0.001f, 0.005f, 0.0f, 0.01f};
                    float freq = currentAmbient.pulseFreq
                               + (float)(rand() % 200 - 100); // ±100Hz random
                    playVoice(v, freq, 0.015f, 0, e, currentAmbient.pulseRate * 0.02f);
                }
            }

            sample += amb * ambientVolume * duckLevel;
        }

        // ─── Music Layer (procedural bass + pad) ───
        {
            float mus = 0.0f;
            double dt = 1.0 / SAMPLE_RATE;
            double beatLen = 60.0 / musicBPM;

            musicBeatPhase += dt;
            if (musicBeatPhase >= beatLen) {
                musicBeatPhase -= beatLen;
                // Advance arpeggiator
                if (currentMusic.arpEnabled > 0.5f && currentMusic.arpLength > 0) {
                    currentArpNote = (currentArpNote + 1) % currentMusic.arpLength;
                    // Trigger arp note
                    int v = allocateVoice();
                    float freq = currentMusic.rootFreq * currentMusic.arpNotes[currentArpNote];
                    Envelope e = {0.005f, 0.02f, 0.3f, 0.05f};
                    float vol = currentMusic.padLevel * 0.3f * musicIntensity;
                    playVoice(v, freq, (float)(beatLen * 0.8f), 3, e, vol);
                }
            }

            // Continuous bass drone
            if (currentMusic.bassLevel > 0.01f) {
                musicArpPhase += currentMusic.rootFreq * dt;
                if (musicArpPhase > 1000.0) musicArpPhase -= 1000.0;
                float bass = synthTriangle(musicArpPhase);
                // Rhythmic gating based on bass pattern
                float gate = 1.0f;
                if (currentMusic.bassPattern > 0.5f) {
                    // Rhythmic: open on beats
                    float beatPos = (float)(musicBeatPhase / beatLen);
                    gate = (beatPos < 0.3f) ? 1.0f : 0.2f;
                }
                mus += bass * currentMusic.bassLevel * gate * musicIntensity;
            }

            // Pad layer (slow-evolving sine cluster)
            if (currentMusic.padLevel > 0.01f && currentMusic.arpEnabled < 0.5f) {
                // Simple drone pad: root + fifth
                static double padPhase1 = 0, padPhase2 = 0;
                padPhase1 += currentMusic.rootFreq * dt;
                padPhase2 += currentMusic.fifthFreq * dt;
                if (padPhase1 > 1000.0) { padPhase1 -= 1000.0; }
                if (padPhase2 > 1000.0) { padPhase2 -= 1000.0; }
                float pad = (synthSine(padPhase1) * 0.5f + synthSine(padPhase2) * 0.4f);
                mus += pad * currentMusic.padLevel * 0.15f * musicIntensity;
            }

            sample += mus * musicVolume * duckLevel;
        }

        // ─── Voice Layer (UI sounds + triggered events) ───
        {
            double dt = 1.0 / SAMPLE_RATE;
            float voiceSum = 0.0f;
            for (int v = 0; v < VOICE_COUNT; v++) {
                auto& vs = voices[v];
                if (!vs.active) continue;

                vs.elapsed += (float)dt;
                vs.envTime += (float)dt;

                if (vs.elapsed >= vs.duration) {
                    vs.active = false;
                    continue;
                }

                // Frequency with optional sweep
                float freq = (float)(vs.freq + vs.pitchSweepRate * vs.elapsed);
                if (freq < 20.0f) freq = 20.0f;

                vs.phase += freq * dt;
                if (vs.phase > 1000.0) vs.phase -= 1000.0;

                float s = 0.0f;
                switch (vs.waveType) {
                    case 0: s = synthPulse(vs.phase, vs.duty); break;
                    case 1: s = synthTriangle(vs.phase); break;
                    case 2: s = synthSawtooth(vs.phase); break;
                    case 3: s = synthSine(vs.phase); break;
                    case 4: s = synthNoise(); break;
                    case 5:
                        vs.fmModPhase += vs.fmModFreq * dt;
                        if (vs.fmModPhase > 1000.0) vs.fmModPhase -= 1000.0;
                        s = synthFM(vs.phase, vs.fmModPhase, vs.fmIndex);
                        break;
                }

                s = applyEnvelope(s, vs.envTime, vs.envelope, vs.duration);
                voiceSum += s * vs.volume;
            }
            sample += voiceSum * sfxVolume * duckLevel;
        }

        // ─── Master Limiter ───
        sample *= masterVolume;
        if (muted) sample = 0.0f;
        // Soft clip
        if (sample > 0.95f) sample = 0.95f;
        if (sample < -0.95f) sample = -0.95f;

        // Mono: write same sample to L and R
        samples[i * 2]     = sample;
        samples[i * 2 + 1] = sample;
    }
}

// ════════════════════════════════════════════════════════════════════
// LIFECYCLE
// ════════════════════════════════════════════════════════════════════

void AudioEngine::init() {
    if (initialized) return;

    InitAudioDevice();
    SetMasterVolume(1.0f);

    // Generate the stream for real-time synthesis
    SetAudioStreamBufferSizeDefault(BUFFER_SAMPLES);
    stream = LoadAudioStream(SAMPLE_RATE, 32, 2); // 32-bit float, stereo

    // Pre-generate all SFX
    generateAllSFX();

    // Initialize ambient to a quiet baseline
    currentAmbient = {0.03f, 0.04f, 1.0f, 0.02f, 60.0f, 600.0f, 500.0f};
    targetAmbient = currentAmbient;

    // Initialize buffer
    buffer.resize(BUFFER_SAMPLES * 2, 0.0f); // stereo

    // Start the stream
    PlayAudioStream(stream);

    initialized = true;
}

void AudioEngine::shutdown() {
    if (!initialized) return;
    StopAudioStream(stream);
    UnloadAudioStream(stream);
    for (int i = 0; i < SFX_COUNT; i++) {
        UnloadSound(sfxBank[i]);
    }
    CloseAudioDevice();
    initialized = false;
}

void AudioEngine::update(float dt, SceneDirector& director, BeatTimeline& beat) {
    if (!initialized) return;

    int scene = director.current;

    // ─── Scene change detection ───
    if (scene != currentScene) {
        onSceneEnter(scene);
    }

    // ─── Scene progress ───
    float progress = director.progress();

    // ─── Trigger scene events based on progress ───
    // Check multiple thresholds per frame
    static float lastProgress = -1.0f;
    static int lastScene = -1;
    if (scene != lastScene) {
        lastProgress = -1.0f;
        lastScene = scene;
    }
    if (lastProgress >= 0.0f) {
        // Check if we crossed any event thresholds
        float step = 0.02f; // Check granularity
        for (float p = lastProgress; p <= progress; p += step) {
            triggerSceneEvent(scene, p);
        }
    }
    lastProgress = progress;

    // ─── Intensity tracking ───
    targetIntensity = intensityForScene(scene, progress);
    globalIntensity += (targetIntensity - globalIntensity) * dt * 2.0f; // smooth

    // ─── Ambient interpolation ───
    float lerpRate = dt * 1.5f;
    currentAmbient.humLevel   += (targetAmbient.humLevel   - currentAmbient.humLevel)   * lerpRate;
    currentAmbient.noiseLevel += (targetAmbient.noiseLevel - currentAmbient.noiseLevel) * lerpRate;
    currentAmbient.pulseRate  += (targetAmbient.pulseRate  - currentAmbient.pulseRate)  * lerpRate;
    currentAmbient.buzzLevel  += (targetAmbient.buzzLevel  - currentAmbient.buzzLevel)  * lerpRate;
    currentAmbient.noiseCutoff += (targetAmbient.noiseCutoff - currentAmbient.noiseCutoff) * lerpRate;

    // ─── Music interpolation ───
    musicBPM += ((double)targetMusic.baseBPM - musicBPM) * dt * 2.0;
    currentMusic.padLevel  += (targetMusic.padLevel  - currentMusic.padLevel)  * lerpRate;
    currentMusic.bassLevel += (targetMusic.bassLevel - currentMusic.bassLevel) * lerpRate;
    currentMusic.arpEnabled += (targetMusic.arpEnabled - currentMusic.arpEnabled) * lerpRate;
    musicIntensity += (globalIntensity - musicIntensity) * dt * 3.0f;

    // ─── Ducking ───
    duckLevel += (duckTarget - duckLevel) * dt * 10.0f;
    duckTarget = 1.0f; // Reset each frame, events can set it lower

    // ─── UI sounds on beat ───
    // Subtle tick on each beat, volume proportional to intensity
    static int lastBeat = -1;
    int nowBeat = beat.beat();
    if (nowBeat != lastBeat) {
        lastBeat = nowBeat;
        if (globalIntensity > 0.2f) {
            playSFX(SFX::UI_TICK, 0.15f + globalIntensity * 0.1f, 1.0f, 0.0f);
        }
    }

    // ─── Scene-transition sound ───
    if (director.transitioning) {
        duckTarget = 0.4f;
        static bool playedTransSweep = false;
        if (!playedTransSweep) {
            playSFX(SFX::TRANSITION_SWEEP, 0.5f);
            playedTransSweep = true;
        }
        if (director.transTimer > director.transDuration * 0.7f) {
            playSFX(SFX::TRANSITION_CONFIRM, 0.4f);
            playedTransSweep = false;
        }
    }

    // ─── Render audio to stream ───
    if (IsAudioStreamProcessed(stream)) {
        render(buffer.data(), BUFFER_SAMPLES);
        UpdateAudioStream(stream, buffer.data(), BUFFER_SAMPLES);
    }
}

// ════════════════════════════════════════════════════════════════════
// SCENE ENTER / EXIT
// ════════════════════════════════════════════════════════════════════

void AudioEngine::onSceneEnter(int sceneIndex) {
    int prevScene = currentScene;
    currentScene = sceneIndex;

    // Update ambient profile
    targetAmbient = ambientForScene(sceneIndex);

    // Update music profile
    targetMusic = musicForScene(sceneIndex);

    // Reset arpeggiator
    currentArpNote = 0;
    musicBeatPhase = 0.0;

    // Scene entrance sound
    if (prevScene >= 0) { // first scene has no transition
        playSFX(SFX::TRANSITION_CONFIRM, 0.3f);
    }
}

void AudioEngine::onSceneExit(int sceneIndex) {
    // Duck everything briefly
    duckTarget = 0.3f;
}
