# Foundercore

A pixel-art animated explainer about the AI industry race, built with C++20 and [raylib](https://www.raylib.com/). The app renders at a native **160×160** resolution (Game Boy Color–style), scales it up with nearest-neighbor filtering for a crisp retro look, and plays through **10 scripted scenes** that tell the story from ChatGPT's launch back to 2015 and forward to today's competitive landscape.

## Quick start

### Prerequisites

| Requirement | Version | Notes |
|-------------|---------|-------|
| C++ compiler | C++20 | Clang (Xcode CLI tools) or GCC |
| CMake | 3.16+ | `brew install cmake` on macOS |
| raylib | 5.x | `brew install raylib` on macOS |

### Build and run

```bash
# From the project root
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

./build/foundercore
```

On macOS with Homebrew, CMake should find raylib automatically at `/opt/homebrew/lib/cmake/raylib`. If it does not, set `CMAKE_PREFIX_PATH`:

```bash
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"
```

### Controls

| Key | Action |
|-----|--------|
| `←` / `→` | Previous / next scene |
| `R` | Restart from scene 1 |
| `Space` | Export current frame to `export/frame_NNNN.png` (1024×1024) |
| `Esc` | Quit |

Scenes auto-advance when their duration elapses (~54 seconds for the full loop). After the last scene, playback loops back to the beginning.

## What you'll see

The 10 scenes, in order:

1. **Panic Hook** — ChatGPT moment, alert visuals
2. **Rewind: 2015** — Timeline of early AI milestones
3. **AI Inside Giants** — Big Tech towers with glowing AI cores
4. **OpenAI Forms** — Independent lab emerges
5. **Build AGI Safely** — Mission cards orbiting a center node
6. **Compute Wins** — Rising GPU blocks
7. **Microsoft Enters** — Partnership pipeline and capital flow
8. **ChatGPT Launches** — Terminal UI and user-growth stats
9. **Everyone Pivots** — Startup nodes and VC capital flooding in
10. **The AI Race Begins** — Network map of major players

## Project layout

```
foundercore/
├── CMakeLists.txt      # Build config (raylib + macOS frameworks)
├── README.md           # This file
├── docs/
│   ├── ARCHITECTURE.md # Module layers and render pipeline
│   ├── DEVELOPMENT.md  # Adding scenes, palettes, and exports
│   └── TROUBLESHOOTING.md
├── src/
│   ├── main.cpp        # Entry point
│   ├── App.cpp/.h      # Main loop, scene definitions, input
│   ├── PixelCanvas.*   # 160×160 render texture + scaling
│   ├── SceneDirector.* # Scene sequencing and transitions
│   ├── Palette.*       # Per-scene color palettes
│   ├── BeatTimeline.*  # Animation clock (BPM, easing)
│   ├── SpriteRenderer.*# Pixel shapes and primitives
│   ├── TextBox.*       # 3×5 bitmap font text
│   ├── TimelineBar.*   # Horizontal event timeline
│   ├── NodeSprite.*    # Pulsing network nodes
│   ├── PacketFlow.*    # Animated packets along paths
│   └── FrameExporter.* # PNG export helpers
├── build/              # CMake output (generated)
└── export/             # PNG frames (created on Space press)
```

## Documentation

- [Architecture](docs/ARCHITECTURE.md) — how rendering, scenes, and modules fit together
- [Development guide](docs/DEVELOPMENT.md) — extend scenes, palettes, and export workflows
- [Troubleshooting](docs/TROUBLESHOOTING.md) — common build and runtime issues

## Tech stack

- **Language:** C++20
- **Graphics:** raylib 5.x (OpenGL)
- **Build:** CMake
- **Internal resolution:** 160×160, scaled 3× to 480×480 inside a 512×512 window
- **Export resolution:** 1024×1024 PNG (nearest-neighbor upscale)

## License

No license file is included yet. Add one before distributing binaries or derivatives.
