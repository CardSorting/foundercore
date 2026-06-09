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

struct SceneDirector;
struct BeatTimeline;

// ─── Civilizational signal architecture — not music, not game audio ───────────
// A living technological relic reconstructing the AI era from fragmented memory.

struct Envelope {
    float attack  = 0.005f;
    float decay   = 0.02f;
    float sustain = 0.5f;
    float release = 0.05f;
};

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
    int waveType = 0;
    double fmModPhase = 0.0;
    double fmModFreq = 880.0;
    double fmIndex = 2.0;
    float pitchSweepRate = 0.0f;
    float memoryDetune = 0.0f;
};

// Layer 1 — Electrical Life
struct AmbientProfile {
    float humLevel       = 0.0f;
    float noiseLevel     = 0.0f;
    float pulseRate      = 0.0f;
    float buzzLevel      = 0.0f;
    float humFreq        = 60.0f;
    float noiseCutoff    = 800.0f;
    float pulseFreq      = 800.0f;
    float fanLevel       = 0.0f;
    float chatterRate    = 0.0f;
    float driftAmount    = 0.0f;
    float staticPressure = 0.0f;
    float vibrationLevel = 0.0f;
    float transformerLevel = 0.0f;
    float hissLevel      = 0.0f;
    float fatigueRate    = 0.0f;
};

// Layer 4 — Civilizational Harmonics
struct MusicProfile {
    float baseBPM      = 90.0f;
    float rootFreq     = 146.83f;
    float fifthFreq    = 220.0f;
    float bassPattern  = 0.0f;
    float arpEnabled   = 0.0f;
    float padLevel     = 0.3f;
    float bassLevel    = 0.4f;
    float tensionLevel = 0.0f;
    float silenceBias  = 0.0f;
    float harmonicDrift = 0.0f;
    float melancholy   = 0.0f;
    float arpNotes[8]  = {1.0f, 1.5f, 2.0f, 1.5f, 1.0f, 1.25f, 1.5f, 2.0f};
    int   arpLength    = 4;
};

struct ReactiveState {
    float nodeDensity         = 0.0f;
    float computePressure     = 0.0f;
    float capitalFlow         = 0.0f;
    float timelineIntensity   = 0.0f;
    float alertDensity        = 0.0f;
    float chatterDensity      = 0.0f;
    float institutionalTension = 0.0f;
    float startupProliferation = 0.0f;
    float adoptionWave        = 0.0f;
};

enum class SFX {
    UI_TICK,
    UI_SNAP,
    UI_ALERT,
    UI_BLOP,
    UI_BLIP,
    UI_METADATA,
    UI_PACKET_PING,
    UI_LOCK_TICK,
    UI_RELAY,
    EVENT_BLOOM,
    EVENT_SHOCKWAVE,
    EVENT_PIPELINE,
    EVENT_LOCK,
    EVENT_SPARKLE,
    EVENT_SUB_TENSION,
    EVENT_ALERT_LATTICE,
    MODEM_HANDSHAKE,
    CRT_ROLLBACK,
    TYPING_TICK,
    INVESTOR_SWEEP,
    SACRED_CHIME,
    THRESHOLD_CROSS,
    COMPUTE_PULSE,
    ADOPTION_WAVE,
    STRATEGIC_PULSE,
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

struct AudioEngine {
    static constexpr int SAMPLE_RATE    = 44100;
    static constexpr int BUFFER_SAMPLES = 2048;
    static constexpr int VOICE_COUNT    = 16;
    static constexpr int SFX_COUNT      = (int)SFX::COUNT;

    bool initialized = false;
    bool muted = false;
    float masterVolume = 0.76f;

    AudioStream stream{};
    std::vector<float> buffer;

    VoiceState voices[VOICE_COUNT];
    Sound sfxBank[SFX_COUNT];

    AmbientProfile currentAmbient{};
    AmbientProfile targetAmbient{};
    double ambientPhase = 0.0;
    double ambientBuzzPhase = 0.0;
    double ambientFanPhase = 0.0;
    double ambientDriftPhase = 0.0;
    double ambientVibPhase = 0.0;
    double ambientPulseTimer = 0.0;
    double ambientChatterTimer = 0.0;
    double transformerPhase = 0.0;
    double relayTimer = 0.0;
    double memoryWobblePhase = 0.0;
    float noiseSample = 0.0f;
    float pinkNoiseState[3] = {};
    float harmonicFatigue = 0.0f;

    MusicProfile currentMusic{};
    MusicProfile targetMusic{};
    double musicBPM = 90.0;
    double musicBeatPhase = 0.0;
    double musicArpPhase = 0.0;
    double padPhase1 = 0.0;
    double padPhase2 = 0.0;
    double padPhase3 = 0.0;
    double civilHarmonicPhase = 0.0;
    float  musicIntensity = 0.3f;
    int    currentArpNote = 0;
    int    currentScene = -1;

    float ambientVolume = 0.24f;
    float musicVolume = 0.26f;
    float sfxVolume = 0.7f;
    float duckLevel = 1.0f;
    float duckTarget = 1.0f;
    float compressorEnv = 0.0f;
    float midEmphasisState = 0.0f;
    float speakerLpState = 0.0f;
    float speakerResonance = 0.0f;
    float speakerStress = 0.0f;

    ReactiveState reactive{};
    float globalIntensity = 0.0f;
    float targetIntensity = 0.0f;
    double globalClock = 0.0;

    float silenceGate = 1.0f;
    float machineLanguageGate = 1.0f;
    float civilHarmonicGate = 1.0f;
    float electricalLifeGate = 1.0f;
    double silenceTimer = 0.0;
    double nextSilenceDrop = 4.0;
    float preImpactGate = 1.0f;
    float preImpactTarget = 1.0f;
    bool  sacredMomentFired = false;
    bool  thresholdCrossed = false;

    double lastUITickTime = -1.0;
    double lastBlipTime = -1.0;

    float lastEventProgress = -1.0f;
    int lastEventScene = -1;
    bool transitionSweepPlayed = false;
    bool transitionConfirmPlayed = false;

    float historicalWear = 0.0f;
    float chatgptAudioScar = 0.0f;
    float cartridgeCrackle = 0.0f;

    float interpAwakeningEcho = 0.0f;
    float interpForgeInvasion = 0.0f;
    float interpEmpirePulse = 0.0f;
    float interpClimateDensity = 0.0f;

    float archForgotten = 0.0f;
    float archAbandoned = 0.0f;
    float archDoctrine = 0.0f;
    float archInstability = 0.0f;
    float archOnceMotif = 0.0f;

    void init();
    void shutdown();
    void update(float dt, SceneDirector& director, BeatTimeline& beat);
    void render(float* samples, int frameCount);

    void playSFX(SFX id, float volume = 1.0f, float pitch = 1.0f, float pan = 0.0f);
    void triggerSceneEvent(int sceneIndex, float progress);
    void triggerMicroFeedback(int sceneIndex, float progress, float dt);

    int  allocateVoice();
    void playVoice(int idx, float freq, float dur, int waveType,
                   const Envelope& env, float volume = 1.0f, float pan = 0.0f);

    void onSceneEnter(int sceneIndex);
    void onSceneExit(int sceneIndex);

    void toggleMute() { muted = !muted; }
    void setMasterVolume(float v) { masterVolume = v; }
    void setHistoricalWear(float wear, float chatgptScar, float flicker) {
        historicalWear = wear;
        chatgptAudioScar = chatgptScar;
        cartridgeCrackle = flicker;
    }
    void setInterpretation(float awakening, float forge, float empire, float climate) {
        interpAwakeningEcho = awakening;
        interpForgeInvasion = forge;
        interpEmpirePulse = empire;
        interpClimateDensity = climate;
    }
    void setArchaeology(float forgotten, float abandoned, float doctrine,
                        float instability, float onceMotif) {
        archForgotten = forgotten;
        archAbandoned = abandoned;
        archDoctrine = doctrine;
        archInstability = instability;
        archOnceMotif = onceMotif;
    }

private:
    void generateAllSFX();
    Sound generateSound(const std::vector<float>& samples);

    static float synthPulse(double phase, double duty);
    static float synthTriangle(double phase);
    static float synthSawtooth(double phase);
    static float synthSine(double phase);
    static float synthNoise();
    static float synthFM(double carrier, double modulator, double index);
    static float applyEnvelope(float sample, float envTime, const Envelope& env, float dur);

    float applyHandheldSpeaker(float sample);
    float nextPinkNoise();
    float memoryWobble();
    void updateReactiveState(int scene, float progress);
    void updateSilenceDesign(int scene, float dt);
    void updatePreImpactSilence(int scene, float progress, float dt);
    void scheduleSilenceDrop(int scene);
    float renderElectricalLife(double dt);
    float renderCivilizationalHarmonics(double dt);

    static AmbientProfile ambientForScene(int scene);
    static MusicProfile musicForScene(int scene);
    static float intensityForScene(int scene, float progress);
};
