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

    // ── SCENE 1: PANIC HOOK — alert red, sacred terminal preview ──
    {
        Scene s;
        s.headline = "ONE CHATBOT CHANGED TECH";
        s.palette = Palette::panic();
        s.duration = 5.0f;
        s.update = [](float, float) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            int cx = 24, cy = 28, cw = 112, ch = 82;
            float glow = std::min(t / 2.0f, 1.0f);
            SpriteRenderer::drawSacredTerminal(cx, cy, cw, ch, pal, t, glow * 0.4f);
            SpriteRenderer::drawAlertLattice(cx + 8, cy + 8, cw - 16, 20, pal, t);

            int dotY = cy + 18;
            for (int i = 0; i < 6; i++) {
                if (t > i * 0.35f)
                    SpriteRenderer::drawCircle(cx + 12 + i * 7, dotY, 2, pal.accent());
            }
            if ((int)(t * 4) % 2 == 0)
                SpriteRenderer::drawRect(cx + 55, dotY, 4, 6, pal.fg());

            float pulse = beat.sine(0.8f);
            for (int i = 0; i < 3; i++) {
                int ax = cx + 18 + i * 28;
                int ay = cy + 48 + (int)(sinf(t * 3 + i) * 2);
                SpriteRenderer::drawDiamond(ax, ay, 4 + (int)(pulse * 2), pal.fg());
            }

            if (t > 3.5f)
                TextBox::centerLabel("SYSTEM OVERLOAD", 128, pal.accent());

            TextBox::caption("NOV 2022 — THE WORLD NOTICES", 140, pal);
        };
        director.addScene(s);
    }

    // ── SCENE 2: REWIND — research blue, timeline slam ──
    {
        Scene s;
        s.headline = "REWIND: 2015";
        s.palette = Palette::rewind();
        s.duration = 5.0f;
        s.update = [&](float, float dt) { timeline.update(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            float chaos = 1.0f - std::min(t / 1.8f, 1.0f);

            int n = 48;
            for (int i = 0; i < n; i++) {
                float angle = (float)i / n * 2.0f * (float)M_PI - t * 2.0f;
                float rad = 28.0f + chaos * 42.0f;
                int px = 80 + (int)(cosf(angle) * rad);
                int py = 58 + (int)(sinf(angle) * rad);
                if (chaos > 0.06f)
                    SpriteRenderer::drawPixel(px, py, SpriteRenderer::shimmer(pal.accent(), t + i, 4.0f));
                else {
                    int tx = 18 + (i * 124 / n);
                    SpriteRenderer::drawPixel(tx, 58, pal.fg());
                }
            }

            if (t < 1.5f) {
                for (int y = 0; y < 160; y += 4)
                    SpriteRenderer::drawHLine(0, y, (int)(160 * (1.0f - t/1.5f)),
                        {pal.fg().r, pal.fg().g, pal.fg().b, 30});
            }

            TextBox::headline(director.active().headline, 8, pal);
            float yearFloat = 2022.0f - t * (2022.0f - 2015.0f) / 5.0f;
            TextBox::centerLabel(std::to_string((int)yearFloat), 95, pal.accent());
            timeline.draw(150, 160, pal);
        };

        timeline = TimelineBar();
        timeline.addEvent("AlexNet", 2012, 0.1f);
        timeline.addEvent("DeepMind", 2014, 0.3f);
        timeline.addEvent("OpenAI", 2015, 0.5f);
        timeline.addEvent("AlphaGo", 2016, 0.7f);
        timeline.addEvent("GPT-1", 2018, 0.9f);
        timeline.setScroll(-0.3f, true);
        director.addScene(s);
    }

    // ── SCENE 3: GIANTS — institutional towers, contained power ──
    {
        Scene s;
        s.headline = "AI LIVED INSIDE GIANTS";
        s.palette = Palette::giants();
        s.duration = 6.0f;
        s.update = [](float, float) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            struct Tower { int x, w, h; Color c; const char* label; };
            Tower towers[] = {
                {12, 30, 62, {45,48,62,255}, "GOOGLE"},
                {50, 24, 72, {52,54,72,255}, "MSFT"},
                {88, 22, 66, {40,42,58,255}, "META"},
                {122, 20, 56, {44,46,60,255}, "AMAZON"},
            };

            for (auto& tw : towers) {
                float wear = director.scarring.institutionalWeathering();
                SpriteRenderer::drawMegaTower(tw.x, 92 - tw.h, tw.w, tw.h, tw.c,
                    pal.accent(), t + (float)(&tw - towers), true, wear * 0.35f);
                TextBox::drawString(tw.label, tw.x + 1, 96, pal.dim());
            }
            SpriteRenderer::drawHLine(8, 100, 144, {pal.dim().r, pal.dim().g, pal.dim().b, 50});
        };
        director.addScene(s);
    }

    // ── SCENE 4: OPENAI FORMS — research node, impact frame ──
    {
        Scene s;
        s.headline = "OPENAI FORMS";
        s.palette = Palette::openai();
        s.duration = 5.0f;
        s.update = [](float, float) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            struct Tower { int x, w, h; };
            Tower towers[] = {{12,22,48}, {48,18,52}, {82,16,42}, {118,14,38}};
            for (auto& tw : towers)
                SpriteRenderer::drawTower(tw.x, 82 - tw.h, tw.w, tw.h, pal.dim());

            float appear = std::min(t / 1.4f, 1.0f);
            float eased = beat.easeInOut(appear);
            int ox = (int)(-18 + 98 * eased);
            int oy = 52 + (int)(sinf(t * 1.8f) * 2);

            SpriteRenderer::drawOpenAINode(ox, oy, OpenAIPhase::RESEARCH, t, pal);
            TextBox::drawString("OPENAI", ox - 22, oy - 18, pal.fg());

            if (t > 0.9f) {
                for (int i = 0; i < 8; i++) {
                    float angle = (float)i / 8 * 2.0f * (float)M_PI;
                    float r = 14.0f + beat.sine(0.4f + i * 0.08f) * 5.0f;
                    SpriteRenderer::drawPixel(ox + (int)(cosf(angle)*r),
                        oy + (int)(sinf(angle)*r), pal.accent());
                }
            }

            if (t > 1.2f && t < 2.0f)
                SpriteRenderer::drawAdoptionRing(ox, oy, 22.0f + (t-1.2f)*8.0f, 0.5f, pal);

            TextBox::caption("DEC 2015 — INDEPENDENT LAB", 140, pal);
        };
        director.addScene(s);
    }

    // ── SCENE 5: MISSION — idealism orbit, GPU premonition ──
    {
        Scene s;
        s.headline = "BUILD AGI SAFELY";
        s.palette = Palette::mission();
        s.duration = 5.0f;
        s.update = [](float, float) {};
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            int cx = 80, cy = 72;
            SpriteRenderer::drawOpenAINode(cx, cy, OpenAIPhase::RESEARCH, t, pal);

            const char* cards[] = {"SAFETY", "ALIGN", "HUMAN"};
            for (int i = 0; i < 3; i++) {
                float angle = t * 1.0f + (float)i * 2.0f * (float)M_PI / 3.0f;
                int cx2 = cx + (int)(cosf(angle) * 28);
                int cy2 = cy + (int)(sinf(angle) * 22);
                SpriteRenderer::drawRect(cx2 - 11, cy2 - 4, 22, 8, pal.accent());
                SpriteRenderer::drawRectOutline(cx2 - 11, cy2 - 4, 22, 8, pal.fg());
                TextBox::drawString(cards[i], cx2 - 10, cy2 - 2, pal.bg());
            }
        };
        director.addScene(s);
    }

    // ── SCENE 6: COMPUTE — GPU megastructure, digital steel mill ──
    {
        Scene s;
        s.headline = "COMPUTE WINS";
        s.palette = Palette::compute();
        s.duration = 5.0f;
        s.update = [&](float, float dt) { packets.updateAll(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            float rise = std::min(t / 3.5f, 1.0f);
            float heat = std::min(t / 4.0f, 1.0f) + director.scarring.computeStress * 0.2f;
            SpriteRenderer::drawGpuWall(10, rise, heat, t, pal);

            float gpus = 1000.0f + t * 250000.0f;
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f GPUS", gpus);
            TextBox::centerLabel(buf, 22, pal.accent());

            SpriteRenderer::drawOpenAINode(80, 18, OpenAIPhase::COMPUTE, t, pal);
            packets.drawAll();
        };

        packets.clear();
        for (int i = 0; i < 10; i++) {
            float a = (float)i / 10 * 2.0f * (float)M_PI;
            packets.add(80 + cosf(a) * 55, 120 + sinf(a) * 12,
                        80 + cosf(a + 0.4f) * 30, 120 + sinf(a + 0.4f) * 8,
                        0.45f + (i % 3) * 0.1f, {55, 210, 100, 160});
        }
        director.addScene(s);
    }

    // ── SCENE 7: MICROSOFT — cloud violet pipeline, scale lock-in ──
    {
        Scene s;
        s.headline = "MICROSOFT ENTERS";
        s.palette = Palette::microsoft();
        s.duration = 5.0f;
        s.update = [&](float, float dt) { packets.updateAll(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            float lockIn = std::min((t - 0.5f) / 1.5f, 1.0f);
            if (lockIn < 0.0f) lockIn = 0.0f;

            float wear = director.scarring.institutionalWeathering();
            SpriteRenderer::drawMegaTower(8, 28, 32, 52, pal.accent(), pal.fg(), t, true, wear);
            TextBox::drawString("MSFT", 12, 84, pal.fg());

            SpriteRenderer::drawOpenAINode(128, 52, OpenAIPhase::COMPUTE, t, pal);
            TextBox::drawString("OPENAI", 112, 68, pal.dim());

            int pipeY = 42 + (int)(sinf(t * 2.0f) * 1.0f);
            SpriteRenderer::drawCloudPipeline(38, pipeY, 88, pal, t);

            if (lockIn > 0.3f) {
                for (int i = 0; i < 4; i++) {
                    int lx = 50 + i * 18;
                    SpriteRenderer::drawPixel(lx, pipeY + 4, SpriteRenderer::shimmer(pal.fg(), t + i, 5.0f));
                }
            }

            packets.drawAll();

            if (t > 2.0f)
                TextBox::centerLabel("$10B", 118, pal.fg());

            TextBox::caption("2019 — $1B  |  2023 — $10B", 140, pal);
        };

        packets.clear();
        for (int i = 0; i < 8; i++)
            packets.add(40, 43, 120, 43, 0.55f, {120, 200, 220, 220});
        director.addScene(s);
    }

    // ── SCENE 8: CHATGPT — sacred terminal, threshold crossing ──
    {
        Scene s;
        s.headline = "CHATGPT LAUNCHES";
        s.palette = Palette::chatgpt();
        s.duration = 6.0f;
        s.update = [&](float, float dt) { packets.updateAll(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            int cx = 8, cy = 22, cw = 144, ch = 88;
            float activation = std::min(t / 1.5f, 1.0f);
            SpriteRenderer::drawSacredTerminal(cx, cy, cw, ch, pal, t, activation);

            if (t > 0.4f) TextBox::drawString("> hello", cx + 6, cy + 10, pal.dim());
            if (t > 0.9f) TextBox::drawString("HI! HOW CAN", cx + 6, cy + 22, pal.fg());
            if (t > 1.3f) TextBox::drawString("I HELP?", cx + 6, cy + 30, pal.fg());

            if ((int)(t * 4) % 2 == 0 && t > 1.6f)
                SpriteRenderer::drawRect(cx + 6, cy + 40, 4, 6, pal.fg());

            float burst = std::max(0.0f, std::min((t - 1.8f) / 2.5f, 1.0f));
            if (burst > 0.0f) {
                SpriteRenderer::drawTokenCascade(80, 62, burst, t, pal);
                SpriteRenderer::drawAdoptionRing(80, 62, 20.0f + burst * 35.0f, burst, pal);

                const char* icons[] = {"CODE", "WRITE", "WORK", "LEARN"};
                for (int i = 0; i < 4; i++) {
                    float angle = (float)i / 4 * 2.0f * (float)M_PI + t;
                    float rad = 18.0f + burst * 38.0f;
                    int ix = 80 + (int)(cosf(angle) * rad);
                    int iy = 62 + (int)(sinf(angle) * rad);
                    SpriteRenderer::drawDiamond(ix, iy, 3 + (int)(burst * 2), pal.accent());
                    if (burst > 0.55f)
                        TextBox::drawString(icons[i], ix - 12, iy - 8, pal.dim());
                }
            }

            if (t > 2.5f) {
                for (int i = 0; i < 6; i++) {
                    float a = (float)i / 6 * 2.0f * (float)M_PI + t * 0.5f;
                    int px = 80 + (int)(cosf(a) * (50 + burst * 20));
                    int py = 62 + (int)(sinf(a) * (40 + burst * 15));
                    SpriteRenderer::drawPixel(px, py, SpriteRenderer::shimmer(pal.fg(), t + i, 6.0f));
                }
            }

            if (t > 4.2f) {
                TextBox::centerLabel("1M USERS / 5 DAYS", 116, pal.accent());
                TextBox::centerLabel("100M / 2 MONTHS", 126, pal.fg());
            }

            packets.drawAll();
        };

        packets.clear();
        for (int i = 0; i < 12; i++) {
            float angle = (float)i / 12 * 2.0f * (float)M_PI;
            packets.add(80, 62, 80 + (int)(cosf(angle)*70), 62 + (int)(sinf(angle)*55),
                        0.35f + (i % 3) * 0.1f, {240, 210, 50, 180});
        }
        director.addScene(s);
    }

    // ── SCENE 9: PIVOT — capital gold, controlled overload ──
    {
        Scene s;
        s.headline = "EVERYONE PIVOTS";
        s.palette = Palette::pivot();
        s.duration = 5.0f;
        s.update = [&](float, float dt) { packets.updateAll(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);

            packets.drawAll();

            if (t > 0.8f) TextBox::centerLabel("AI FUNDING: $50B+", 118, pal.accent());
            if (t > 1.8f) TextBox::centerLabel("EVERY VC PIVOTS", 128, pal.fg());
        };

        packets.clear();
        for (int i = 0; i < 12; i++)
            packets.add(8.0f + (i % 4) * 38.0f, 0, 22.0f + (i % 5) * 26.0f,
                        48.0f + (i % 2) * 28.0f, 0.7f + (i % 3) * 0.15f,
                        {255, 200, 50, 230});
        packets.add(140, 20, 95, 55, 0.5f, {255, 180, 40, 160}, false);
        packets.add(12, 30, 48, 72, 0.45f, {255, 190, 55, 140}, false);
        director.addScene(s);
    }

    // ── SCENE 10: AI RACE MAP — strategic nexus, unresolved ──
    {
        Scene s;
        s.headline = "THE AI RACE BEGINS";
        s.palette = Palette::racemap();
        s.duration = 8.0f;
        s.update = [&](float, float dt) { packets.updateAll(dt); };
        s.draw = [&](float t) {
            auto& pal = director.active().palette;
            TextBox::headline(director.active().headline, 8, pal);
            packets.drawAll();
            TextBox::caption("MAKE TECHNOLOGY HISTORY PLAYABLE", 140, pal);
        };

        packets.clear();
        packets.add(28, 72, 132, 72, 0.38f, {230,190,45,110});
        packets.add(132, 72, 28, 72, 0.38f, {195,105,48,110});
        packets.add(80, 42, 80, 106, 0.45f, {100,130,210,120});
        packets.add(50, 30, 78, 38, 0.32f, {85,140,220,100});
        packets.add(112, 30, 82, 38, 0.32f, {150,155,175,100});
        packets.add(60, 90, 38, 120, 0.35f, {150,155,175,80}, false);
        packets.add(100, 85, 125, 130, 0.3f, {230,190,45,70}, false);
        director.addScene(s);
    }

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

        canvas.begin();
        draw();
        canvas.end();

        BeginDrawing();
        ClearBackground({8, 8, 12, 255});
        canvas.drawToScreen(screenW, screenH);
        EndDrawing();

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
    auto& interp = director.interpretation;
    auto& arch = director.archaeology;
    packets.setRouteJitter(director.scarring.packetJitter());
    packets.setComputeGravity(interp.computeCenterX, interp.computeCenterY, interp.computeGravity);
    packets.setLiquidCapital(director.current >= 8 || interp.capitalPressure > 0.35f);
    audio.setHistoricalWear(director.scarring.globalWear, director.scarring.chatgptScar,
                            director.scarring.cartridgeFlicker);
    audio.setInterpretation(interp.audioAwakeningEcho(), interp.audioForgeInvasion(),
                            interp.audioEmpirePulse(), interp.audioClimateDensity());
    audio.setArchaeology(arch.audioForgottenHarmonic(), arch.audioAbandonedRhythm(),
                         arch.audioDoctrineEcho(), arch.audioArchiveInstability(),
                         arch.audioOnceMotif());
    audio.update(dt, director, beat);

    if (!director.transitioning && director.progress() > 1.0f) {
        if (!director.isLast()) {
            director.next();
        } else {
            director.current = 0;
            director.timer = 0.0f;
            director.scarring.onLoopRestart(false);
            director.archaeology.onLoopRestart(false);
        }
    }
}

void App::draw() {
    director.draw();
}

void App::handleInput() {
    if (IsKeyPressed(KEY_SPACE)) exportNext = true;
    if (IsKeyPressed(KEY_RIGHT)) {
        if (!director.isLast()) director.next();
    }
    if (IsKeyPressed(KEY_LEFT)) {
        if (director.current > 0) {
            director.current--;
            director.timer = 0.0f;
        }
    }
    if (IsKeyPressed(KEY_R)) {
        director.current = 0;
        director.timer = 0.0f;
        director.scarring.onLoopRestart(true);
        director.archaeology.onLoopRestart(true);
    }
    if (IsKeyPressed(KEY_M)) audio.toggleMute();
}
