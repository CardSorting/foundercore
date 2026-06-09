# Architecture

Foundercore is a single-process raylib application with a layered module design. All visual output is drawn into an internal **160×160** render texture, then upscaled to the window with point filtering so pixels stay sharp.

## High-level flow

```mermaid
flowchart TD
    main[main.cpp] --> App
    App --> handleInput[handleInput]
    App --> update[update]
    App --> render[render loop]
    render --> canvasBegin[PixelCanvas.begin]
    canvasBegin --> directorDraw[SceneDirector.draw]
    directorDraw --> canvasEnd[PixelCanvas.end]
    canvasEnd --> drawToScreen[PixelCanvas.drawToScreen]
    drawToScreen --> exportCheck{Space pressed?}
    exportCheck -->|yes| exportPNG[export/frame_NNNN.png]
```

Each frame:

1. **Input** — keyboard shortcuts for navigation and export (`App::handleInput`)
2. **Update** — beat clock and active scene logic (`BeatTimeline::advance`, `SceneDirector::update`)
3. **Draw** — scene content rendered into the off-screen texture (`PixelCanvas` + `SceneDirector::draw`)
4. **Present** — texture scaled to the 512×512 window (`PixelCanvas::drawToScreen`)
5. **Export** (optional) — current frame saved as 1024×1024 PNG

## Module layers

Source files use inline layer tags in comments:

| Layer | Modules | Responsibility |
|-------|---------|----------------|
| **CORE** | `App`, `SceneDirector`, `PixelCanvas`, `TextBox`, `TimelineBar`, `NodeSprite`, `PacketFlow` | Application loop, scene orchestration, composable scene elements |
| **PLUMBING** | `Palette`, `BeatTimeline`, `SpriteRenderer` | Shared utilities: colors, timing, low-level drawing |
| **INFRASTRUCTURE** | `FrameExporter` | PNG capture and batch export helpers |

## Core components

### App (`App.cpp` / `App.h`)

The composition root. Its constructor:

- Opens a 512×512 window titled **"Foundercore — AI Race Pilot"**
- Registers all 10 scenes with lambdas for `update` and `draw`
- Wires shared state (`beat`, `timeline`, `packets`, `nodes`) into scene callbacks

The main loop runs at 60 FPS (`SetTargetFPS(60)`).

### PixelCanvas

- Internal render target: **160×160** (`RenderTexture2D`)
- Preview scale: **3×** → 480×480, centered in the 512×512 window
- Texture filter: `TEXTURE_FILTER_POINT` (no blur)
- Export: nearest-neighbor resize to **1024×1024** via `exportPNG()`

All `SpriteRenderer` and `TextBox` calls draw in **canvas coordinates** (0–159 on each axis).

### SceneDirector

Manages an ordered list of `Scene` structs:

```cpp
struct Scene {
    std::string headline;
    Palette palette;
    std::function<void(float t, float dt)> update;
    std::function<void(float t)> draw;
    float duration = 6.0f;
};
```

- `timer` tracks elapsed time within the current scene
- `progress()` returns `timer / duration` (0..1)
- When progress exceeds 1.0 and the scene is not last, `App::update` calls `next()`
- Transitions alternate: wipe right → wipe left → wipe down → flash (0.4s each)

Scene content is drawn with `ClearBackground(pal.bg())` then the scene's `draw(timer)` lambda.

### BeatTimeline

Global animation clock shared across scenes:

- Default **120 BPM**
- Helpers: `pulse()`, `sine()`, `saw()`, `easeInOut()`, `onBeat()`
- Advanced each frame in `App::update` via `beat.advance(dt)`

Use `beat` for rhythmic pulsing; use scene `timer` (`t` in draw lambdas) for scene-local sequencing.

### Palette

GBC-inspired 4–8 color sets per scene. Accessors: `bg()`, `fg()`, `accent()`, `dim()`, `alt()`.

Static factories map to narrative beats: `panic()`, `rewind()`, `giants()`, `openai()`, `mission()`, `compute()`, `microsoft()`, `chatgpt()`, `pivot()`, `racemap()`.

### SpriteRenderer

Stateless pixel primitives — rectangles, lines, circles, towers, chips, diamonds, grids. All coordinates are integer pixel positions on the 160×160 canvas.

### TextBox

Custom **3×5** bitmap font (`charW=4`, `charH=6`). No raylib font textures — entirely pixel-drawn.

- `headline()` — top banner, centered
- `caption()` — bottom metadata line
- `centerLabel()` / `drawString()` — arbitrary placement

### TimelineBar

Used in Scene 2 (Rewind). Horizontal event markers with optional scroll. Events have `label`, `year`, and `position` (0..1).

### PacketFlow

Animated dots traveling along line segments `(x1,y1) → (x2,y2)`. Used for capital flows, network traffic, and pipeline visuals. Scenes call `packets.clear()` then `packets.add(...)` when registering; `updateAll` / `drawAll` run inside scene callbacks.

### NodeSprite

Pulsing labeled nodes with layout helpers (`grid`, `ring`, `orbit`). Scene 9 and 10 use nodes for startup and competitor maps.

### FrameExporter

Alternative export path (not wired in the main loop today). `App` exports directly through `PixelCanvas::exportPNG`. `FrameExporter::capture` offers the same 1024×1024 upscale with configurable `outputDir` and filename prefix.

## Scene state and shared objects

Several modules are **member fields on `App`** and reused across scenes:

| Field | Used in scenes | Notes |
|-------|----------------|-------|
| `timeline` | 2 | Rebuilt in Scene 2 constructor block |
| `packets` | 7, 8, 9, 10 | Cleared and repopulated per scene setup |
| `nodes` | 9, 10 | Cleared each draw in scenes 9–10 |
| `beat` | All | Global rhythm |

When adding a scene that uses `packets` or `nodes`, follow the existing pattern: configure in the scene registration block, update/draw inside lambdas.

## Coordinate system

- Origin: top-left of the 160×160 canvas
- Y increases downward
- `PixelCanvas::drawToScreen` flips the texture Y axis for correct OpenGL orientation (`src.height` is negative in `DrawTexturePro`)

## Build and platform notes

`CMakeLists.txt` links raylib and, on Apple platforms, additionally links CoreFoundation, IOKit, Cocoa, and OpenGL — required by raylib on macOS.

No asset files are loaded at runtime; everything is procedural pixel art.
