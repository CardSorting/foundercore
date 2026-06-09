#include "AudioEngine.h"
#include "SceneDirector.h"
#include "BeatTimeline.h"
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <algorithm>

// [LAYER: INFRASTRUCTURE] Civilizational signal architecture.
// A living relic reconstructing the AI era. Tiny speaker, planetary consequence.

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
        amp = (totalAttack > 0.001f) ? (envTime / totalAttack) : 1.0f;
    } else if (envTime < totalDecay) {
        float t = (envTime - totalAttack) / (env.decay > 0.001f ? env.decay : 0.001f);
        amp = 1.0f - t * (1.0f - env.sustain);
    } else if (envTime < sustainEnd) {
        amp = env.sustain;
    } else {
        float t = (envTime - sustainEnd) / (env.release > 0.001f ? env.release : 0.001f);
        amp = env.sustain * (1.0f - std::min(t, 1.0f));
    }
    return sample * amp;
}

float AudioEngine::nextPinkNoise() {
    float white = synthNoise();
    pinkNoiseState[0] = 0.99886f * pinkNoiseState[0] + white * 0.0555179f;
    pinkNoiseState[1] = 0.99332f * pinkNoiseState[1] + white * 0.0750759f;
    pinkNoiseState[2] = 0.96900f * pinkNoiseState[2] + white * 0.1538520f;
    return pinkNoiseState[0] + pinkNoiseState[1] + pinkNoiseState[2] + white * 0.3104856f;
}

float AudioEngine::memoryWobble() {
    memoryWobblePhase += 0.00012;
    if (memoryWobblePhase > 1.0) memoryWobblePhase -= 1.0;
    float slow = (float)sin(memoryWobblePhase * 2.0 * M_PI);
    float fast = (float)sin(memoryWobblePhase * 17.3 * M_PI) * 0.3f;
    return 1.0f + (slow * 0.012f + fast * 0.004f) * (1.0f + harmonicFatigue * 0.5f);
}

float AudioEngine::applyHandheldSpeaker(float sample) {
    // Battery-powered compression under load
    float absS = fabsf(sample);
    speakerStress = speakerStress * 0.94f + absS * 0.06f;
    float stressGain = 1.0f - speakerStress * 0.18f;
    sample *= stressGain;

    // Tiny DAC crunch — low-bitrate institutional memory
    float steps = 32.0f + (1.0f - speakerStress) * 16.0f;
    sample = floorf(sample * steps + 0.5f) / steps;

    // High-pass: constrained low-end (handheld speaker physics)
    static float hpState = 0.0f;
    float hp = sample - hpState;
    hpState = sample * 0.025f + hpState * 0.975f;
    sample = hp * 0.88f + sample * 0.12f;

    // Low-pass rolloff ~3.2kHz — frequency ceiling of tiny speaker
    speakerLpState = speakerLpState * 0.72f + sample * 0.28f;
    sample = sample * 0.35f + speakerLpState * 0.65f;

    // Resonance peak ~1.1kHz — the speaker's tiny body
    float resDelta = sample - speakerResonance;
    speakerResonance = speakerResonance * 0.91f + sample * 0.09f;
    sample += resDelta * 0.42f;

    // Midrange clarity for phone/TikTok/earbud translation
    float midDelta = sample - midEmphasisState;
    midEmphasisState = midEmphasisState * 0.9f + sample * 0.1f;
    sample += midDelta * 0.28f;

    // Compression — battery-bound, not studio-polished
    float target = absS > 0.22f ? 0.22f + (absS - 0.22f) * 0.35f : absS;
    compressorEnv = compressorEnv * 0.9f + target * 0.1f;
    float gain = (compressorEnv > 0.001f) ? (target / compressorEnv) : 1.0f;
    gain = std::min(gain, 2.2f);
    sample *= gain * 0.86f;

    // Speaker distortion under pressure — physically small, emotionally strained
    if (speakerStress > 0.35f) {
        float drive = 1.0f + (speakerStress - 0.35f) * 2.5f;
        sample = tanhf(sample * drive) / drive;
    }

    if (sample > 0.9f) sample = 0.9f + tanhf((sample - 0.9f) * 2.5f) * 0.025f;
    if (sample < -0.9f) sample = -0.9f + tanhf((sample + 0.9f) * 2.5f) * 0.025f;
    return sample;
}

// ════════════════════════════════════════════════════════════════════
// SOUND GENERATION
// ════════════════════════════════════════════════════════════════════

Sound AudioEngine::generateSound(const std::vector<float>& samples) {
    int count = (int)samples.size();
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
    // ─── UI_TICK: institutional cursor tick — surgical, midrange-forward ───
    {
        float dur = 0.008f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 1100.0, 1.0);
            float s = synthPulse(ph, 0.25) * 0.5f + synthTriangle(ph * 2.0) * 0.3f;
            float env = expf(-t * 500.0f);
            buf[i] = s * env * 0.55f;
        }
        sfxBank[(int)SFX::UI_TICK] = generateSound(buf);
    }

    // ─── UI_SNAP: timeline lock — mechanical descent ───
    {
        float dur = 0.028f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 900.0f - 500.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float s = synthTriangle(phase);
            float env = expf(-t * 90.0f);
            buf[i] = s * env * 0.48f;
        }
        sfxBank[(int)SFX::UI_SNAP] = generateSound(buf);
    }

    // ─── UI_ALERT: Bloomberg-style double ping ───
    {
        float dur = 0.09f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            if (t < 0.025f) {
                double ph = fmod(t * 950.0, 1.0);
                s += synthPulse(ph, 0.5) * expf(-t * 70.0f);
            }
            if (t > 0.045f && t < 0.075f) {
                float lt = t - 0.045f;
                double ph = fmod(lt * 1400.0, 1.0);
                s += synthPulse(ph, 0.5) * expf(-lt * 90.0f) * 0.85f;
            }
            buf[i] = s * 0.52f;
        }
        sfxBank[(int)SFX::UI_ALERT] = generateSound(buf);
    }

    // ─── UI_BLOP: node activation — restrained FM bloom ───
    {
        float dur = 0.14f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double carrier = 0.0, modulator = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            carrier  += 520.0 / SAMPLE_RATE;
            modulator += 780.0 / SAMPLE_RATE;
            float index = 2.2f * expf(-t * 18.0f);
            float s = synthFM(carrier, modulator, index);
            float env = (1.0f - expf(-t * 60.0f)) * expf(-t * 14.0f);
            buf[i] = s * env * 0.42f;
        }
        sfxBank[(int)SFX::UI_BLOP] = generateSound(buf);
    }

    // ─── UI_BLIP: packet routing chirp ───
    {
        float dur = 0.012f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 720.0, 1.0);
            float s = synthPulse(ph, 0.2);
            float env = expf(-t * 250.0f);
            buf[i] = s * env * 0.44f;
        }
        sfxBank[(int)SFX::UI_BLIP] = generateSound(buf);
    }

    // ─── UI_METADATA: metadata chirp — high-to-low institutional sweep ───
    {
        float dur = 0.04f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0.0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 2200.0f - 1600.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float s = synthSine(phase) * 0.6f + synthNoise() * 0.15f * expf(-t * 80.0f);
            float env = expf(-t * 35.0f);
            buf[i] = s * env * 0.38f;
        }
        sfxBank[(int)SFX::UI_METADATA] = generateSound(buf);
    }

    // ─── UI_PACKET_PING: global routing tick ───
    {
        float dur = 0.018f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 880.0, 1.0);
            float s = synthPulse(ph, 0.15) * 0.7f + synthSine(ph) * 0.3f;
            float env = expf(-t * 180.0f);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::UI_PACKET_PING] = generateSound(buf);
    }

    // ─── UI_LOCK_TICK: mechanical institutional click ───
    {
        float dur = 0.022f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 1050.0, 1.0);
            float s = synthPulse(ph, 0.5) * 0.6f + synthTriangle(ph * 0.5) * 0.4f;
            float env = expf(-t * 120.0f);
            buf[i] = s * env * 0.45f;
        }
        sfxBank[(int)SFX::UI_LOCK_TICK] = generateSound(buf);
    }

    // ─── EVENT_BLOOM: civilization shift — harmonic emergence ───
    {
        float dur = 0.55f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double c1 = 0, c2 = 0, c3 = 0, mod = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            c1 += 440.0 / SAMPLE_RATE;
            c2 += 660.0 / SAMPLE_RATE;
            c3 += 880.0 / SAMPLE_RATE;
            mod += 1100.0 / SAMPLE_RATE;
            float index = 3.0f * expf(-t * 7.0f);
            float s1 = synthFM(c1, mod, index * 0.4f);
            float s2 = synthTriangle(c2) * expf(-t * 4.5f) * 0.5f;
            float s3 = synthSine(c3) * expf(-t * 5.5f) * 0.4f;
            float env = (1.0f - expf(-t * 12.0f)) * expf(-t * 2.8f);
            buf[i] = (s1 + s2 + s3) * env * 0.34f;
        }
        sfxBank[(int)SFX::EVENT_BLOOM] = generateSound(buf);
    }

    // ─── EVENT_SHOCKWAVE: adoption wave — sub tension + expanding signal ───
    {
        float dur = 0.75f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double subPhase = 0, bellPhase = 0, bellMod = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            subPhase += 55.0 / SAMPLE_RATE;
            float sub = synthTriangle(subPhase) * expf(-t * 2.5f);
            bellPhase += 660.0 / SAMPLE_RATE;
            bellMod += 1320.0 / SAMPLE_RATE;
            float bellIdx = 1.8f * expf(-t * 9.0f);
            float bell = synthFM(bellPhase, bellMod, bellIdx) * expf(-t * 4.5f);
            float env = (1.0f - expf(-t * 35.0f));
            buf[i] = (sub * 0.55f + bell * 0.45f) * env * 0.48f;
        }
        sfxBank[(int)SFX::EVENT_SHOCKWAVE] = generateSound(buf);
    }

    // ─── EVENT_PIPELINE: cloud synchronization sweep ───
    {
        float dur = 0.65f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 70.0f + 130.0f * std::min(t / 0.35f, 1.0f);
            phase += freq / SAMPLE_RATE;
            float s = synthSawtooth(phase) * 0.25f + synthSine(phase) * 0.55f;
            float env = (1.0f - expf(-t * 6.0f)) * expf(-t * 1.2f);
            buf[i] = s * env * 0.48f;
        }
        sfxBank[(int)SFX::EVENT_PIPELINE] = generateSound(buf);
    }

    // ─── EVENT_LOCK: mechanical lock-in sequence ───
    {
        float dur = 0.22f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        float clickTimes[] = {0.0f, 0.048f, 0.096f, 0.144f};
        float clickFreqs[] = {1150.0f, 950.0f, 750.0f, 580.0f};
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            for (int c = 0; c < 4; c++) {
                float ct = t - clickTimes[c];
                if (ct >= 0.0f && ct < 0.018f) {
                    double ph = fmod(ct * clickFreqs[c], 1.0);
                    s += synthPulse(ph, 0.5) * expf(-ct * 160.0f) * 0.38f;
                }
            }
            buf[i] = s;
        }
        sfxBank[(int)SFX::EVENT_LOCK] = generateSound(buf);
    }

    // ─── EVENT_SPARKLE: token burst cascade ───
    {
        float dur = 0.28f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phases[8] = {};
        float freqs[] = {1800, 2100, 2400, 2700, 3000, 3300, 3600, 3900};
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            for (int k = 0; k < 8; k++) {
                float onset = k * 0.012f;
                if (t >= onset) {
                    float lt = t - onset;
                    phases[k] += freqs[k] / SAMPLE_RATE;
                    s += synthSine(phases[k]) * expf(-lt * 22.0f) * 0.13f;
                }
            }
            buf[i] = s;
        }
        sfxBank[(int)SFX::EVENT_SPARKLE] = generateSound(buf);
    }

    // ─── EVENT_SUB_TENSION: institutional alarm drone swell ───
    {
        float dur = 1.2f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 55.0 / SAMPLE_RATE;
            p2 += 82.5 / SAMPLE_RATE;
            float s = synthTriangle(p1) * 0.55f + synthSine(p2) * 0.35f;
            float env = (1.0f - expf(-t * 1.5f)) * (t < 0.9f ? 1.0f : expf(-(t - 0.9f) * 4.0f));
            buf[i] = s * env * 0.32f;
        }
        sfxBank[(int)SFX::EVENT_SUB_TENSION] = generateSound(buf);
    }

    // ─── EVENT_ALERT_LATTICE: dense overlapping institutional alerts ───
    {
        float dur = 0.5f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            float freqs[] = {750, 880, 1020, 1180, 1350};
            for (int a = 0; a < 5; a++) {
                float onset = a * 0.04f;
                if (t >= onset) {
                    float lt = t - onset;
                    float rate = 5.0f + a * 1.5f;
                    float gate = (fmodf(lt * rate, 1.0f) < 0.25f) ? 1.0f : 0.0f;
                    double ph = fmod(lt * freqs[a], 1.0);
                    s += synthPulse(ph, 0.5) * gate * 0.1f;
                }
            }
            float env = (1.0f - expf(-t * 8.0f)) * expf(-t * 1.5f);
            buf[i] = s * env * 0.42f;
        }
        sfxBank[(int)SFX::EVENT_ALERT_LATTICE] = generateSound(buf);
    }

    // ─── MODEM_HANDSHAKE: tiny institutional connection tones ───
    {
        float dur = 0.35f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            if (t < 0.08f) {
                float freq = 1800.0f + 600.0f * (t / 0.08f);
                phase += freq / SAMPLE_RATE;
                s = synthFM(phase, phase * 2.0, 1.5f) * expf(-t * 20.0f);
            } else if (t < 0.18f) {
                float lt = t - 0.08f;
                phase += 2400.0 / SAMPLE_RATE;
                s = synthSine(phase) * expf(-lt * 15.0f) * 0.7f;
            } else {
                float lt = t - 0.18f;
                phase += 1600.0 / SAMPLE_RATE;
                s = synthTriangle(phase) * expf(-lt * 12.0f) * 0.5f;
            }
            buf[i] = s * 0.4f;
        }
        sfxBank[(int)SFX::MODEM_HANDSHAKE] = generateSound(buf);
    }

    // ─── CRT_ROLLBACK: flyback descending sweep ───
    {
        float dur = 0.55f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 15700.0f - 5700.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float whine = synthSine(phase) * 0.2f;
            float noise = synthNoise() * 0.12f * expf(-t * 3.0f);
            float env = (1.0f - expf(-t * 8.0f)) * expf(-t * 2.0f);
            buf[i] = (whine + noise) * env * 0.35f;
        }
        sfxBank[(int)SFX::CRT_ROLLBACK] = generateSound(buf);
    }

    // ─── TYPING_TICK: terminal keystroke rhythm ───
    {
        float dur = 0.006f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 1300.0, 1.0);
            float s = synthPulse(ph, 0.3) * expf(-t * 600.0f);
            buf[i] = s * 0.42f;
        }
        sfxBank[(int)SFX::TYPING_TICK] = generateSound(buf);
    }

    // ─── INVESTOR_SWEEP: capital flow pulse sweep ───
    {
        float dur = 0.45f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 90.0f + 180.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float s = synthPulse(phase, 0.5) * 0.5f + synthTriangle(phase) * 0.5f;
            float gate = (fmodf(t * 8.0f, 1.0f) < 0.35f) ? 1.0f : 0.3f;
            float env = (1.0f - expf(-t * 6.0f)) * expf(-t * 2.0f);
            buf[i] = s * gate * env * 0.38f;
        }
        sfxBank[(int)SFX::INVESTOR_SWEEP] = generateSound(buf);
    }

    // ─── TRANSITION_SWEEP ───
    {
        float dur = 0.38f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float mid = dur * 0.5f;
            float freq = (t < mid)
                ? (2200.0f - 2000.0f * (t / mid))
                : (350.0f + 450.0f * ((t - mid) / mid));
            phase += freq / SAMPLE_RATE;
            float s = synthTriangle(phase);
            float env = (t < mid) ? (0.2f + 0.8f * (t / mid)) : expf(-(t - mid) * 18.0f);
            buf[i] = s * env * 0.38f;
        }
        sfxBank[(int)SFX::TRANSITION_SWEEP] = generateSound(buf);
    }

    // ─── TRANSITION_CONFIRM ───
    {
        float dur = 0.14f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 550.0f + 550.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float s = synthSine(phase) * 0.6f + synthTriangle(phase) * 0.3f;
            float env = expf(-t * 14.0f);
            buf[i] = s * env * 0.42f;
        }
        sfxBank[(int)SFX::TRANSITION_CONFIRM] = generateSound(buf);
    }

    // ─── COUNTER_TICK ───
    {
        float dur = 0.01f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 950.0, 1.0);
            float s = synthPulse(ph, 0.5);
            float env = 1.0f - (t / dur);
            buf[i] = s * env * 0.42f;
        }
        sfxBank[(int)SFX::COUNTER_TICK] = generateSound(buf);
    }

    // ─── HEARTBEAT: machine civilization pulse ───
    {
        float dur = 0.42f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            if (t < 0.09f) {
                phase += 52.0 / SAMPLE_RATE;
                s = synthTriangle(phase) * expf(-t * 22.0f);
            }
            if (t > 0.14f && t < 0.22f) {
                float lt = t - 0.14f;
                phase += 48.0 / SAMPLE_RATE;
                s = synthTriangle(phase) * expf(-lt * 28.0f) * 0.65f;
            }
            buf[i] = s * 0.48f;
        }
        sfxBank[(int)SFX::HEARTBEAT] = generateSound(buf);
    }

    // ─── SCENE-SPECIFIC SIGNATURES ───

    // SCENE1: dense alert lattice + overheating systems
    {
        float dur = 0.45f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0, sub = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float rate = 3.5f + 14.0f * (t / dur);
            float gate = (fmodf(t * rate, 1.0f) < 0.28f) ? 1.0f : 0.0f;
            phase += 820.0 / SAMPLE_RATE;
            sub += 55.0 / SAMPLE_RATE;
            float alert = synthPulse(phase, 0.5) * gate;
            float tension = synthTriangle(sub) * (1.0f - expf(-t * 2.0f)) * 0.4f;
            float env = (1.0f - expf(-t * 15.0f)) * expf(-t * 1.8f);
            buf[i] = (alert * 0.6f + tension) * env * 0.36f;
        }
        sfxBank[(int)SFX::SCENE1_PULSE] = generateSound(buf);
    }

    // SCENE2: magnetic tape reversal
    {
        float dur = 0.7f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float freq = 2200.0f - 2000.0f * (t / dur);
            phase += freq / SAMPLE_RATE;
            float modRate = 4.0f + 35.0f * (t / dur);
            float mod = (sinf(2.0f * (float)M_PI * modRate * t) + 1.0f) * 0.5f;
            float s = synthNoise() * 0.35f + synthTriangle(phase) * 0.45f;
            float env = expf(-t * 1.8f);
            buf[i] = s * mod * env * 0.34f;
        }
        sfxBank[(int)SFX::SCENE2_REWIND] = generateSound(buf);
    }

    // SCENE3: contained institutional power
    {
        float dur = 1.2f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p60 = 0, p120 = 0, p200 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p60  += 60.0 / SAMPLE_RATE;
            p120 += 120.0 / SAMPLE_RATE;
            p200 += 200.0 / SAMPLE_RATE;
            float s = synthSawtooth(p60) * 0.2f + synthSine(p120) * 0.35f + synthSine(p200) * 0.2f;
            float mod = 0.65f + 0.35f * sinf(2.0f * (float)M_PI * 0.15f * t);
            float env = (1.0f - expf(-t * 2.5f)) * (t < 0.9f ? 1.0f : expf(-(t - 0.9f) * 8.0f));
            buf[i] = s * mod * env * 0.28f;
        }
        sfxBank[(int)SFX::SCENE3_HUM] = generateSound(buf);
    }

    // SCENE4: new institution enters history
    {
        float dur = 0.9f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0, p3 = 0, p4 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 349.0 / SAMPLE_RATE;
            p2 += 440.0 / SAMPLE_RATE;
            p3 += 523.0 / SAMPLE_RATE;
            p4 += 659.0 / SAMPLE_RATE;
            float s1 = synthSine(p1) * (1.0f - expf(-t * 6.0f));
            float s2 = synthSine(p2) * (t > 0.08f ? (1.0f - expf(-(t-0.08f)*6.0f)) : 0.0f);
            float s3 = synthSine(p3) * (t > 0.16f ? (1.0f - expf(-(t-0.16f)*6.0f)) : 0.0f);
            float s4 = synthTriangle(p4) * (t > 0.24f ? (1.0f - expf(-(t-0.24f)*6.0f)) : 0.0f) * 0.5f;
            float env = expf(-t * 1.2f);
            buf[i] = (s1 + s2 * 0.85f + s3 * 0.7f + s4 * 0.4f) * env * 0.3f;
        }
        sfxBank[(int)SFX::SCENE4_BLOOM] = generateSound(buf);
    }

    // SCENE5: idealism before industrialization
    {
        float dur = 1.4f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0, harm = 0;
        float noteFreqs[] = {261.6f, 329.6f, 392.0f, 523.2f};
        float noteTime = 0.32f;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            int noteIdx = std::min((int)(t / noteTime), 3);
            phase += noteFreqs[noteIdx] / SAMPLE_RATE;
            harm += noteFreqs[noteIdx] * 1.5f / SAMPLE_RATE;
            float noteT = fmodf(t, noteTime);
            float s = synthSine(phase) * 0.6f + synthSine(harm) * 0.15f;
            float env = expf(-noteT * 4.0f) * (1.0f - expf(-noteT * 40.0f));
            buf[i] = s * env * 0.32f;
        }
        sfxBank[(int)SFX::SCENE5_MELODY] = generateSound(buf);
    }

    // SCENE6: compute becomes gravity
    {
        float dur = 0.9f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double bassPhase = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float beatT = fmodf(t, 60.0f / 105.0f);
            bassPhase += 55.0 / SAMPLE_RATE;
            float bass = synthTriangle(bassPhase) * expf(-beatT * 12.0f);
            float fan = nextPinkNoise() * 0.18f;
            float rack = 0.0f;
            if (fmodf(t * 4.0f, 1.0f) < 0.15f) {
                double ph = fmod(t * 200.0, 1.0);
                rack = synthPulse(ph, 0.5) * 0.2f;
            }
            float strain = synthSawtooth(bassPhase * 0.5) * (t / dur) * 0.15f;
            buf[i] = (bass * 0.5f + fan + rack + strain) * 0.42f;
        }
        sfxBank[(int)SFX::SCENE6_INDUSTRIAL] = generateSound(buf);
    }

    // SCENE7: scale changes permanently
    {
        float dur = 1.1f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0, p3 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 233.0 / SAMPLE_RATE;
            p2 += 349.0 / SAMPLE_RATE;
            p3 += 466.0 / SAMPLE_RATE;
            float s = synthSine(p1) * 0.4f + synthTriangle(p2) * 0.35f + synthSine(p3) * 0.3f;
            float env = (1.0f - expf(-t * 1.8f)) * expf(-std::max(0.0f, t - 0.7f) * 3.5f);
            buf[i] = s * env * 0.34f;
        }
        sfxBank[(int)SFX::SCENE7_SWELL] = generateSound(buf);
    }

    // SCENE8: terminal wake — electrically historic
    {
        float dur = 0.55f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phase = 0, flyback = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            phase += 35.0 / SAMPLE_RATE;
            float thump = synthTriangle(phase) * expf(-t * 18.0f) * (t < 0.08f ? 1.0f : 0.0f);
            flyback += 15700.0 / SAMPLE_RATE;
            float whine = synthSine(flyback) * (1.0f - expf(-t * 8.0f)) * expf(-t * 2.5f) * 0.12f;
            float st = synthNoise() * expf(-t * 35.0f) * 0.25f;
            float boot = synthPulse(t * 3.0, 0.5) * (t > 0.1f && t < 0.3f ? 0.15f : 0.0f);
            buf[i] = (thump * 0.5f + whine + st + boot) * 0.44f;
        }
        sfxBank[(int)SFX::SCENE8_WAKEUP] = generateSound(buf);
    }

    // SCENE9: ecosystem-wide acceleration
    {
        float dur = 0.85f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            float alertFreqs[] = {720, 900, 1080, 1260, 580, 840, 1140};
            for (int a = 0; a < 7; a++) {
                float onset = a * 0.06f;
                if (t >= onset) {
                    float lt = t - onset;
                    float repRate = 5.0f + a * 2.5f + 8.0f * (t / dur);
                    float gate = (fmodf(lt * repRate, 1.0f) < 0.25f) ? 1.0f : 0.0f;
                    double ph = fmod(lt * alertFreqs[a], 1.0);
                    s += synthPulse(ph, 0.5) * gate * 0.09f;
                }
            }
            float env = (1.0f - expf(-t * 8.0f)) * expf(-t * 0.9f);
            buf[i] = s * env * 0.4f;
        }
        sfxBank[(int)SFX::SCENE9_ALERT_STORM] = generateSound(buf);
    }

    // SCENE10: strategic equilibrium — not triumphant, unresolved
    {
        float dur = 2.4f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0, p3 = 0, net = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 54.5 / SAMPLE_RATE;
            p2 += 81.8 / SAMPLE_RATE;
            p3 += 109.0 / SAMPLE_RATE;
            net += 330.0 / SAMPLE_RATE;
            float wobble = 1.0f + 0.008f * sinf(2.0f * (float)M_PI * 0.09f * t);
            float s = synthSine(p1 * wobble) * 0.42f
                    + synthSine(p2 * wobble) * 0.32f
                    + synthTriangle(p3) * 0.15f
                    + synthSine(net) * 0.08f * sinf(2.0f * (float)M_PI * 0.05f * t);
            float breath = 0.72f + 0.28f * sinf(2.0f * (float)M_PI * 0.1f * t);
            float env = (1.0f - expf(-t * 0.7f)) * (t < 1.8f ? 1.0f : expf(-(t - 1.8f) * 2.0f));
            buf[i] = s * breath * env * 0.26f;
        }
        sfxBank[(int)SFX::SCENE10_DRONE] = generateSound(buf);
    }

    // UI_RELAY: infrastructure relay click
    {
        float dur = 0.016f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            double ph = fmod(t * 950.0, 1.0);
            float s = synthPulse(ph, 0.4) * 0.6f + synthNoise() * 0.2f;
            buf[i] = s * expf(-t * 280.0f) * 0.44f;
        }
        sfxBank[(int)SFX::UI_RELAY] = generateSound(buf);
    }

    // SACRED_CHIME: restrained threshold — not magical, inevitable
    {
        float dur = 0.65f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            p1 += 523.25 / SAMPLE_RATE;
            p2 += 659.25 / SAMPLE_RATE;
            float s1 = synthSine(p1) * (1.0f - expf(-t * 25.0f));
            float s2 = synthSine(p2) * (t > 0.06f ? (1.0f - expf(-(t-0.06f)*20.0f)) : 0.0f) * 0.7f;
            float env = expf(-t * 2.2f);
            float imperfection = 1.0f + 0.006f * sinf(2.0f * (float)M_PI * 7.3f * t);
            buf[i] = (s1 + s2) * env * imperfection * 0.32f;
        }
        sfxBank[(int)SFX::SACRED_CHIME] = generateSound(buf);
    }

    // THRESHOLD_CROSS: civilization crossing — tiny bloom, immense implication
    {
        float dur = 1.0f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double sub = 0, bloom = 0, mod = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            sub += 48.0 / SAMPLE_RATE;
            bloom += 440.0 / SAMPLE_RATE;
            mod += 660.0 / SAMPLE_RATE;
            float subL = synthTriangle(sub) * (1.0f - expf(-t * 1.2f)) * 0.35f;
            float bloomL = synthFM(bloom, mod, 1.5f * expf(-t * 4.0f)) * expf(-t * 1.8f) * 0.4f;
            float env = (1.0f - expf(-t * 8.0f)) * (t < 0.7f ? 1.0f : expf(-(t-0.7f)*3.0f));
            buf[i] = (subL + bloomL) * env * 0.42f;
        }
        sfxBank[(int)SFX::THRESHOLD_CROSS] = generateSound(buf);
    }

    // COMPUTE_PULSE: digital steel mill — heavy, hungry, electrical
    {
        float dur = 0.7f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double bass = 0, xfmr = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float beatT = fmodf(t, 60.0f / 100.0f);
            bass += 50.0 / SAMPLE_RATE;
            xfmr += 100.0 / SAMPLE_RATE;
            float thud = synthTriangle(bass) * expf(-beatT * 10.0f);
            float xfmrH = synthSawtooth(xfmr) * 0.2f * (1.0f - expf(-t * 3.0f));
            float relay = (fmodf(t * 3.0f, 1.0f) < 0.08f)
                ? synthPulse(t * 200.0, 0.5) * 0.15f : 0.0f;
            buf[i] = (thud * 0.55f + xfmrH + relay) * 0.44f;
        }
        sfxBank[(int)SFX::COMPUTE_PULSE] = generateSound(buf);
    }

    // ADOPTION_WAVE: public touches the machine
    {
        float dur = 0.9f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double phases[6] = {};
        float freqs[] = {600, 750, 900, 1050, 1200, 1350};
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float s = 0.0f;
            for (int k = 0; k < 6; k++) {
                float onset = k * 0.04f;
                if (t >= onset) {
                    float lt = t - onset;
                    phases[k] += freqs[k] / SAMPLE_RATE;
                    s += synthSine(phases[k]) * expf(-lt * 3.5f) * 0.14f;
                }
            }
            float chatter = synthNoise() * 0.08f * (t / dur);
            float env = (1.0f - expf(-t * 5.0f)) * expf(-t * 0.8f);
            buf[i] = (s + chatter) * env * 0.38f;
        }
        sfxBank[(int)SFX::ADOPTION_WAVE] = generateSound(buf);
    }

    // STRATEGIC_PULSE: institutional heartbeat — authoritative, unresolved
    {
        float dur = 0.5f;
        int n = (int)(SAMPLE_RATE * dur);
        std::vector<float> buf(n);
        double p1 = 0, p2 = 0;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SAMPLE_RATE;
            float beatT = fmodf(t, 60.0f / 80.0f);
            p1 += 55.0 / SAMPLE_RATE;
            p2 += 82.5 / SAMPLE_RATE;
            float pulse = synthTriangle(p1) * expf(-beatT * 8.0f) * 0.5f;
            float drone = synthSine(p2) * 0.3f;
            float env = (1.0f - expf(-t * 4.0f)) * expf(-t * 1.5f);
            buf[i] = (pulse + drone) * env * 0.36f;
        }
        sfxBank[(int)SFX::STRATEGIC_PULSE] = generateSound(buf);
    }
}

// ════════════════════════════════════════════════════════════════════
// SCENE AUDIO PROFILES
// ════════════════════════════════════════════════════════════════════

AmbientProfile AudioEngine::ambientForScene(int scene) {
    AmbientProfile p;
    // hum, noise, pulse, buzz, humFreq, cutoff, pulseFreq, fan, chatter, drift, static, vib, xfmr, hiss, fatigue
    switch (scene) {
        case 0:
            p = {0.15f, 0.24f, 10.0f, 0.15f, 63.0f, 1100.0f, 900.0f,
                 0.09f, 7.0f, 0.08f, 0.13f, 0.11f, 0.04f, 0.06f, 0.05f};
            break;
        case 1:
            p = {0.08f, 0.18f, 2.0f, 0.07f, 57.0f, 520.0f, 460.0f,
                 0.04f, 1.5f, 0.15f, 0.09f, 0.04f, 0.02f, 0.05f, 0.08f};
            break;
        case 2:
            p = {0.05f, 0.05f, 0.5f, 0.13f, 57.0f, 320.0f, 1050.0f,
                 0.02f, 0.3f, 0.02f, 0.03f, 0.05f, 0.06f, 0.03f, 0.02f};
            break;
        case 3: // Early OpenAI — clean, sparse, academic
            p = {0.025f, 0.03f, 1.2f, 0.015f, 49.0f, 700.0f, 620.0f,
                 0.01f, 0.8f, 0.05f, 0.02f, 0.02f, 0.01f, 0.02f, 0.01f};
            break;
        case 4:
            p = {0.02f, 0.025f, 0.4f, 0.025f, 47.0f, 520.0f, 460.0f,
                 0.008f, 0.2f, 0.03f, 0.015f, 0.015f, 0.01f, 0.015f, 0.01f};
            break;
        case 5: // Compute — digital steel mill
            p = {0.16f, 0.2f, 6.0f, 0.14f, 64.0f, 400.0f, 720.0f,
                 0.22f, 4.0f, 0.05f, 0.12f, 0.18f, 0.2f, 0.08f, 0.06f};
            break;
        case 6: // Microsoft — synchronized infrastructure
            p = {0.13f, 0.08f, 3.0f, 0.11f, 54.0f, 560.0f, 560.0f,
                 0.12f, 2.0f, 0.03f, 0.09f, 0.12f, 0.15f, 0.05f, 0.03f};
            break;
        case 7: // ChatGPT — terminal sacred, public signal
            p = {0.07f, 0.16f, 7.0f, 0.06f, 51.0f, 920.0f, 760.0f,
                 0.07f, 6.0f, 0.06f, 0.07f, 0.07f, 0.05f, 0.07f, 0.04f};
            break;
        case 8: // Panic — controlled system overload
            p = {0.22f, 0.24f, 14.0f, 0.18f, 64.0f, 1500.0f, 980.0f,
                 0.12f, 12.0f, 0.1f, 0.16f, 0.14f, 0.06f, 0.08f, 0.08f};
            break;
        case 9: // Race Map — strategic, distant, unresolved
            p = {0.1f, 0.04f, 1.5f, 0.11f, 53.0f, 620.0f, 450.0f,
                 0.05f, 1.0f, 0.04f, 0.04f, 0.09f, 0.08f, 0.03f, 0.02f};
            break;
        default:
            p = {0.03f, 0.04f, 1.0f, 0.02f, 60.0f, 600.0f, 500.0f,
                 0.02f, 1.0f, 0.02f, 0.03f, 0.03f, 0.02f, 0.03f, 0.02f};
            break;
    }
    return p;
}

MusicProfile AudioEngine::musicForScene(int scene) {
    MusicProfile m;
    switch (scene) {
        case 0:
            m = {132.0f, 146.83f, 220.0f, 1.0f, 0.0f, 0.16f, 0.38f, 0.65f, 0.08f, 0.06f, 0.1f,
                 {1.0f, 0.944f, 1.0f, 0.89f, 1.0f, 0.944f, 1.06f, 1.0f}, 8};
            break;
        case 1:
            m = {72.0f, 110.0f, 165.0f, 0.0f, 0.0f, 0.2f, 0.1f, 0.25f, 0.35f, 0.12f, 0.15f,
                 {1.0f, 1.5f, 1.33f, 1.0f, 1.5f, 1.33f, 1.0f, 1.0f}, 4};
            break;
        case 2:
            m = {65.0f, 146.83f, 220.0f, 0.0f, 0.0f, 0.26f, 0.06f, 0.08f, 0.75f, 0.03f, 0.25f,
                 {1.0f, 1.0f, 1.0f, 1.0f}, 4};
            break;
        case 3: // Early OpenAI — academic optimism
            m = {85.0f, 174.6f, 261.6f, 0.4f, 1.0f, 0.24f, 0.22f, 0.12f, 0.15f, 0.04f, 0.05f,
                 {1.0f, 1.26f, 1.5f, 1.0f, 1.26f, 1.5f, 1.19f, 1.0f}, 8};
            break;
        case 4:
            m = {76.0f, 130.8f, 196.0f, 0.0f, 1.0f, 0.3f, 0.15f, 0.04f, 0.45f, 0.05f, 0.2f,
                 {1.0f, 1.25f, 1.5f, 2.0f, 1.5f, 1.25f, 1.0f, 1.0f}, 8};
            break;
        case 5: // Compute era — heavy, industrial, hungry
            m = {105.0f, 65.4f, 98.0f, 1.0f, 0.0f, 0.1f, 0.58f, 0.55f, 0.1f, 0.03f, 0.05f,
                 {1.0f, 1.0f, 1.19f, 1.0f, 1.0f, 1.0f, 1.19f, 1.0f}, 8};
            break;
        case 6:
            m = {90.0f, 116.5f, 174.6f, 0.5f, 0.0f, 0.3f, 0.4f, 0.22f, 0.15f, 0.02f, 0.08f,
                 {1.0f, 1.5f, 1.0f, 1.5f, 1.33f, 1.5f, 1.0f, 1.33f}, 8};
            break;
        case 7: // ChatGPT era — unstable, accelerating
            m = {115.0f, 146.83f, 220.0f, 1.0f, 1.0f, 0.24f, 0.45f, 0.5f, 0.1f, 0.08f, 0.12f,
                 {1.0f, 1.26f, 1.5f, 2.0f, 1.5f, 1.26f, 1.5f, 2.0f}, 8};
            break;
        case 8:
            m = {140.0f, 146.83f, 220.0f, 1.0f, 1.0f, 0.1f, 0.2f, 0.75f, 0.03f, 0.1f, 0.05f,
                 {1.0f, 1.06f, 1.19f, 1.0f, 1.33f, 1.06f, 1.19f, 1.41f}, 8};
            break;
        case 9: // Strategic — restrained, melancholic, unresolved
            m = {78.0f, 146.83f, 220.0f, 0.5f, 0.0f, 0.26f, 0.26f, 0.25f, 0.4f, 0.06f, 0.35f,
                 {1.0f, 1.5f, 1.0f, 1.33f, 1.0f, 1.5f, 1.33f, 1.0f}, 8};
            break;
        default:
            m = {90.0f, 146.83f, 220.0f, 0.0f, 0.0f, 0.2f, 0.2f, 0.0f, 0.2f, 0.02f, 0.1f,
                 {1.0f, 1.0f, 1.5f, 1.0f}, 4};
            break;
    }
    return m;
}

float AudioEngine::intensityForScene(int scene, float progress) {
    float base[] = {0.75f, 0.28f, 0.18f, 0.38f, 0.28f, 0.62f, 0.68f, 0.82f, 0.92f, 0.48f};
    float b = (scene >= 0 && scene < 10) ? base[scene] : 0.3f;
    float pMod = 0.0f;
    if (scene == 0) pMod = progress * 0.25f;
    else if (scene == 5) pMod = progress * 0.3f;
    else if (scene == 7) pMod = progress * 0.18f;
    else if (scene == 8) pMod = progress * 0.08f;
    else if (scene == 9) pMod = -progress * 0.35f;
    else if (scene == 2) pMod = -progress * 0.05f;
    return std::max(0.0f, std::min(1.0f, b + pMod));
}

void AudioEngine::updateReactiveState(int scene, float progress) {
    reactive = {};

    switch (scene) {
        case 0:
            reactive.alertDensity = 0.45f + progress * 0.55f;
            reactive.chatterDensity = 0.35f + progress * 0.65f;
            reactive.institutionalTension = 0.5f + progress * 0.5f;
            reactive.nodeDensity = progress * 0.5f;
            break;
        case 1:
            reactive.timelineIntensity = 1.0f - progress * 0.6f;
            reactive.chatterDensity = (1.0f - progress) * 0.35f;
            break;
        case 2:
            reactive.nodeDensity = 0.28f;
            reactive.chatterDensity = 0.1f;
            reactive.institutionalTension = 0.15f;
            break;
        case 3:
            reactive.nodeDensity = std::min(progress * 1.6f, 1.0f);
            reactive.chatterDensity = progress * 0.35f;
            reactive.institutionalTension = progress * 0.2f;
            break;
        case 4:
            reactive.chatterDensity = 0.08f;
            reactive.institutionalTension = 0.1f;
            break;
        case 5:
            reactive.computePressure = 0.35f + progress * 0.65f;
            reactive.chatterDensity = progress * 0.55f;
            reactive.institutionalTension = 0.3f + progress * 0.4f;
            break;
        case 6:
            reactive.capitalFlow = std::max(0.0f, std::min((progress - 0.15f) * 1.6f, 1.0f));
            reactive.computePressure = 0.45f + progress * 0.3f;
            reactive.institutionalTension = 0.4f;
            break;
        case 7:
            reactive.chatterDensity = 0.15f + progress * 0.85f;
            reactive.nodeDensity = progress;
            reactive.adoptionWave = std::max(0.0f, (progress - 0.25f) * 1.4f);
            reactive.institutionalTension = 0.3f + progress * 0.5f;
            break;
        case 8:
            reactive.alertDensity = 0.55f + progress * 0.45f;
            reactive.nodeDensity = progress;
            reactive.startupProliferation = progress;
            reactive.capitalFlow = progress * 0.85f;
            reactive.chatterDensity = 0.55f + progress * 0.45f;
            reactive.institutionalTension = 0.6f + progress * 0.4f;
            break;
        case 9:
            reactive.nodeDensity = 0.55f;
            reactive.chatterDensity = 0.28f - progress * 0.12f;
            reactive.institutionalTension = 0.35f - progress * 0.1f;
            break;
    }

    harmonicFatigue += currentAmbient.fatigueRate * 0.001f;
    harmonicFatigue = std::min(harmonicFatigue, 0.4f);
}

void AudioEngine::scheduleSilenceDrop(int scene) {
    float intervals[] = {5.0f, 4.5f, 7.0f, 5.5f, 6.5f, 4.0f, 5.0f, 4.5f, 3.5f, 6.0f};
    float interval = (scene >= 0 && scene < 10) ? intervals[scene] : 5.0f;
    nextSilenceDrop = globalClock + interval + (rand() % 200) * 0.01f;
}

void AudioEngine::updatePreImpactSilence(int scene, float progress, float dt) {
    preImpactTarget = 1.0f;
    machineLanguageGate = 1.0f;
    civilHarmonicGate = 1.0f;

    // Silence as weapon — strip layers before sacred moments
    struct ImpactPoint { float at; float strip; };
    ImpactPoint impacts[10][4] = {
        {{0.02f, 0.85f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.04f, 0.7f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.18f, 0.6f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.08f, 0.55f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.18f, 0.5f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.02f, 0.92f}, {0.68f, 0.75f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, // ChatGPT sacred
        {{0.12f, 0.65f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.06f, 0.5f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
    };

    if (scene >= 0 && scene < 10) {
        for (int i = 0; i < 4; i++) {
            float at = impacts[scene][i].at;
            float strip = impacts[scene][i].strip;
            if (at <= 0.0f) continue;
            float window = 0.06f;
            if (progress >= at - window && progress < at) {
                float t = (progress - (at - window)) / window;
                preImpactTarget = 1.0f - strip * t;
                machineLanguageGate = 1.0f - strip * t;
                civilHarmonicGate = 1.0f - strip * t * 0.95f;
            }
        }
    }

    preImpactGate += (preImpactTarget - preImpactGate) * dt * 8.0f;
    machineLanguageGate += (preImpactTarget - machineLanguageGate) * dt * 6.0f;
    civilHarmonicGate += (preImpactTarget - civilHarmonicGate) * dt * 5.0f;

    // ChatGPT sacred ignition choreography
    if (scene == 7) {
        if (progress < 0.03f) {
            machineLanguageGate = 0.05f;
            civilHarmonicGate = 0.08f;
            electricalLifeGate = 1.0f;
        } else if (progress < 0.06f && !sacredMomentFired) {
            machineLanguageGate = 0.15f;
            civilHarmonicGate = 0.12f;
        } else {
            electricalLifeGate = 1.0f;
        }
    } else {
        electricalLifeGate = 1.0f;
    }
}

void AudioEngine::updateSilenceDesign(int scene, float dt) {
    silenceTimer += dt;
    if (globalClock >= nextSilenceDrop) {
        scheduleSilenceDrop(scene);
        civilHarmonicGate = std::min(civilHarmonicGate, 0.12f);
        machineLanguageGate = std::min(machineLanguageGate, 0.08f);
        silenceTimer = 0.0f;
    }

    float targetGate = 1.0f;
    if (currentMusic.silenceBias > 0.35f) {
        float breath = sinf((float)(globalClock * 0.22)) * 0.5f + 0.5f;
        targetGate = 0.5f + breath * 0.5f;
    }
    silenceGate += (targetGate - silenceGate) * dt * 2.5f;
}

// ════════════════════════════════════════════════════════════════════
// VOICE ALLOCATION
// ════════════════════════════════════════════════════════════════════

int AudioEngine::allocateVoice() {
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
    SetSoundVolume(sfxBank[idx], volume * sfxVolume * masterVolume * duckLevel);
    SetSoundPitch(sfxBank[idx], pitch);
    SetSoundPan(sfxBank[idx], pan);
    PlaySound(sfxBank[idx]);
}

void AudioEngine::triggerSceneEvent(int sceneIndex, float progress) {
    switch (sceneIndex) {
        case 0:
            if (progress > 0.05f && progress < 0.07f)
                playSFX(SFX::EVENT_ALERT_LATTICE, 0.55f);
            if (progress > 0.2f && progress < 0.22f)
                playSFX(SFX::SCENE1_PULSE, 0.65f);
            if (progress > 0.4f && progress < 0.42f)
                playSFX(SFX::SCENE1_PULSE, 0.8f, 1.08f);
            if (progress > 0.55f && progress < 0.57f)
                playSFX(SFX::EVENT_SUB_TENSION, 0.5f);
            if (progress > 0.75f && progress < 0.77f)
                playSFX(SFX::SCENE1_PULSE, 1.0f, 1.18f);
            break;
        case 1:
            if (progress > 0.05f && progress < 0.07f)
                playSFX(SFX::SCENE2_REWIND, 0.7f);
            if (progress > 0.15f && progress < 0.17f)
                playSFX(SFX::CRT_ROLLBACK, 0.45f);
            if (progress > 0.45f && progress < 0.47f)
                playSFX(SFX::TRANSITION_CONFIRM, 0.35f, 0.9f);
            break;
        case 2:
            if (progress > 0.12f && progress < 0.14f)
                playSFX(SFX::SCENE3_HUM, 0.38f);
            if (progress > 0.45f && progress < 0.47f)
                playSFX(SFX::UI_METADATA, 0.3f);
            break;
        case 3:
            if (progress > 0.15f && progress < 0.17f)
                playSFX(SFX::SCENE4_BLOOM, 0.65f);
            if (progress > 0.3f && progress < 0.32f)
                playSFX(SFX::MODEM_HANDSHAKE, 0.5f);
            if (progress > 0.55f && progress < 0.57f)
                playSFX(SFX::EVENT_BLOOM, 0.48f, 1.15f);
            if (progress > 0.75f && progress < 0.77f)
                playSFX(SFX::UI_BLOP, 0.4f, 1.1f);
            break;
        case 4:
            if (progress > 0.08f && progress < 0.10f)
                playSFX(SFX::SCENE5_MELODY, 0.48f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::UI_LOCK_TICK, 0.35f);
            break;
        case 5:
            if (progress > 0.08f && progress < 0.10f)
                playSFX(SFX::COMPUTE_PULSE, 0.62f);
            if (progress > 0.3f && progress < 0.32f)
                playSFX(SFX::SCENE6_INDUSTRIAL, 0.68f, 1.04f);
            if (progress > 0.55f && progress < 0.57f)
                playSFX(SFX::COMPUTE_PULSE, 0.72f, 1.08f);
            if (progress > 0.78f && progress < 0.80f)
                playSFX(SFX::SCENE6_INDUSTRIAL, 0.78f, 1.14f);
            break;
        case 6:
            if (progress > 0.2f && progress < 0.22f)
                playSFX(SFX::EVENT_PIPELINE, 0.58f);
            if (progress > 0.45f && progress < 0.47f)
                playSFX(SFX::SCENE7_SWELL, 0.68f);
            if (progress > 0.58f && progress < 0.60f)
                playSFX(SFX::EVENT_LOCK, 0.52f);
            break;
        case 7: // Sacred ignition — civilization crosses threshold
            if (progress > 0.04f && progress < 0.06f && !sacredMomentFired) {
                playSFX(SFX::SACRED_CHIME, 0.58f);
                sacredMomentFired = true;
            }
            if (progress > 0.06f && progress < 0.08f)
                playSFX(SFX::SCENE8_WAKEUP, 0.55f);
            if (progress > 0.18f && progress < 0.20f && !thresholdCrossed) {
                playSFX(SFX::THRESHOLD_CROSS, 0.72f);
                thresholdCrossed = true;
            }
            if (progress > 0.32f && progress < 0.34f)
                playSFX(SFX::EVENT_SPARKLE, 0.52f);
            if (progress > 0.52f && progress < 0.54f)
                playSFX(SFX::ADOPTION_WAVE, 0.62f);
            if (progress > 0.72f && progress < 0.74f)
                playSFX(SFX::EVENT_SHOCKWAVE, 0.75f);
            break;
        case 8:
            if (progress > 0.1f && progress < 0.12f)
                playSFX(SFX::SCENE9_ALERT_STORM, 0.58f);
            if (progress > 0.35f && progress < 0.37f)
                playSFX(SFX::INVESTOR_SWEEP, 0.55f);
            if (progress > 0.55f && progress < 0.57f)
                playSFX(SFX::SCENE9_ALERT_STORM, 0.75f, 1.12f);
            if (progress > 0.8f && progress < 0.82f)
                playSFX(SFX::INVESTOR_SWEEP, 0.7f, 1.15f);
            break;
        case 9:
            if (progress > 0.06f && progress < 0.08f)
                playSFX(SFX::SCENE10_DRONE, 0.45f);
            if (progress > 0.25f && progress < 0.27f)
                playSFX(SFX::STRATEGIC_PULSE, 0.4f);
            if (progress > 0.5f && progress < 0.52f)
                playSFX(SFX::HEARTBEAT, 0.38f);
            if (progress > 0.78f && progress < 0.80f)
                playSFX(SFX::STRATEGIC_PULSE, 0.35f, 0.92f);
            break;
    }
}

void AudioEngine::triggerMicroFeedback(int sceneIndex, float progress, float dt) {
    globalClock += dt;

    // Packet routing ticks scale with chatter density
    ambientChatterTimer += dt;
    float chatterInterval = 1.0f / (0.5f + reactive.chatterDensity * 12.0f
                                    + currentAmbient.chatterRate);
    if (ambientChatterTimer >= chatterInterval) {
        ambientChatterTimer -= chatterInterval;
        if (reactive.chatterDensity > 0.15f && globalClock - lastBlipTime > 0.04) {
            float vol = 0.12f + reactive.chatterDensity * 0.15f;
            float pitch = 0.85f + (rand() % 30) * 0.01f;
            playSFX(SFX::UI_BLIP, vol, pitch);
            lastBlipTime = globalClock;
        }
    }

    // Scene-specific continuous micro-feedback
    switch (sceneIndex) {
        case 1: // Timeline magnetic ticks
            if (fmodf(progress * 20.0f, 1.0f) < dt * 20.0f && progress < 0.5f) {
                playSFX(SFX::UI_SNAP, 0.12f, 0.7f + progress * 0.3f);
            }
            break;
        case 2: // Isolated diagnostic beeps — silence carries meaning
            if (fmodf(globalClock, 3.5f) < dt && (rand() % 3) == 0) {
                playSFX(SFX::UI_METADATA, 0.18f, 0.9f);
            }
            break;
        case 3: // Constellation pings as node emerges
            if (progress > 0.2f && fmodf(progress * 8.0f, 1.0f) < dt * 8.0f) {
                playSFX(SFX::UI_PACKET_PING, 0.15f + progress * 0.1f,
                       0.9f + (progress - 0.2f) * 0.3f);
            }
            break;
        case 5: // Digital steel mill — relay + cooling rhythm
            if (reactive.computePressure > 0.3f
                && fmodf(globalClock * (1.5 + reactive.computePressure * 4.0), 1.0f) < dt * 5.0f) {
                playSFX(SFX::UI_RELAY, 0.08f + reactive.computePressure * 0.12f, 0.82f);
            }
            if (reactive.computePressure > 0.5f
                && fmodf(globalClock * (2.0 + reactive.computePressure * 3.0), 1.0f) < dt * 4.0f) {
                playSFX(SFX::UI_LOCK_TICK, 0.1f + reactive.computePressure * 0.1f, 0.85f);
            }
            break;
        case 7: // Sacred terminal — typing then adoption chatter
            if (progress > 0.08f && progress < 0.7f) {
                float typingRate = 3.0f + progress * 10.0f;
                if (fmodf(globalClock * typingRate, 1.0f) < dt * typingRate) {
                    playSFX(SFX::TYPING_TICK, 0.13f + (rand() % 4) * 0.01f,
                           0.88f + (rand() % 18) * 0.01f);
                }
            }
            if (reactive.adoptionWave > 0.2f
                && fmodf(globalClock * (4.0 + reactive.adoptionWave * 6.0), 1.0f) < dt * 6.0f) {
                playSFX(SFX::UI_BLIP, 0.1f + reactive.adoptionWave * 0.12f,
                       0.9f + reactive.adoptionWave * 0.2f);
            }
            break;
        case 8: // Controlled overload — startup blooms, capped density
            if (progress > 0.12f && fmodf(progress * 10.0f, 1.0f) < dt * 10.0f) {
                float vol = std::min(0.14f + progress * 0.1f, 0.22f);
                playSFX(SFX::UI_BLOP, vol, 0.92f + progress * 0.35f);
            }
            if (reactive.startupProliferation > 0.3f && (rand() % 5) == 0) {
                playSFX(SFX::UI_RELAY, 0.1f, 0.95f + reactive.startupProliferation * 0.2f);
            }
            break;
        default:
            break;
    }

    // Capital flow increases pulse tempo (modulates music BPM externally)
    if (reactive.capitalFlow > 0.3f) {
        musicBPM += reactive.capitalFlow * dt * 2.0;
    }
}

// ════════════════════════════════════════════════════════════════════
// REAL-TIME AUDIO RENDERING — living infrastructure stack
// ════════════════════════════════════════════════════════════════════

float AudioEngine::renderElectricalLife(double dt) {
    float amb = 0.0f;
    float wobble = memoryWobble();

    ambientDriftPhase += dt * (0.25 + currentAmbient.driftAmount * 0.5);
    float drift = 1.0f + currentAmbient.driftAmount
                  * (float)sin(ambientDriftPhase * 2.0 * M_PI) * 0.1f;
    float humFreq = currentAmbient.humFreq * drift * wobble;

    ambientPhase += humFreq * dt;
    if (ambientPhase > 1000.0) ambientPhase -= 1000.0;
    float hum = synthSine(ambientPhase) * 0.36f
               + synthSine(ambientPhase * 2.01) * 0.26f
               + synthSine(ambientPhase * 2.97) * 0.16f;
    amb += hum * currentAmbient.humLevel;

    ambientBuzzPhase += 60.0 * dt * wobble;
    if (ambientBuzzPhase > 1000.0) ambientBuzzPhase -= 1000.0;
    amb += synthTriangle(ambientBuzzPhase) * currentAmbient.buzzLevel * 0.26f;

    float pink = nextPinkNoise();
    noiseSample = noiseSample * 0.93f + pink * 0.07f;
    amb += noiseSample * currentAmbient.noiseLevel;
    amb += noiseSample * currentAmbient.staticPressure * 0.45f;
    amb += noiseSample * currentAmbient.hissLevel * 0.3f;
    amb += noiseSample * (historicalWear * 0.04f + chatgptAudioScar * 0.06f);
    amb += noiseSample * archInstability * 0.05f;
    if (cartridgeCrackle > 0.02f && (rand() % 200) == 0)
        amb += synthNoise() * cartridgeCrackle * 0.15f;

    ambientFanPhase += (380.0 + reactive.computePressure * 40.0) * dt;
    if (ambientFanPhase > 1000.0) ambientFanPhase -= 1000.0;
    float fan = synthNoise() * 0.28f + synthSine(ambientFanPhase) * 0.38f;
    fan *= 0.4f + reactive.computePressure * 0.6f;
    amb += fan * (currentAmbient.fanLevel + interpForgeInvasion * 0.12f);

    transformerPhase += (90.0 + reactive.computePressure * 30.0) * dt;
    if (transformerPhase > 1000.0) transformerPhase -= 1000.0;
    float xfmr = synthSawtooth(transformerPhase) * 0.15f + synthSine(transformerPhase) * 0.25f;
    amb += xfmr * (currentAmbient.transformerLevel + interpForgeInvasion * 0.08f);

    // Empire synchronization pulse — stabilizes chaotic routing
    if (interpEmpirePulse > 0.05f) {
        float sync = (float)sin(globalClock * 2.0 * M_PI * 2.0) * 0.5f + 0.5f;
        amb += synthSine(globalClock * 440.0) * sync * interpEmpirePulse * 0.04f;
    }

    ambientVibPhase += dt * (0.7 + reactive.computePressure * 2.0);
    float vib = (float)sin(ambientVibPhase * 2.0 * M_PI);
    amb *= 1.0f + vib * currentAmbient.vibrationLevel * 0.18f;

    // Relay pacing — machine becomes percussion
    relayTimer += dt;
    float relayRate = 0.5f + reactive.computePressure * 2.0f + reactive.capitalFlow * 1.5f;
    if (relayRate > 0.0f && relayTimer >= 1.0 / relayRate) {
        relayTimer -= 1.0 / relayRate;
        if ((rand() % 4) == 0) {
            int v = allocateVoice();
            Envelope e = {0.001f, 0.003f, 0.0f, 0.006f};
            playVoice(v, 700.0f + (float)(rand() % 200), 0.01f, 0, e, 0.012f);
        }
    }

    // Packet cadence — tiny chirps, planetary routing
    ambientPulseTimer += dt;
    float pulseRate = currentAmbient.pulseRate
                    + reactive.chatterDensity * 7.0f
                    + reactive.alertDensity * 5.0f
                    + reactive.capitalFlow * 4.0f
                    + reactive.startupProliferation * 3.0f
                    + chatgptAudioScar * 4.0f
                    + historicalWear * 2.0f
                    + interpClimateDensity * 5.0f
                    + archAbandoned * 3.0f;
    pulseRate = std::min(pulseRate, 22.0f);
    if (pulseRate > 0.0f) {
        float interval = 1.0f / pulseRate;
        if (ambientPulseTimer >= interval) {
            ambientPulseTimer -= interval;
            int v = allocateVoice();
            Envelope e = {0.001f, 0.004f, 0.0f, 0.007f};
            float freq = (currentAmbient.pulseFreq + (float)(rand() % 180 - 90)) * wobble;
            float vol = 0.012f + reactive.chatterDensity * 0.022f;
            playVoice(v, freq, 0.011f, 0, e, vol);
        }
    }

    float fatigue = 1.0f - harmonicFatigue * 0.3f;
    return amb * fatigue * electricalLifeGate;
}

float AudioEngine::renderCivilizationalHarmonics(double dt) {
    float mus = 0.0f;
    float wobble = memoryWobble();
    double beatLen = 60.0 / musicBPM;

    musicBeatPhase += dt;
    if (musicBeatPhase >= beatLen) {
        musicBeatPhase -= beatLen;
        if (currentMusic.arpEnabled > 0.5f && currentMusic.arpLength > 0) {
            currentArpNote = (currentArpNote + 1) % currentMusic.arpLength;
            int v = allocateVoice();
            float freq = currentMusic.rootFreq * currentMusic.arpNotes[currentArpNote] * wobble;
            float instability = 1.0f + currentMusic.harmonicDrift
                              * (float)sin(civilHarmonicPhase * 2.0 * M_PI) * 0.02f;
            freq *= instability;
            Envelope e = {0.004f, 0.03f, 0.2f, 0.07f};
            float vol = currentMusic.padLevel * 0.26f * musicIntensity * silenceGate;
            playVoice(v, freq, (float)(beatLen * 0.7f), 3, e, vol * (1.0f - harmonicFatigue * 0.4f));
        }
    }

    civilHarmonicPhase += dt * (0.08 + currentMusic.harmonicDrift * 0.15
                               + reactive.institutionalTension * 0.1);

    if (currentMusic.bassLevel > 0.01f) {
        musicArpPhase += currentMusic.rootFreq * dt * wobble;
        if (musicArpPhase > 1000.0) musicArpPhase -= 1000.0;
        float bass = synthTriangle(musicArpPhase);
        float gate = 1.0f;
        if (currentMusic.bassPattern > 0.5f) {
            float beatPos = (float)(musicBeatPhase / beatLen);
            gate = (beatPos < 0.25f) ? 1.0f : 0.12f;
            if (currentMusic.tensionLevel > 0.25f) {
                float tb = fmodf((float)(globalClock * musicBPM / 60.0), 1.0f);
                gate *= (tb < 0.12f || tb > 0.88f) ? 1.0f : 0.55f;
            }
        }
        float tensionMod = 1.0f + reactive.institutionalTension * 0.15f
                         * (float)sin(civilHarmonicPhase * 4.0 * M_PI);
        mus += bass * currentMusic.bassLevel * gate * musicIntensity * tensionMod;
    }

    if (currentMusic.padLevel > 0.01f) {
        float drift1 = 1.0f + currentMusic.harmonicDrift * 0.008f
                     * (float)sin(civilHarmonicPhase * 2.0 * M_PI);
        float drift2 = 1.0f + currentMusic.harmonicDrift * 0.006f
                     * (float)cos(civilHarmonicPhase * 3.0 * M_PI);
        padPhase1 += currentMusic.rootFreq * drift1 * dt;
        padPhase2 += currentMusic.fifthFreq * drift2 * dt;
        padPhase3 += currentMusic.rootFreq * 1.5f * dt * wobble;
        if (padPhase1 > 1000.0) padPhase1 -= 1000.0;
        if (padPhase2 > 1000.0) padPhase2 -= 1000.0;
        if (padPhase3 > 1000.0) padPhase3 -= 1000.0;

        float pad = synthSine(padPhase1) * 0.44f
                  + synthSine(padPhase2) * 0.36f
                  + synthTriangle(padPhase3) * 0.12f * currentMusic.melancholy;
        float padGate = (currentMusic.arpEnabled > 0.5f) ? 0.55f : 1.0f;
        float decay = 1.0f - harmonicFatigue * 0.35f;
        mus += pad * currentMusic.padLevel * 0.13f * musicIntensity * padGate * silenceGate * decay;
    }

    // Forgotten harmonics — incomplete synchronization tones
    if (archForgotten > 0.02f) {
        float forgot = synthSine(globalClock * (310.0 + archForgotten * 80.0)) * 0.4f
                     + synthTriangle(globalClock * 155.0) * 0.2f;
        mus += forgot * archForgotten * 0.04f * silenceGate;
    }

    // Abandoned doctrine pulse — fading alignment resonance
    if (archDoctrine > 0.03f) {
        float doctrine = synthSine(globalClock * 523.0) * (float)sin(globalClock * 0.8 * M_PI);
        mus += doctrine * archDoctrine * 0.035f * silenceGate;
    }

    // Awakening harmonic echo — returns distorted across later scenes
    if (interpAwakeningEcho > 0.02f) {
        float echoPhase = globalClock * (880.0 + interpAwakeningEcho * 120.0);
        float echo = synthSine(echoPhase) * 0.5f
                   + synthSine(echoPhase * 1.01 + interpClimateDensity) * 0.3f;
        mus += echo * interpAwakeningEcho * 0.06f * silenceGate;
    }

    return mus;
}

void AudioEngine::render(float* samples, int frameCount) {
    for (int i = 0; i < frameCount; i++) {
        double dt = 1.0 / SAMPLE_RATE;
        float sample = 0.0f;

        // Layer 1 — Electrical Life (never fully silent)
        sample += renderElectricalLife(dt) * ambientVolume * duckLevel;

        // Layer 4 — Civilizational Harmonics (emotional inevitability)
        sample += renderCivilizationalHarmonics(dt) * musicVolume * duckLevel * civilHarmonicGate;

        // Layer 2 — Machine Language (voices: pings, chirps, routing)
        {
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

                float wobble = memoryWobble();
                float freq = (float)(vs.freq + vs.pitchSweepRate * vs.elapsed) * wobble;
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
            sample += voiceSum * sfxVolume * duckLevel * machineLanguageGate * preImpactGate;
        }

        sample = applyHandheldSpeaker(sample);
        sample *= masterVolume * silenceGate;
        if (muted) sample = 0.0f;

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

    SetAudioStreamBufferSizeDefault(BUFFER_SAMPLES);
    stream = LoadAudioStream(SAMPLE_RATE, 32, 2);

    generateAllSFX();

    currentAmbient = {0.03f, 0.04f, 1.0f, 0.02f, 60.0f, 600.0f, 500.0f,
                      0.02f, 1.0f, 0.02f, 0.03f, 0.03f, 0.02f, 0.03f, 0.02f};
    targetAmbient = currentAmbient;

    buffer.resize(BUFFER_SAMPLES * 2, 0.0f);
    scheduleSilenceDrop(0);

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
    float progress = director.progress();

    if (scene != currentScene) {
        onSceneEnter(scene);
    }

    updateReactiveState(scene, progress);
    updatePreImpactSilence(scene, progress, dt);
    updateSilenceDesign(scene, dt);
    triggerMicroFeedback(scene, progress, dt);

    if (archOnceMotif > 0.2f) {
        int v = allocateVoice();
        Envelope e = {0.002f, 0.08f, 0.1f, 0.12f};
        playVoice(v, 280.0f + archOnceMotif * 180.0f, 0.2f, 3, e, 0.04f * archOnceMotif);
        director.archaeology.consumeOnceMotif();
    }

    // Scene event threshold crossing
    if (scene != lastEventScene) {
        lastEventProgress = -1.0f;
        lastEventScene = scene;
    }
    if (lastEventProgress >= 0.0f) {
        float step = 0.015f;
        for (float p = lastEventProgress; p <= progress; p += step) {
            triggerSceneEvent(scene, p);
        }
    }
    lastEventProgress = progress;

    targetIntensity = intensityForScene(scene, progress);
    globalIntensity += (targetIntensity - globalIntensity) * dt * 2.5f;

    // Interpolate ambient toward scene profile, modulated by reactive density
    float lerpRate = dt * 1.8f;
    float densityMod = 1.0f + reactive.chatterDensity * 0.3f + reactive.computePressure * 0.2f;
    currentAmbient.humLevel         += (targetAmbient.humLevel         - currentAmbient.humLevel)         * lerpRate;
    currentAmbient.noiseLevel       += (targetAmbient.noiseLevel       - currentAmbient.noiseLevel)       * lerpRate * densityMod;
    currentAmbient.pulseRate        += (targetAmbient.pulseRate        - currentAmbient.pulseRate)        * lerpRate * densityMod;
    currentAmbient.buzzLevel        += (targetAmbient.buzzLevel        - currentAmbient.buzzLevel)        * lerpRate;
    currentAmbient.fanLevel         += (targetAmbient.fanLevel         - currentAmbient.fanLevel)         * lerpRate;
    currentAmbient.chatterRate      += (targetAmbient.chatterRate      - currentAmbient.chatterRate)      * lerpRate * densityMod;
    currentAmbient.driftAmount      += (targetAmbient.driftAmount      - currentAmbient.driftAmount)      * lerpRate;
    currentAmbient.staticPressure   += (targetAmbient.staticPressure   - currentAmbient.staticPressure)   * lerpRate;
    currentAmbient.vibrationLevel   += (targetAmbient.vibrationLevel   - currentAmbient.vibrationLevel)   * lerpRate;
    currentAmbient.noiseCutoff      += (targetAmbient.noiseCutoff      - currentAmbient.noiseCutoff)      * lerpRate;
    currentAmbient.transformerLevel += (targetAmbient.transformerLevel - currentAmbient.transformerLevel) * lerpRate;
    currentAmbient.hissLevel        += (targetAmbient.hissLevel        - currentAmbient.hissLevel)        * lerpRate;
    currentAmbient.fatigueRate      += (targetAmbient.fatigueRate      - currentAmbient.fatigueRate)      * lerpRate;

    // Music interpolation
    double targetBPM = targetMusic.baseBPM
                     + reactive.alertDensity * 18.0
                     + reactive.capitalFlow * 22.0
                     + reactive.institutionalTension * 8.0
                     + reactive.startupProliferation * 12.0;
    targetBPM = std::min(targetBPM, 175.0);
    musicBPM += (targetBPM - musicBPM) * dt * 2.5;
    currentMusic.padLevel       += (targetMusic.padLevel       - currentMusic.padLevel)       * lerpRate;
    currentMusic.bassLevel      += (targetMusic.bassLevel      - currentMusic.bassLevel)      * lerpRate;
    currentMusic.arpEnabled     += (targetMusic.arpEnabled     - currentMusic.arpEnabled)     * lerpRate;
    currentMusic.tensionLevel   += (targetMusic.tensionLevel   - currentMusic.tensionLevel)   * lerpRate;
    currentMusic.silenceBias     += (targetMusic.silenceBias     - currentMusic.silenceBias)     * lerpRate;
    currentMusic.harmonicDrift  += (targetMusic.harmonicDrift  - currentMusic.harmonicDrift)  * lerpRate;
    currentMusic.melancholy     += (targetMusic.melancholy     - currentMusic.melancholy)     * lerpRate;
    musicIntensity += (globalIntensity - musicIntensity) * dt * 3.5f;

    // Ducking
    duckLevel += (duckTarget - duckLevel) * dt * 12.0f;
    duckTarget = 1.0f;

    // Beat-driven institutional ticks
    static int lastBeat = -1;
    int nowBeat = beat.beat();
    if (nowBeat != lastBeat) {
        lastBeat = nowBeat;
        if (globalIntensity > 0.15f && globalClock - lastUITickTime > 0.05) {
            float tickVol = 0.12f + globalIntensity * 0.12f;
            SFX tickSound = (scene == 0 || scene == 8) ? SFX::UI_ALERT : SFX::UI_TICK;
            playSFX(tickSound, tickVol, 0.95f + globalIntensity * 0.1f);
            lastUITickTime = globalClock;
            duckTarget = 0.85f;
        }
        if (reactive.nodeDensity > 0.3f && (rand() % 3) == 0) {
            playSFX(SFX::UI_PACKET_PING, 0.1f + reactive.nodeDensity * 0.1f);
        }
    }

    // Scene transition audio
    if (director.transitioning) {
        duckTarget = 0.35f;
        if (!transitionSweepPlayed) {
            playSFX(SFX::TRANSITION_SWEEP, 0.48f);
            transitionSweepPlayed = true;
        }
        if (!transitionConfirmPlayed
            && director.transTimer > director.transDuration * 0.65f) {
            playSFX(SFX::TRANSITION_CONFIRM, 0.38f);
            transitionConfirmPlayed = true;
        }
    } else {
        transitionSweepPlayed = false;
        transitionConfirmPlayed = false;
    }

    if (IsAudioStreamProcessed(stream)) {
        render(buffer.data(), BUFFER_SAMPLES);
        UpdateAudioStream(stream, buffer.data(), BUFFER_SAMPLES);
    }
}

void AudioEngine::onSceneEnter(int sceneIndex) {
    int prevScene = currentScene;
    currentScene = sceneIndex;

    targetAmbient = ambientForScene(sceneIndex);
    targetMusic = musicForScene(sceneIndex);

    currentArpNote = 0;
    musicBeatPhase = 0.0;
    sacredMomentFired = false;
    thresholdCrossed = false;
    harmonicFatigue *= 0.6f;
    scheduleSilenceDrop(sceneIndex);

    if (prevScene >= 0) {
        playSFX(SFX::TRANSITION_CONFIRM, 0.26f, 0.94f);
        duckTarget = 0.35f;
        civilHarmonicGate = 0.4f;
    }
}

void AudioEngine::onSceneExit(int sceneIndex) {
    duckTarget = 0.25f;
    silenceGate = 0.3f;
}
