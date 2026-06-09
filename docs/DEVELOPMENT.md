# Development Guide

This guide covers day-to-day work: building, iterating on scenes, and exporting frames for video production.

## Dev environment setup

### macOS (Homebrew)

```bash
xcode-select --install          # if clang is missing
brew install cmake raylib
```

### Linux

```bash
# Debian/Ubuntu
sudo apt install build-essential cmake libraylib-dev

# Fedora
sudo dnf install cmake raylib-devel
```

If `find_package(raylib)` fails, install raylib from source or set:

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/raylib/install
```

### Debug builds

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Debug builds include symbols (`-g`) for lldb/gdb. Release builds use `-O3`.

### Rebuild after changes

CMake does not need re-running unless you change `CMakeLists.txt`:

```bash
cmake --build build
```

For a clean rebuild:

```bash
rm -rf build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Adding a new scene

Scenes are defined inline in `App::App()` in `src/App.cpp`. Each block follows this pattern:

```cpp
{
    Scene s;
    s.headline = "YOUR HEADLINE";
    s.palette = Palette::panic();   // or a new static factory
    s.duration = 5.0f;            // seconds before auto-advance

    s.update = [&](float t, float dt) {
        // per-frame logic; t = scene elapsed time
        packets.updateAll(dt);
    };

    s.draw = [&](float t) {
        auto& pal = director.active().palette;
        ClearBackground is handled by SceneDirector — just draw content
        TextBox::headline(director.active().headline, 8, pal);
        SpriteRenderer::drawCircle(80, 80, 5, pal.accent());
    };

    // Optional: configure shared systems before addScene
    packets.clear();
    packets.add(10, 80, 150, 80, 0.5f, pal.accent());

    director.addScene(s);
}
```

Insert new blocks before the closing `}` of `App::App()`. Scene order is registration order.

### Scene timing

- `t` in `draw` / `update` is **seconds since the scene started** (resets on transition)
- `duration` controls auto-advance; `App::update` calls `director.next()` when `progress() > 1.0`
- Manual skip: `→` triggers `director.next()` with a transition animation

### Transitions

Handled automatically by `SceneDirector::next()`. To force an instant jump (e.g. for debugging), set `director.current` and `director.timer = 0` as `handleInput` does for `←` and `R`.

## Adding a palette

1. Add a static factory in `Palette.h`:

   ```cpp
   static Palette myscene();
   ```

2. Implement in `Palette.cpp` with 4–8 `Color` values:

   ```cpp
   Palette Palette::myscene() {
       return Palette({
           {12, 14, 24, 255},   // bg
           {220, 220, 230, 255}, // fg
           {80, 200, 120, 255},  // accent
           {60, 60, 80, 255},    // dim
       });
   }
   ```

3. Use `pal.bg()`, `pal.fg()`, `pal.accent()`, `pal.dim()`, `pal.alt()` in draw code.

## Drawing conventions

- **Always use `SpriteRenderer` and `TextBox`** inside scene `draw` lambdas — they target the active render texture while `PixelCanvas::begin()` is active
- Keep layouts within **0–159** on both axes
- Use `beat.sine(period)` for smooth oscillation; use `t` for one-shot reveals (`if (t > 1.0f)`)
- Prefer `std::min` / `std::max` for clamped animations (see existing scenes)

## Working with PacketFlow

```cpp
packets.clear();
packets.add(x1, y1, x2, y2, speed, color, loop=true);
```

- `speed` is units per second along the segment (normalized 0..1 progress)
- Call `packets.updateAll(dt)` in `update`
- Call `packets.drawAll()` in `draw`

For multi-segment paths, use `addPath` with a vector of `(x,y)` points.

## Working with NodeSprite

```cpp
nodes.clear();
auto& n = nodes.add(80, 60, 6.0f, pal.accent(), "LABEL");
nodes.updateAll(dt);  // in update
nodes.drawAll();      // in draw
```

Layout helpers `grid`, `ring`, and `orbit` are available for batch placement.

## Frame export

### Interactive (built-in)

Press **Space** during playback. Frames save to:

```
export/frame_0000.png
export/frame_0001.png
...
```

The `export/` directory must exist (create it manually):

```bash
mkdir -p export
```

Each PNG is **1024×1024**, upscaled from the 160×160 canvas with nearest-neighbor sampling.

### Batch export for video

For a full render pass at fixed FPS, you would extend `App::run()` to auto-set `exportNext = true` each frame and optionally pause scene auto-advance. The hook is already present:

```cpp
if (exportNext) {
    snprintf(buf, sizeof(buf), "export/frame_%04d.png", exportFrame++);
    canvas.exportPNG(buf);
    exportNext = false;
}
```

`FrameExporter` in `FrameExporter.cpp` offers the same capture with a configurable prefix and output directory if you prefer that API.

### Turning frames into video

```bash
# Example: 60 fps from exported PNGs
ffmpeg -framerate 60 -i export/frame_%04d.png -c:v libx264 -pix_fmt yuv420p output.mp4
```

## Code style

- C++20, no extensions (`CMAKE_CXX_EXTENSIONS OFF`)
- Header-only friendly structs with `.cpp` implementations
- Scene logic uses lambdas capturing `[&]` to access `App` members — keep captures minimal when adding new fields
- Layer comments (`// [LAYER: CORE]`) mark module responsibility; preserve them when moving files

## Testing changes quickly

| Goal | Shortcut |
|------|----------|
| Jump to a specific scene | Temporarily set `director.current = N` in constructor after all scenes load |
| Freeze animation | Comment out `director.update(dt)` or set `duration` very high |
| Inspect one frame | Run app, press Space, open `export/frame_XXXX.png` |
| Skip transitions | Use `←`/`→` or reduce `transDuration` in `SceneDirector` |

## Future extension ideas

- Externalize scenes to JSON or a small DSL (today all scenes are in `App.cpp`)
- Wire `FrameExporter` for unattended batch renders
- Add audio synced to `BeatTimeline::beat()`
- Scene selector UI overlay showing `director.current` and `progress()`
