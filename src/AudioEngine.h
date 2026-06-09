#pragma once
#include "raylib.h"
#include <cmath>
#include <cstdint>
#include <vector>
#include <string>
#include <functional>
#include <array>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Forward declarations
struct SceneDirector;
struct BeatTimeline;

// ─── [LAYER: INFRASTRUCTURE] AudioEngine: procedural GBC-style sound system ──

// ─── Envelope ─────────────────────────────────────────────────────────────────
struct Envelope {
    float attack  = 0.005f;   // seconds
    float decay   = 0.02f;    // seconds
    float sustain = 0.5f;     // 0..1 level
    float release = 0.05f;    // seconds
};

// ─── Voice State ──────────────────────────────────────────────────────────────
struct VoiceState {
    bool active = false;
    double phase = 0.0;
    double freq = 440.0;
    double duty = 0.5;
    float volume = 1.0f;
    float pan = 0.0f;
    Envelope envelope{};
    float envTime = 0.0f;
    float duration = 0.1f;
    float elapsed = 0.0f;
    int waveType = 0;           // 0=pulse,1=tri,2=saw,3=sine,4=noise,5=fm
    double fmModPhase = 0.0;
    double fmModFreq = 880.0;
    double fmIndex = 2.0;
    float pitchSweepRate = 0.0f; // Hz per second (negative = down)
};

// ─── Ambient Profile ──────────────────────────────────────────────────────────
struct AmbientProfile {
    float humLevel     = 0.0f;   // CRT / electrical hum
    float noiseLevel   = 0.0f;   // filtered noise layer
    float pulseRate    = 0.0f;   // faint data pulses per second
    float buzzLevel    = 0.0f;   // 60Hz buzz
    float humFreq      = 60.0f;
    float noiseCutoff  = 800.0f; // bandpass center
    float pulseFreq    = 800.0f;
};

// ─── Scene Music Profile ──────────────────────────────────────────────────────
struct MusicProfile {
    float baseBPM     = 90.0f;
    float rootFreq    = 146.83f; // D3
    float fifthFreq   = 220.0f;  // A3
    float bassPattern = 0.0f;    // 0=drone, 1=rhythmic
    float arpEnabled  = 0.0f;
    float padLevel    = 0.3f;
    float bassLevel   = 0.4f;
    float arpNotes[8] = {1.0f, 1.5f, 2.0f, 1.5f, 1.0f, 1.25f, 1.5f, 2.0f};
    int   arpLength   = 4;
};

// ─── Pre-generated Sound IDs ──────────────────────────────────────────────────
enum class SFX {
    UI_TICK,
    UI_SNAP,
    UI_ALERT,
    UI_BLOP,
    UI_BLIP,
    EVENT_BLOOM,
    EVENT_SHOCKWAVE,
    EVENT_PIPELINE,
    EVENT_LOCK,
    EVENT_SPARKLE,
    TRANSITION_SWEEP,
    TRANSITION_CONFIRM,
    COUNTER_TICK,
    HEARTBEAT,
    SCENE1_PULSE,
    SCENE2_REWIND,
    SCENE3_HUM,
    SCENE4_BLOOM,
    SCENE5_MELODY,
    SCENE6_INDUSTRIAL,
    SCENE7_SWELL,
    SCENE8_WAKEUP,
    SCENE9_ALERT_STORM,
    SCENE10_DRONE,
    COUNT
};

// ─── Main Audio Engine ────────────────────────────────────────────────────────
struct AudioEngine {
    static constexpr int SAMPLE_RATE     = 44100;
    static constexpr int BUFFER_SAMPLES  = 2048;
    static constexpr int VOICE_COUNT     = 8;
    static constexpr int SFX_COUNT       = (int)SFX::COUNT;

    // State
    bool initialized = false;
    bool muted = false;
    float masterVolume = 0.8f;

    // Audio stream for real-time synthesis
    AudioStream stream{};
    std::vector<float> buffer;

    // Voices
    VoiceState voices[VOICE_COUNT];

    // Pre-generated sounds
    Sound sfxBank[SFX_COUNT];

    // Ambient state
    AmbientProfile currentAmbient{};
    AmbientProfile targetAmbient{};
    double ambientPhase = 0.0;
    double ambientNoisePhase = 0.0;
    double ambientBuzzPhase = 0.0;
    double ambientPulseTimer = 0.0;
    float ambientDensity = 0.3f;
    float noiseSample = 0.0f;

    // Music state
    MusicProfile currentMusic{};
    MusicProfile targetMusic{};
    double musicBPM = 90.0;
    double musicBeatPhase = 0.0;
    double musicArpPhase = 0.0;
    float  musicIntensity = 0.3f;
    int    currentArpNote = 0;
    int    currentScene = -1;

    // Dynamic mixer
    float ambientVolume = 0.2f;
    float musicVolume = 0.3f;
    float sfxVolume = 0.7f;
    float duckLevel = 1.0f;
    float duckTarget = 1.0f;

    // Scene intensity tracking
    float globalIntensity = 0.0f;
    float targetIntensity = 0.0f;

    // Methods
    void init();
    void shutdown();
    void update(float dt, SceneDirector& director, BeatTimeline& beat);
    void render(float* samples, int frameCount);

    // Sound playback
    void playSFX(SFX id, float volume = 1.0f, float pitch = 1.0f, float pan = 0.0f);
    void triggerSceneEvent(int sceneIndex, float progress);

    // Voice control
    int  allocateVoice();
    void playVoice(int idx, float freq, float dur, int waveType,
                   const Envelope& env, float volume = 1.0f, float pan = 0.0f);

    // Scene management
    void onSceneEnter(int sceneIndex);
    void onSceneExit(int sceneIndex);

    // Utility
    void toggleMute() { muted = !muted; }
    void setMasterVolume(float v) { masterVolume = v; }

private:
    void generateAllSFX();
    Sound generateSound(const std::vector<float>& samples);

    // Synthesis helpers
    static float synthPulse(double phase, double duty);
    static float synthTriangle(double phase);
    static float synthSawtooth(double phase);
    static float synthSine(double phase);
    static float synthNoise();
    static float synthFM(double carrier, double modulator, double index);
    static float applyEnvelope(float sample, float envTime, const Envelope& env, float dur);

    // Ambient profiles per scene
    static AmbientProfile ambientForScene(int scene);
    static MusicProfile musicForScene(int scene);
    static float intensityForScene(int scene, float progress);
};
