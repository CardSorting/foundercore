# Troubleshooting

Common issues when building, running, and exporting from Foundercore.

## Build issues

### `Could NOT find raylib` (CMake)

**Symptom:** Configure step fails with `find_package(raylib REQUIRED)` error.

**Fix (macOS Homebrew):**

```bash
brew install raylib
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
```

**Fix (manual install):** Point CMake at the raylib install prefix:

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/raylib
```

Verify raylib is visible:

```bash
# macOS
ls "$(brew --prefix raylib)/lib/cmake/raylib"

# Linux
pkg-config --modversion raylib
```

### Compiler does not support C++20

**Symptom:** Errors about `std::function`, concepts, or `-std=c++20` not recognized.

**Fix:** Upgrade Xcode CLI tools or GCC to a C++20-capable version:

```bash
xcode-select --install
clang++ --version   # Apple clang 14+ or LLVM 10+
```

### Undefined symbols on macOS (CoreFoundation, Cocoa, etc.)

**Symptom:** Linker errors mentioning `_OBJC_CLASS_` or CoreFoundation after raylib links.

**Fix:** Ensure you build through CMake — `CMakeLists.txt` already links CoreFoundation, IOKit, Cocoa, and OpenGL on `APPLE`. Do not compile source files manually without those frameworks.

### Stale build / weird link errors after pulling changes

```bash
rm -rf build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Runtime issues

### Segmentation fault on launch

**Symptom:** `zsh: segmentation fault ./build/foundercore` immediately, often with lldb showing `EXC_BAD_ACCESS` at address `0x0`.

**Cause:** raylib requires `InitWindow()` before any OpenGL resource calls (`LoadRenderTexture`, `LoadTexture`, etc.). `PixelCanvas` must call `init()` after the window is created — not in its constructor (which runs before `App::App()` body).

**Fix:** Ensure you are on a build that calls `canvas.init()` right after `InitWindow()` in `App::App()`. If you fork the init order, always create the window first, then render textures.

### Black or blank window

**Likely causes:**

1. **GPU / OpenGL** — raylib needs a working OpenGL context. Remote SSH without display forwarding will not work; use local display or a machine with GPU drivers installed.
2. **Scene not registered** — if `director.scenes` is empty, nothing draws. Check `App::App()` completed without early exit.
3. **Drawing outside canvas** — coordinates beyond 0–159 are clipped; if everything is off-screen, check your layout math.

**Debug step:** Add a test rectangle at a known position in the first scene's `draw` lambda:

```cpp
SpriteRenderer::drawRect(0, 0, 160, 160, RED);
```

### App exits immediately

- Check terminal for raylib errors
- Ensure `InitWindow` succeeds (display available)
- `Esc` or window close sets `WindowShouldClose()` — verify no stray key repeat

### Scenes skip too fast or never advance

| Symptom | Cause | Fix |
|---------|-------|-----|
| Instant skip | `duration` too low | Increase `s.duration` in scene definition |
| Stuck on one scene | Last scene loops by design | `App::update` resets `director.current = 0` when `isLast()` and progress > 1 |
| Stuck mid-transition | `transitioning` stuck true | Should not happen in normal use; check `transDuration` and `next()` logic |

### Left/Right arrows do nothing on first/last scene

Expected behavior:

- `←` does nothing on scene 0
- `→` does nothing on the last scene (scene 9, index 9)
- Use `R` to restart from scene 1

### Jerky or fast animation

- `SetTargetFPS(60)` caps the loop; large `dt` spikes can occur if the window is backgrounded
- `BeatTimeline` uses a fixed timestep accumulator — scene `timer` uses raw `dt` from `GetTime()` delta

## Export issues

### Space does nothing / no PNG created

1. **Create the export directory first:**

   ```bash
   mkdir -p export
   ```

2. **Permissions** — ensure the working directory is writable (run from project root).

3. **Check return value** — `exportPNG` returns `false` on failure; currently `App` does not log failures. Verify with:

   ```bash
   ls -la export/
   ```

### PNG is blurry

Should not happen — export uses `ImageResizeNN` (nearest neighbor). If blurry:

- Confirm you are opening `export/frame_*.png`, not a screenshot of the window
- Window scaling is also point-filtered; OS-level display scaling can affect screenshots but not `exportPNG` output

### Wrong frame content in export

Export captures the **internal 160×160 render texture** after `draw()` completes, not the letterboxed 512×512 window. Black borders in the window are not included in exports.

## Platform-specific notes

### macOS

- **Gatekeeper / unsigned binary:** Right-click → Open, or `xattr -cr build/foundercore` during local dev
- **Retina displays:** raylib handles framebuffer scaling; canvas coordinates remain 160×160 logical pixels inside the render texture

### Linux

- Install `libgl1-mesa-dev` (or equivalent) if OpenGL headers are missing
- Wayland vs X11: raylib picks available backend; if window fails, try `DISPLAY=:0` or XWayland

### Windows

Not tested in-tree. You would need:

- MSVC or MinGW with C++20
- raylib for Windows
- Adjust `CMakeLists.txt` (remove Apple-specific `find_library` block)

## Getting help

When reporting an issue, include:

```bash
cmake --version
clang++ --version   # or g++ --version
cmake -B build 2>&1 | tail -30
./build/foundercore 2>&1
```

And note: OS version, raylib install method, and which scene or action triggers the problem.
