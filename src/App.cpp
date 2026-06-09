#include "App.h"
#include "SpriteRenderer.h"
#include "TextBox.h"
#include <cmath>
#include <cstdio>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

App::App() {
    InitWindow(screenW, screenH, title.c_str());
    SetTargetFPS(60);
    SetExitKey(KEY_ESCAPE);
    canvas.init();

    // Build all 10 scenes
    // ── SCENE 1: PANIC HOOK ──
    {
        Scene s;
        s.headline = "ONE CHATBOT CHANGED TECH";
        s.palette = Palette::panic();
        s.duration = 5.0f;
        s.update = [](float t, float dt) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Chat terminal window
            int cx = 30, cy = 30, cw = 100, ch = 80;
            SpriteRenderer::drawRectOutline(cx, cy, cw, ch, pal.fg());
            SpriteRenderer::drawRect(cx+1, cy+1, cw-2, ch-2, {pal.bg().r, pal.bg().g, pal.bg().b, 200});

            // User dots appearing + blinking cursor
            int dotY = cy + 10;
            for (int i = 0; i < 5; i++) {
                if (t > i * 0.4f) {
                    SpriteRenderer::drawCircle(cx + 10 + i*8, dotY, 2, pal.accent());
                }
            }
            // Cursor blink
            if ((int)(t * 4) % 2 == 0) {
                SpriteRenderer::drawRect(cx + 50, dotY, 4, 6, pal.fg());
            }

            // Alert icons pulsing
            float pulse = beat.sine(0.8f);
            for (int i = 0; i < 3; i++) {
                int ax = cx + 20 + i * 25;
                int ay = cy + 40 + (int)(sinf(t*3 + i) * 3);
                SpriteRenderer::drawDiamond(ax, ay, 4 + (int)(pulse * 2), pal.accent());
            }

            // Caption
            TextBox::caption("NOV 2022 — THE WORLD NOTICES", 140, pal);
        };
        director.addScene(s);
    }

    // ── SCENE 2: REWIND TO 2015 ──
    {
        Scene s;
        s.headline = "REWIND: 2015";
        s.palette = Palette::rewind();
        s.duration = 5.0f;
        s.update = [&](float t, float dt) {
            timeline.update(dt);
        };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;

            // Chaos particles → ordered timeline
            int n = 40;
            for (int i = 0; i < n; i++) {
                float chaos = 1.0f - std::min(t / 2.0f, 1.0f);
                float angle = (float)i / n * 2.0f * (float)M_PI + t;
                float rad = 30.0f + chaos * 40.0f;
                int px = 80 + (int)(cosf(angle) * rad);
                int py = 60 + (int)(sinf(angle) * rad);
                if (chaos > 0.05f) {
                    SpriteRenderer::drawPixel(px, py, pal.accent());
                } else {
                    // Collapsed into timeline
                    int tx = 20 + (i * 120 / n);
                    SpriteRenderer::drawPixel(tx, 60, pal.fg());
                }
            }

            TextBox::headline(director.active().headline, 8, pal);

            // Year counter spinning backward
            float yearFloat = 2022.0f - t * (2022.0f - 2015.0f) / 5.0f;
            int year = (int)yearFloat;
            std::string yrStr = std::to_string(year);
            TextBox::centerLabel(yrStr, 100, pal.accent());

            timeline.draw(150, 160, pal);
        };

        // Timeline events
        timeline = TimelineBar();
        timeline.addEvent("AlexNet", 2012, 0.1f);
        timeline.addEvent("DeepMind", 2014, 0.3f);
        timeline.addEvent("OpenAI", 2015, 0.5f);
        timeline.addEvent("AlphaGo", 2016, 0.7f);
        timeline.addEvent("GPT-1", 2018, 0.9f);
        timeline.setScroll(-0.3f, true);
        director.addScene(s);
    }

    // ── SCENE 3: AI INSIDE GIANTS ──
    {
        Scene s;
        s.headline = "AI LIVED INSIDE GIANTS";
        s.palette = Palette::giants();
        s.duration = 6.0f;
        s.update = [](float t, float dt) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Company towers
            struct Tower { int x, w, h; Color c; std::string label; };
            Tower towers[] = {
                {15, 28, 60, {60,60,80,255}, "GOOGLE"},
                {55, 22, 70, {70,70,90,255}, "MICROSOFT"},
                {95, 20, 65, {50,50,70,255}, "META"},
                {125, 18, 55, {55,55,75,255}, "AMAZON"},
            };

            for (auto& tw : towers) {
                // Tower silhouette
                SpriteRenderer::drawTower(tw.x, 90 - tw.h, tw.w, tw.h, tw.c);
                // Glowing AI core inside
                float glow = beat.sine(0.6f + (float)(&tw - towers) * 0.3f);
                int coreX = tw.x + tw.w/2;
                int coreY = 90 - tw.h/2 + (int)(sinf(t*2)*2);
                SpriteRenderer::drawCircle(coreX, coreY, 4 + (int)(glow*2), pal.accent());

                // Label below
                TextBox::drawString(tw.label, tw.x + 2, 95, pal.fg());
            }
        };
        director.addScene(s);
    }

    // ── SCENE 4: OPENAI FORMS ──
    {
        Scene s;
        s.headline = "OPENAI FORMS";
        s.palette = Palette::openai();
        s.duration = 5.0f;
        s.update = [](float t, float dt) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Background towers (faded)
            struct Tower { int x, w, h; };
            Tower towers[] = {{15,24,50}, {50,18,55}, {85,16,45}, {120,14,40}};
            for (auto& tw : towers)
                SpriteRenderer::drawTower(tw.x, 80 - tw.h, tw.w, tw.h, pal.dim());

            // OpenAI node emerges from outside
            float appear = std::min(t / 1.5f, 1.0f);
            float eased = beat.easeInOut(appear);
            int ox = (int)(-20 + 100 * eased);
            int oy = 50 + (int)(sinf(t*2) * 3);

            // Node with glow
            SpriteRenderer::drawCircle(ox, oy, 8 + (int)(beat.sine(0.7f)*3), pal.accent());
            SpriteRenderer::drawCircle(ox, oy, 4, {255,255,255,200});

            // Label
            TextBox::drawString("OPENAI", ox - 25, oy - 16, pal.fg());

            // Independence lines radiating
            if (t > 1.0f) {
                for (int i = 0; i < 6; i++) {
                    float angle = (float)i / 6 * 2.0f * (float)M_PI;
                    float r = 12.0f + beat.sine(0.5f + i*0.1f) * 6;
                    int lx = ox + (int)(cosf(angle)*r);
                    int ly = oy + (int)(sinf(angle)*r);
                    SpriteRenderer::drawPixel(lx, ly, pal.accent());
                }
            }

            TextBox::caption("DEC 2015 — INDEPENDENT LAB", 140, pal);
        };
        director.addScene(s);
    }

    // ── SCENE 5: MISSION ──
    {
        Scene s;
        s.headline = "BUILD AGI SAFELY";
        s.palette = Palette::mission();
        s.duration = 5.0f;
        s.update = [](float t, float dt) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Center node
            int cx = 80, cy = 75;
            SpriteRenderer::drawCircle(cx, cy, 6, pal.fg());
            SpriteRenderer::drawCircle(cx, cy, 3, {255,255,255,200});

            // Orbiting cards
            const char* cards[] = {"SAFETY", "ALIGN", "HUMAN"};
            Color cardColors[] = {pal.accent(), pal.alt(), pal.fg()};
            for (int i = 0; i < 3; i++) {
                float angle = t * 1.2f + (float)i * 2.0f * (float)M_PI / 3.0f;
                float radius = 25.0f + sinf(t*2 + i) * 5.0f;
                int cx2 = cx + (int)(cosf(angle) * radius);
                int cy2 = cy + (int)(sinf(angle) * radius);

                // Card rectangle
                SpriteRenderer::drawRect(cx2 - 10, cy2 - 4, 20, 8, cardColors[i]);
                TextBox::drawString(cards[i], cx2 - 9, cy2 - 2, pal.bg());
            }
        };
        director.addScene(s);
    }

    // ── SCENE 6: COMPUTE PRESSURE ──
    {
        Scene s;
        s.headline = "COMPUTE WINS";
        s.palette = Palette::compute();
        s.duration = 5.0f;
        s.update = [](float t, float dt) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // GPU blocks rising from bottom
            int cols = 10;
            int blockW = 14;
            for (int col = 0; col < cols; col++) {
                int blocks = 3 + (int)(t * 2.5f);
                if (blocks > 10) blocks = 10;
                int startY = 150 - (int)(t * 25.0f);
                if (startY < 30) startY = 30;

                for (int b = 0; b < blocks; b++) {
                    int bx = 10 + col * 15;
                    int by = startY - b * 12;
                    if (by < 20) continue;

                    // GPU chip
                    Color chipColor = (b % 2 == 0) ? pal.accent() : pal.dim();
                    SpriteRenderer::drawChip(bx, by, blockW, 8, chipColor, pal.fg());
                }
            }

            // Rising scalar label
            float gpus = 100.0f + t * 100000.0f;
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f GPUS", gpus);
            TextBox::centerLabel(buf, 135, pal.accent());
        };
        director.addScene(s);
    }

    // ── SCENE 7: MICROSOFT ENTERS ──
    {
        Scene s;
        s.headline = "MICROSOFT ENTERS";
        s.palette = Palette::microsoft();
        s.duration = 5.0f;
        s.update = [&](float t, float dt) {
            packets.updateAll(dt);
        };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Microsoft tower (left)
            SpriteRenderer::drawTower(10, 30, 30, 50, pal.accent());
            TextBox::drawString("MSFT", 12, 85, pal.fg());

            // OpenAI node (right)
            SpriteRenderer::drawCircle(130, 55, 8, pal.dim());
            SpriteRenderer::drawCircle(130, 55, 4, {255,255,255,200});
            TextBox::drawString("OPENAI", 115, 70, pal.fg());

            // Cloud pipeline between them
            int pipeY = 45 + (int)(sinf(t*3)*2);
            SpriteRenderer::drawHLine(35, pipeY, 90, pal.alt());
            SpriteRenderer::drawHLine(35, pipeY + 1, 90, pal.alt());

            // Packet flow along pipeline
            packets.drawAll();

            // Dollar signs
            float pulse = beat.pulse();
            if (beat.onBeat()) {
                TextBox::centerLabel("$10B", 120, pal.fg());
            }

            TextBox::caption("2019 — $1B  |  2023 — $10B", 140, pal);
        };

        // Setup packets
        packets.clear();
        for (int i = 0; i < 6; i++)
            packets.add(38, 45, 122, 45, 0.6f, {40, 200, 200, 255});
        director.addScene(s);
    }

    // ── SCENE 8: CHATGPT LAUNCH ──
    {
        Scene s;
        s.headline = "CHATGPT LAUNCHES";
        s.palette = Palette::chatgpt();
        s.duration = 6.0f;
        s.update = [&](float t, float dt) {
            packets.updateAll(dt);
        };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Chat window
            int cx = 20, cy = 30, cw = 120, ch = 70;
            SpriteRenderer::drawRect(cx, cy, cw, ch, pal.bg());
            SpriteRenderer::drawRectOutline(cx, cy, cw, ch, pal.fg());

            // Chat messages appearing
            if (t > 0.5f) TextBox::drawString("> hello", cx+4, cy+8, pal.dim());
            if (t > 1.0f) TextBox::drawString("HI! HOW CAN", cx+4, cy+18, pal.fg());
            if (t > 1.5f) TextBox::drawString("I HELP?", cx+4, cy+26, pal.fg());

            // Blinking cursor
            if ((int)(t*4) % 2 == 0 && t > 2.0f)
                SpriteRenderer::drawRect(cx+4, cy+36, 4, 6, pal.fg());

            // Token burst into icons
            if (t > 2.0f) {
                float burst = std::min((t - 2.0f) / 3.0f, 1.0f);
                const char* icons[] = {"CODE", "WRITE", "RESEARCH", "WORK"};
                for (int i = 0; i < 4; i++) {
                    float angle = (float)i * 2.0f * (float)M_PI / 4.0f + t;
                    float rad = 15.0f + burst * 30.0f;
                    int ix = 80 + (int)(cosf(angle) * rad);
                    int iy = 65 + (int)(sinf(angle) * rad);
                    SpriteRenderer::drawDiamond(ix, iy, 3 + (int)(burst*2), pal.accent());
                    if (burst > 0.6f)
                        TextBox::drawString(icons[i], ix - 10, iy - 10, pal.dim());
                }
            }

            // Counter
            if (t > 4.0f) {
                TextBox::centerLabel("1M USERS / 5 DAYS", 108, pal.accent());
                TextBox::centerLabel("100M / 2 MONTHS", 118, pal.fg());
            }
        };

        packets.clear();
        director.addScene(s);
    }

    // ── SCENE 9: EVERYONE PIVOTS ──
    {
        Scene s;
        s.headline = "EVERYONE PIVOTS";
        s.palette = Palette::pivot();
        s.duration = 5.0f;
        s.update = [&](float t, float dt) {
            packets.updateAll(dt);
        };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Startup nodes appear
            nodes.clear();
            float appear = std::min(t / 2.0f, 1.0f);
            for (int i = 0; i < 8; i++) {
                float x = 20.0f + (i % 4) * 35.0f;
                float y = 50.0f + (i / 4) * 30.0f;
                if (t > i * 0.3f) {
                    float sz = 3.0f + beat.sine(0.4f + i*0.15f) * 2.0f;
                    SpriteRenderer::drawCircle((int)x, (int)y, (int)sz, pal.accent());
                    SpriteRenderer::drawCircle((int)x, (int)y, (int)(sz/2), {255,255,255,180});
                }
            }

            // Capital lines flooding in
            packets.drawAll();

            // Labels
            if (t > 1.0f) TextBox::centerLabel("AI FUNDING: $50B+", 120, pal.fg());
            if (t > 2.0f) TextBox::centerLabel("EVERY VC PIVOTS", 130, pal.accent());
        };

        // Packet flows: capital flowing to AI nodes
        packets.clear();
        for (int i = 0; i < 10; i++) {
            float x1 = 10.0f + (i % 3) * 50.0f;
            float x2 = 30.0f + (i % 4) * 35.0f;
            packets.add(x1, 0, x2, 50 + (i%2)*30, 0.8f, {255, 210, 60, 255});
        }
        director.addScene(s);
    }

    // ── SCENE 10: AI RACE MAP ──
    {
        Scene s;
        s.headline = "THE AI RACE BEGINS";
        s.palette = Palette::racemap();
        s.duration = 8.0f;
        s.update = [&](float t, float dt) {
            packets.updateAll(dt);
            nodes.updateAll(dt);
        };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            // Network map nodes
            nodes.clear();
            struct NodeDef { float x, y; Color c; const char* label; };
            NodeDef defs[] = {
                {80, 40, pal.accent(), "OPENAI"},       // center-top
                {80, 110, pal.alt(), "MICROSOFT"},      // center-bottom
                {30, 75, {240,200,60,255}, "GOOGLE"},   // left
                {130, 75, {200,120,60,255}, "ANTHROPIC"},// right
                {50, 30, {100,160,240,255}, "META"},    // top-left
                {110, 30, pal.dim(), "XAI"},            // top-right
            };

            for (auto& d : defs) {
                float sz = 5.0f + beat.sine(0.5f + (&d - defs)*0.2f) * 2.0f;
                SpriteRenderer::drawCircle((int)d.x, (int)d.y, (int)sz, d.c);
                SpriteRenderer::drawCircle((int)d.x, (int)d.y, (int)(sz/2), {255,255,255,180});
                TextBox::drawString(d.label, (int)d.x + 8, (int)d.y - 4, d.c);
            }

            // Connection lines
            Color lineColor = {pal.dim().r, pal.dim().g, pal.dim().b, 100};
            SpriteRenderer::drawHLine(30, 75, 100, lineColor);  // Google → Anthropic
            SpriteRenderer::drawHLine(80, 40, 50, lineColor);  // OpenAI → xAI
            SpriteRenderer::drawVLine(80, 45, 60, lineColor);  // OpenAI → Microsoft
            SpriteRenderer::drawHLine(50, 35, 30, lineColor);  // Meta → OpenAI

            // Packet flows on connections
            packets.drawAll();

            TextBox::caption("MAKE TECHNOLOGY HISTORY PLAYABLE", 140, pal);
        };

        packets.clear();
        packets.add(30, 75, 130, 75, 0.4f, {240,200,60,120});
        packets.add(130, 75, 30, 75, 0.4f, {200,120,60,120});
        packets.add(80, 48, 80, 100, 0.5f, {100,160,240,120});
        packets.add(50, 35, 80, 42, 0.3f, {100,160,240,120});
        director.addScene(s);
    }

    // ─── Initialize Audio Engine after all scenes are built ───
    audio.init();
}

void App::run() {
    double lastTime = GetTime();

    while (running && !WindowShouldClose()) {
        double now = GetTime();
        double rawDt = now - lastTime;
        lastTime = now;

        handleInput();
        update((float)rawDt);

        // Render to 160x160 canvas
        canvas.begin();
        draw();
        canvas.end();

        // Draw scaled canvas to window
        BeginDrawing();
        ClearBackground({10, 10, 16, 255});
        canvas.drawToScreen(screenW, screenH);
        EndDrawing();

        // Export frame if requested
        if (exportNext) {
            char buf[128];
            snprintf(buf, sizeof(buf), "export/frame_%04d.png", exportFrame++);
            canvas.exportPNG(buf);
            exportNext = false;
        }
    }

    audio.shutdown();
    CloseWindow();
}

void App::update(float dt) {
    beat.advance(dt);
    director.update(dt);
    audio.update(dt, director, beat);

    // Auto-advance scenes
    if (!director.transitioning && director.progress() > 1.0f) {
        if (!director.isLast()) {
            director.next();
        } else {
            // Loop back to start
            director.current = 0;
            director.timer = 0.0f;
        }
    }
}

void App::draw() {
    director.draw();
}

void App::handleInput() {
    // Space exports a frame
    if (IsKeyPressed(KEY_SPACE)) {
        exportNext = true;
    }
    // Right arrow skips to next scene
    if (IsKeyPressed(KEY_RIGHT)) {
        if (!director.isLast()) director.next();
    }
    // Left goes back
    if (IsKeyPressed(KEY_LEFT)) {
        if (director.current > 0) {
            director.current--;
            director.timer = 0.0f;
        }
    }
    // R restarts
    if (IsKeyPressed(KEY_R)) {
        director.current = 0;
        director.timer = 0.0f;
    }
    // M toggles audio mute
    if (IsKeyPressed(KEY_M)) {
        audio.toggleMute();
    }
}