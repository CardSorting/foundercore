# Foundercore Engine — Sound Design Direction
## World-Class Audio System for a Haunted Handheld Console

> "Make the machine sound like it remembers the birth of the AI era."

---

## 1. CORE AUDIO PHILOSOPHY

The audio system is a tiny machine remembering the birth of the AI era.

Every sound implies:
- Systems activating
- Infrastructure awakening
- Institutional pressure
- Signal propagation
- Technological acceleration
- Machine intelligence emerging

The soundtrack is **small in scale, massive in implication**.

This is NOT generic chiptune. This is institutional handheld audio — the sound of
a lost Game Boy cartridge documenting the emergence of artificial intelligence.

---

## 2. TONE PILLARS

| Pillar | Description | Anti-Pattern |
|--------|-------------|--------------|
| Historical | Sounds carry the weight of real events | Meme retro, nostalgia bait |
| Technological | Every sound implies a machine or system | Organic, natural sounds |
| Procedural | Audio feels generated, not composed | Static loops, pre-recorded music |
| Mysterious | Listeners lean in, searching for meaning | Over-explained, on-the-nose SFX |
| Compressed | Dense information in tiny sonic packages | Cinematic excess, huge reverbs |
| Emotionally Intelligent | Sound matches narrative stakes | Constant intensity, no dynamics |

---

## 3. PRIMARY SOUND REFERENCES

### 3.1 Hardware References
- **Game Boy Color startup** — The two-note chime: pure, digital, hopeful yet eerie
- **Nintendo DS sleep mode** — Low pulsing LED hum
- **Palm Pilot stylus tap** — Micro-mechanical click with digital decay
- **TI-83 calculator** — Beep register on keypress

### 3.2 Institutional References
- **Bloomberg Terminal alert** — Short, punchy, information-dense
- **ATM receipt printer** — Paper feed motor + confirmation beep
- **Server room ambient** — White noise layered with fan harmonics
- **Stock exchange floor** — Distant chatter compressed to data-like texture

### 3.3 Media References
- **Arcade attract mode** — Looping demo audio, slightly degraded
- **CRT monitor power-on** — Flyback transformer whine + degauss thump
- **VHS tracking adjustment** — Horizontal sync drift
- **Dial-up modem negotiation** — Protocol handshake (selective moments only)

### 3.4 Emotional References
- **Jon Hopkins — "Immunity"** — Biological meets digital
- **Disasterpeace — "It Follows" OST** — Dread in simple intervals
- **Ben Salisbury & Geoff Barrow — "Annihilation" OST** — Alien intelligence
- **William Basinski — "The Disintegration Loops"** — Memory decay

---

## 4. SOUND PALETTE — THE EVOLVED GAME BOY

### 4.1 Waveform Vocabulary

The engine uses a constrained waveform palette, processed with modern restraint:

```
┌─────────────────────────────────────────────────────────┐
│  WAVEFORM           │  USE CASE           │  CHARACTER  │
├─────────────────────────────────────────────────────────┤
│  Pulse 50%           │  UI clicks, alerts  │  Crisp, dry │
│  Pulse 25%           │  Melodic elements   │  Hollow     │
│  Pulse 12.5%         │  Thin accents       │  Nasal      │
│  Triangle            │  Bass, sub tones    │  Round, soft│
│  Sawtooth (filtered) │  Industrial hum     │  Gritty     │
│  Noise (white/pink)  │  Static, impacts    │  Textural   │
│  Sine                │  Pads, harmonics    │  Pure       │
│  FM bell             │  Node blooms, pings │  Crystalline│
│  PCM grain           │  Tiny samples       │  Archaeological │
└─────────────────────────────────────────────────────────┘
```

### 4.2 Bit Depth & Sample Rate Aesthetic

- **Internal synthesis**: 32-bit float at 44100 Hz (clean generation)
- **Aesthetic processing**: Bit-crushed to ~8-bit equivalent on specific layers
- **Sample rate reduction**: Selective downsampling to 11025-22050 Hz range
  for UI and ambient layers (preserves the GBC character)
- **Master output**: Full quality — the "GBC" feeling comes from synthesis
  choices, not from degrading the master bus

### 4.3 Processing Chain

```
Raw Waveform
    │
    ▼
[Bit-crush] ──── optional, per-voice
    │
    ▼
[Sample Rate Reduction] ──── optional, per-voice
    │
    ▼
[Simple Envelope: ADSR] ──── always applied
    │
    ▼
[Voice Mixer: 4 channels + Ambient]
    │
    ▼
[Master Bus]
    ├─→ [Low-shelf +2dB @ 200Hz] ── warmth
    ├─→ [High-shelf -3dB @ 8kHz] ── tame harshness
    └─→ [Limiter: -1dB ceiling] ── prevent clipping
```

---

## 5. AUDIO LAYER ARCHITECTURE

### 5.1 Layer 1: AMBIENT SYSTEM (Continuous)

**Purpose**: Creates technological atmosphere. Never fully stops.

**Behavior**: Continuous low-level audio bed that shifts subtly between scenes.

**Sound Sources**:

| Sound | Technique | Level |
|-------|-----------|-------|
| CRT hum | 15.7kHz sine, -40dB, amplitude-modulated at 0.1Hz | Background |
| Signal drift | Filtered noise, slow LFO on cutoff | Background |
| Electrical buzz | 60Hz + harmonics, triangle wave stack | Background |
| Distant server fans | Pink noise, bandpass 200-800Hz | Background |
| Faint data pulses | Square wave blips at irregular intervals | Foreground accent |
| Terminal static | White noise bursts, 50-100ms, random timing | Sparse accent |

**Scene-Specific Ambient Profiles**:

```
Scene 1 (Panic):     Heavy static, fast pulses, rising buzz
Scene 2 (Rewind):    Reverse noise sweeps, decaying CRT hum
Scene 3 (Giants):    Deep institutional hum, sparse beeps
Scene 4 (OpenAI):    Clean signal, gentle data flow
Scene 5 (Mission):   Calm electrical hum, harmonic overtones
Scene 6 (Compute):   Industrial drone, fan noise, electrical load
Scene 7 (Microsoft): Massive low hum, synchronized pulses
Scene 8 (ChatGPT):   Terminal wake-up, typing ambient, signal bloom
Scene 9 (Pivot):     Alert density increase, overlapping signals
Scene 10 (Race Map): Strategic drone, stabilized network hum
```

### 5.2 Layer 2: UI SYSTEM (Event-Driven)

**Purpose**: Responsive interaction feedback. Mechanical, precise, tiny, satisfying.

**Sound Catalog**:

```
┌────────────────────────────────────────────────────────────────┐
│  EVENT              │  SYNTHESIS              │  DURATION      │
├────────────────────────────────────────────────────────────────┤
│  Cursor tick        │  Pulse 50%, 1200Hz,     │  8ms           │
│                     │  sharp attack, no sustain│                │
├────────────────────────────────────────────────────────────────┤
│  Timeline snap      │  Triangle 800→400Hz     │  25ms          │
│                     │  pitch sweep down        │                │
├────────────────────────────────────────────────────────────────┤
│  Node activation    │  FM bell, 440Hz carrier │  120ms         │
│                     │  880Hz modulator, fast   │                │
│                     │  exponential decay       │                │
├────────────────────────────────────────────────────────────────┤
│  Packet blip        │  Pulse 25%, 600Hz,      │  15ms          │
│                     │  slight pitch randomize  │                │
├────────────────────────────────────────────────────────────────┤
│  Alert ping         │  Square 1000Hz +        │  80ms          │
│                     │  1500Hz, 50ms gap        │                │
├────────────────────────────────────────────────────────────────┤
│  Label reveal       │  Noise burst → sinedecay│  40ms          │
│                     │  high-to-low sweep       │                │
├────────────────────────────────────────────────────────────────┤
│  Scene transition   │  Reverse sweep +        │  200ms         │
│                     │  forward confirmation    │                │
├────────────────────────────────────────────────────────────────┤
│  Counter increment  │  Pulse 50%, step up     │  10ms          │
│                     │  +100Hz per tick         │                │
└────────────────────────────────────────────────────────────────┘
```

**Design Rules**:
- Maximum 3 simultaneous UI sounds
- 50ms minimum gap between same-type sounds
- Volume ducks ambient by -3dB during rapid UI sequences
- All UI sounds must be mono-compatible and phone-speaker readable

### 5.3 Layer 3: HISTORICAL EVENT (Scene-Specific Impact)

**Purpose**: Narrative emotional weight. These are the "big moments."

**Per-Scene Event Sounds**:

#### Scene 1 — ONE CHATBOT CHANGED TECH (Panic Hook)
```
TIMING:     0.0s → 4.5s (builds throughout)
SOURCES:
  - Alert pulse:        Square wave, 800Hz, 200ms on/off, accelerando
  - Packet chatter:     Randomized blips, 400-900Hz, 10ms, 3-8 per second
  - Startup node pops:  FM bell variants, staggered timing
  - System tick accel:  Triangle clicks, tempo maps 60→180 BPM
  - Sub tension:        Triangle 55Hz, slow volume swell
EMOTION:    The system is destabilizing.
MOTION:     All elements accelerate. Density increases. Sub grows.
```

#### Scene 2 — REWIND: 2015 (Temporal Reversal)
```
TIMING:     0.0s → 4.5s
SOURCES:
  - Tape rewind:        Noise burst, pitch sweeping 2000→200Hz,
                        amplitude-modulated at increasing rate
  - Timeline scrub:     Rapid triangle clicks, reverse envelope
  - CRT rollback:       15.7kHz → 10kHz downward sweep, 500ms
  - Reverse packet:     Backwards blip envelopes, randomized pitch
EMOTION:    History reversing itself.
MOTION:     Everything moves backward. Rewind texture dominates first 2s,
            then fades into forward timeline confirmation tones.
```

#### Scene 3 — AI LIVED INSIDE GIANTS (Institutional Quiet)
```
TIMING:     0.0s → 5.5s
SOURCES:
  - Low institutional hum:  Sawtooth, filtered 80-200Hz, slow modulation
  - Isolated beeps:         Sine 1200Hz, 30ms, random 2-5s intervals
  - Infrastructure amb:     Pink noise, heavy bandpass, very low level
  - Terminal clicks:        Sparse pulse clicks, 3-8s gaps
EMOTION:    Quiet centralized power.
MOTION:     Extremely calm. Sounds feel isolated and intentional.
            The silence between sounds carries meaning.
```

#### Scene 4 — OPENAI FORMS (Emergence)
```
TIMING:     0.5s → 4.0s (delayed start for dramatic entrance)
SOURCES:
  - Node bloom:         FM bell, rich harmonics (440+660+880Hz),
                        300ms attack, 500ms decay
  - Constellation pings:Sine tones at musical intervals (P5, M3),
                        staggered 100ms apart, forming a chord
  - Hopeful pulse:      Triangle wave, C-E-G arpeggio, 200ms per note
  - Modem chirps:       High FM sweeps, 2000→4000Hz, 30ms each
EMOTION:    A new institution appears. Hope tinged with uncertainty.
MOTION:     Single node sound → expanding harmonic field.
            Starts small, radiates outward in stereo.
```

#### Scene 5 — BUILD AGI SAFELY (Idealism)
```
TIMING:     Throughout scene
SOURCES:
  - Restrained melody:  Sine wave, simple 4-note motif,
                        whole notes, diatonic
  - Procedural pulses:  Triangle wave, regular 1Hz tick
  - Digital harmonics:  Sine overtones, slowly evolving,
                        inharmonic ratios converging to harmonic
EMOTION:    Idealism. Calm conviction.
MOTION:     The most "musical" scene. Melody is simple and memorable.
            Harmonics slowly align, implying coherence emerging from chaos.
```

#### Scene 6 — COMPUTE WINS (Infrastructure Gravity)
```
TIMING:     Throughout, building
SOURCES:
  - Industrial bass:    Triangle 55Hz, rhythmic pulse, synced to BPM
  - Server rack rhythm: Square wave bursts, 200Hz, mechanical timing
  - Cooling fan texture:Filtered noise, resonant peak at 400Hz
  - Electrical surge:   Sawtooth swell, 100→300Hz, 2s duration
EMOTION:    Infrastructure gravity. Weight and inevitability.
MOTION:     Rhythmic elements intensify. Bass grows.
            Fan noise becomes more prominent. Physical pressure.
```

#### Scene 7 — MICROSOFT ENTERS (Scale Change)
```
TIMING:     1.0s trigger point
SOURCES:
  - Pipeline activation:Low sweep 80→200Hz, 500ms, then sustained drone
  - Cloud-tone swell:   Sine chord (root + 5th + octave), 1s attack
  - Mechanical locks:   Series of 4 pulse clicks, 50ms apart,
                        descending pitch (1200→600Hz)
EMOTION:    The scale changes. Something massive connects.
MOTION:     Sudden shift in density. Low-end increases dramatically.
            The "lock" sounds provide satisfying mechanical confirmation.
```

#### Scene 8 — CHATGPT LAUNCHES (Public Discovery)
```
TIMING:     Staged: 0s→1s→3s→4.5s
SOURCES:
  - Terminal wake-up:   CRT power-on simulation (flyback + degauss), 300ms
  - Typing rhythm:      Pulse clicks, variable timing simulating keystrokes
  - Token burst:        Sparkle of high sines (2000-5000Hz), 100ms cascade
  - Adoption shockwave: Sub bass hit (40Hz triangle) + expanding FM bell
  - User signal chatter:Dense randomized blips, rising in density
EMOTION:    The public discovers the machine. Cascading realization.
MOTION:     Single terminal → typing → burst → shockwave → flood.
            The most dynamic scene. Quiet opening to massive signal density.
```

#### Scene 9 — EVERYONE PIVOTS (Ecosystem Acceleration)
```
TIMING:     Continuous build
SOURCES:
  - Alert storms:       Multiple overlapping alert pings,
                        different pitches, creating chaos
  - Rapid node spawning:Dense FM bells, 50ms staggered, rising pitch
  - Investor pulses:    Low square wave rhythm, accelerating
  - Machine chatter:    Dense randomized blips, stereo spread
  - Tempo escalation:   BPM rises from 120 to 200 over scene
EMOTION:    Ecosystem-wide acceleration. Controlled panic.
MOTION:     Everything speeds up. More voices. More alerts.
            The most chaotic moment, but never incoherent.
```

#### Scene 10 — THE AI RACE BEGINS (New Equilibrium)
```
TIMING:     Throughout, settling
SOURCES:
  - Strategic drone:    Low sine 55Hz + 82.5Hz (perfect 5th),
                        very slow volume pulse
  - Institutional pulse:Triangle rhythm, 80 BPM, steady and authoritative
  - Connected signals:  Individual sine tones at network node pitches,
                        forming a stable chord
  - Machine heartbeat:  Sub-bass pulse, 1Hz, the "alive" indicator
EMOTION:    A new era stabilizes. Tension remains but is structured.
MOTION:     Chaos of Scene 9 resolves into order.
            The heartbeat persists — the machine is alive.
```

### 5.4 Layer 4: MUSICAL PRESSURE (Emotional Scoring)

**Purpose**: Low-resolution emotional scoring. Supports history, never overpowers it.

**Musical Language**:
- **Key**: D minor (historical weight) with mode shifts per scene
- **Tempo**: 80-120 BPM base, dynamic per scene
- **Harmony**: Simple triads, modal interchange, occasional dissonance
- **Rhythm**: Sparse, machine-like, quantized

**Scene Musical Profiles**:

```
Scene 1 (Panic):     Dm, 140 BPM feel, diminished intervals,
                     accelerating pulse patterns
Scene 2 (Rewind):    Am → Dm (reverse modulation), ritardando
Scene 3 (Giants):    Dm, 70 BPM, sparse, drone-based,
                     minor 2nd tension clusters
Scene 4 (OpenAI):    F major (relative major), 90 BPM,
                     open fifths, ascending motion
Scene 5 (Mission):   C major, 80 BPM, diatonic, hopeful,
                     plagal cadence (IV-I)
Scene 6 (Compute):   Dm, 110 BPM, heavy downbeats,
                     ostinato bass pattern
Scene 7 (Microsoft): Bb major, 95 BPM, broad intervals,
                     brass-like square wave stabs
Scene 8 (ChatGPT):   Dm → F major, 120 BPM, rising energy,
                     arpeggiated triangle waves
Scene 9 (Pivot):     Dm → atonal clusters → Dm, 150 BPM,
                     polyrhythmic, tension peak
Scene 10 (Race Map): Dm, 85 BPM, resolved but minor,
                     sustained chords, fading
```

**Musical Motifs**:

1. **The OpenAI Motif** — F-A-C (ascending major triad), triangle wave,
   appears in scenes 4, 5, and echoes in 8 and 10. Represents emergence.

2. **The Compute Motif** — D-D-D-F (repeated root + minor 3rd leap),
   square wave, mechanical rhythm. Scenes 6, 7, 9. Represents industrial force.

3. **The Tension Motif** — D-Eb (minor 2nd), pulse wave, appears whenever
   conflict or uncertainty is narratively present.

4. **The Discovery Motif** — C-E-G-C (ascending arpeggio), FM bell timbre,
   Scene 8 primarily. The moment of public contact.

---

## 6. DYNAMIC AUDIO SYSTEM

### 6.1 Intensity Model

The engine tracks a global **Intensity** value (0.0 → 1.0) that drives
all audio layer parameters:

```
Intensity 0.0-0.2: CALM
  - Ambient: thin, minimal
  - Music: drone only, no rhythm
  - UI: sparse, quiet
  - Events: gentle

Intensity 0.2-0.4: EMERGENCE
  - Ambient: moderate density
  - Music: bass enters, simple rhythm
  - UI: responsive, medium density
  - Events: building

Intensity 0.4-0.6: PRESSURE
  - Ambient: full, busy
  - Music: full rhythm, harmony builds
  - UI: active, layered
  - Events: impactful

Intensity 0.6-0.8: RUPTURE
  - Ambient: dense, slightly chaotic
  - Music: tension harmonies, fast rhythm
  - UI: rapid, urgent
  - Events: dramatic

Intensity 0.8-1.0: ACCELERATION
  - Ambient: maximum density, stereo spread
  - Music: peak tension, polyrhythmic
  - UI: storm mode
  - Events: climactic
```

### 6.2 Scene Intensity Curve

```
        Intensity
    1.0 ┤                                          ╱╲
        │                                        ╱    ╲
    0.8 ┤                                      ╱        ╲
        │                                  ╱╲╱            ╲
    0.6 ┤                              ╱╱                    ╲
        │                          ╱╱                          ╲
    0.4 ┤                    ╱╱╱╱                                ╲
        │              ╱╱╱╱                                       ╲
    0.2 ┤        ╱╱╱╱                                               ╲
        │  ╱╱╱╱                                                       ╲
    0.0 ┼──┬────┬────┬────┬────┬────┬────┬────┬────┬────┬──────────────
        S1    S2    S3    S4    S5    S6    S7    S8    S9    S10
       Panic Rewind Giant OpenAI Miss  Comp  MSFT  GPT  Pivot Race
```

### 6.3 Adaptive Layering Rules

**When intensity increases**:
- Percussion density rises: `base_density × (1 + intensity × 2)`
- Machine chatter increases: `spawn_rate × (1 + intensity × 3)`
- Bass tension grows: `bass_volume = 0.3 + intensity × 0.5`
- UI activity accelerates: max repeat interval shrinks
- Harmonic complexity: add voices proportional to intensity

**When intensity decreases**:
- Ambience thins over 2-second fade
- Signals isolate to single voice
- Rhythm slows to half-time
- Space returns (increase reverb tail, decrease density)
- Lower layers drop first, ambient persists

---

## 7. AUDIO MOTION DESIGN

Sound behaves like motion graphics. Every visual animation has an audio correlate.

### 7.1 Visual→Audio Mapping Table

```
┌──────────────────────────────────────────────────────────────────┐
│  VISUAL EVENT              │  AUDIO RESPONSE                     │
├──────────────────────────────────────────────────────────────────┤
│  Node pulse               │  Sine swell, volume follows size     │
│  Packet route             │  Stereo pan follows X position       │
│  Timeline tick            │  Triangle click, pitch = year mapping│
│  Startup bloom            │  FM bell harmonic burst              │
│  Shockwave expand         │  Sub-bass sweep, low-pass opens      │
│  Alert icon pulse         │  Square ping, volume follows scale   │
│  Tower rise               │  Bass note, pitch inverse to height  │
│  Chat message appear      │  Typing click + paper feed          │
│  Counter increment        │  Pulse tick, +100Hz per step         │
│  Connection line draw     │  Sine sweep between endpoint pitches │
│  Scene transition wipe    │  Reverse sweep → confirmation tone   │
│  GPU block stack          │  Percussive thud per block           │
│  Dollar sign flash        │  Cash-register-adjacent bell         │
│  Cursor blink             │  Micro tick every other blink        │
└──────────────────────────────────────────────────────────────────┘
```

### 7.2 Spatial Audio

- **Mono by default**: Phone speaker optimization
- **Stereo for motion**: Packets panning L→R, node bloom spreading
- **Depth via filtering**: "Distant" sounds get low-pass at 4kHz
- **Depth via level**: Background = -20dB, midground = -10dB, foreground = 0dB

---

## 8. MIXING SPECIFICATION

### 8.1 Mix Philosophy

The mix should feel: **tiny but cinematic**.

This is institutional handheld audio — not a movie soundtrack, not a game OST.
Think: the most considered audio design possible within a 160×160 pixel world.

### 8.2 Level Structure

```
Layer            │ Target Level  │ Headroom │ Priority
─────────────────┼──────────────┼──────────┼─────────
Master Limiter   │ -1.0 dBFS    │ 1 dB     │ ──────
Event Impacts    │ -3 dBFS peak │ 3 dB     │ HIGHEST
UI Sounds        │ -6 dBFS peak │ 6 dB     │ HIGH
Musical Pressure │ -10 dBFS RMS │ 10 dB    │ MEDIUM
Ambient System   │ -18 dBFS RMS │ 18 dB    │ LOW
```

### 8.3 Frequency Allocation

```
20-80 Hz:     Sub-bass (compute scene, shockwaves only)
              Use sparingly. Phone speakers won't reproduce this.
              Felt, not heard.

80-250 Hz:    Bass foundation (triangle bass, industrial hum)
              Warm but controlled. The "weight" zone.

250-500 Hz:   Low-mids (institutional hum, body of pads)
              Critical for phone speaker warmth.

500-2kHz:     Mid range (melody, UI clicks, dialogue area)
              Most important zone. Everything must read here.

2-5 kHz:      Upper-mids (alert pings, transient detail)
              Clarity and articulation. Cut before it hurts.

5-10 kHz:     Presence (noise textures, harmonic shimmer)
              Air and detail. Gentle treatment.

10-20 kHz:    Highs (CRT flyback, digital artifacts)
              Atmosphere only. Roll off above 12kHz on master.
```

### 8.4 Phone Speaker Optimization

Design priorities for TikTok/phone playback:

**Must survive**:
- Bandwidth limiting to 300Hz-4kHz (telephone test)
- Mono summing (phase cancellation check)
- 50% volume playback (quiet room test)
- Laptop speaker reproduction

**Techniques**:
- Strong mid-range content (500Hz-2kHz) in every sound
- Transient emphasis: sharp attacks read on any speaker
- Harmonic series: fundamental may be lost, overtones carry pitch
- Compression: 3:1 ratio on master, fast attack for transient preservation
- No critical information below 100Hz

### 8.5 Ducking System

```
When Event plays:    Ambient ducks -6dB, Music ducks -3dB
When UI rapid-fire:  Ambient ducks -3dB
When Transition:     All layers duck -6dB, then swell back in
```

Ducking parameters:
- Attack: 10ms
- Release: 200ms
- Hold: 50ms minimum

---

## 9. TECHNICAL IMPLEMENTATION

### 9.1 Engine Architecture

```
AudioEngine
├── AudioSynth (procedural waveform generation)
│   ├── pulse(frequency, duty, duration)
│   ├── triangle(frequency, duration)
│   ├── sawtooth(frequency, duration)
│   ├── sine(frequency, duration)
│   ├── noise(type, duration)
│   └── fm(carrier, modulator, index, duration)
│
├── AudioVoice (4 polyphonic voices + ambient channel)
│   ├── play(waveform, envelope, effects)
│   ├── stop()
│   └── setVolume/setPitch/setPan()
│
├── SoundBank (pre-generated Sound objects)
│   ├── ui_click, ui_tick, ui_snap...
│   ├── event_bloom, event_shockwave...
│   └── transition_sweep, transition_confirm...
│
├── AmbientLayer (continuous AudioStream)
│   ├── setProfile(sceneAmbientProfile)
│   ├── setDensity(0.0-1.0)
│   └── update(time)
│
├── MusicLayer (procedural music sequencer)
│   ├── setScene(musicProfile)
│   ├── setIntensity(0.0-1.0)
│   └── update(beatTimeline)
│
├── DynamicMixer
│   ├── layerVolumes[4]
│   ├── duckingSystem
│   ├── masterLimiter
│   └── renderToStream(samples)
│
└── SceneAudioController
    ├── onSceneEnter(sceneId)
    ├── onSceneExit(sceneId)
    ├── update(sceneProgress, beatTimeline)
    └── triggerEvent(eventId)
```

### 9.2 Integration Points

```cpp
// In App::update(float dt)
audio.update(dt, director, beat);

// In App constructor, after InitWindow
audio.init();

// In scene construction
s.onEnter = [&]() { audio.onSceneEnter(sceneIndex); };

// In App::run(), before CloseWindow()
audio.shutdown();
```

### 9.3 Buffer Strategy

- **Sample rate**: 44100 Hz
- **Buffer size**: 1024 samples (~23ms latency)
- **Format**: 32-bit float internal, 16-bit output
- **Channels**: Mono (2 channels identical for compatibility)
- **Stream update**: Every frame (16.67ms at 60fps)

---

## 10. REFERENCE LISTENING

Before any sound implementation, listen to these in order:

1. **Game Boy Color boot sound** (YouTube - 2 seconds)
   → Pure digital clarity, two-tone chime, institutional yet warm

2. **"Contact" soundtrack — Alan Silvestri, "The Message"** (film score)
   → How to make simple signals feel cosmic

3. **Nine Inch Nails — "Ghosts I-IV"** (album)
   → Industrial minimalism, machine emotion

4. **Disasterpeace — "Hyper Light Drifter" OST** (game)
   → Pixel art sound design at its most emotional

5. **"Mr. Robot" soundtrack — Mac Quayle** (TV score)
   → Institutional tension, digital paranoia

6. **Bloomberg Terminal ambient recordings** (field recording)
   → The sound of information density

7. **C64 SID chip demos** (demoscene)
   → Maximum expression from minimum hardware

8. **Autechre — "Confield"** (electronic)
   → Procedural, alien, emotionally complex

---

## 11. GLOSSARY

| Term | Definition |
|------|-----------|
| **Bloom** | A sound that starts from a point and expands harmonically |
| **Chatter** | Dense, rapid, randomized micro-sounds |
| **Ducking** | Automatic volume reduction of one layer when another needs priority |
| **Grain** | A tiny fragment of audio, 1-50ms |
| **Motif** | A short musical phrase associated with a concept or entity |
| **Node** | A point in the network that can emit sound |
| **Packet** | A moving data unit with associated audio |
| **Pulse** | A rhythmic repetition of a sound |
| **Shockwave** | An expanding ring of low-frequency energy |
| **Swell** | A gradual increase in volume and harmonic content |

---

## 12. VERSION HISTORY

| Date | Version | Notes |
|------|---------|-------|
| 2026-06-09 | 1.0 | Initial world-class sound design direction |

---

*This document is the authoritative sound design reference for the Foundercore Engine.
All audio implementation must align with these specifications.
The machine must sound like it remembers the birth of the AI era.*
