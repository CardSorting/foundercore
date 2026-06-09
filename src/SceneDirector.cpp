#include "SceneDirector.h"
#include "SpriteRenderer.h"
#include <algorithm>

SceneDirector::SceneDirector() {}

void SceneDirector::addScene(Scene s) {
    scenes.push_back(std::move(s));
}

void SceneDirector::next() {
    if (current < (int)scenes.size() - 1) {
        transitioning = true;
        transTimer = 0.0f;
        int dir = current % 4;
        switch (dir) {
            case 0: transition = Transition::WIPE_RIGHT; break;
            case 1: transition = Transition::WIPE_LEFT; break;
            case 2: transition = Transition::WIPE_DOWN; break;
            case 3: transition = Transition::FLASH; break;
        }
    }
}

void SceneDirector::update(float dt) {
    if (transitioning) {
        transTimer += dt;
        if (transTimer >= transDuration) {
            transitioning = false;
            int from = current;
            current = std::min(current + 1, (int)scenes.size() - 1);
            timer = 0.0f;
            scarring.onSceneEnter(current, from);
            interpretation.onSceneEnter(current, from);
            archaeology.onSceneEnter(current, from);
        }
    } else {
        timer += dt;
        if (current < (int)scenes.size()) {
            scenes[current].update(timer, dt);
            scarring.update(current, progress(), dt, timer);
            interpretation.update(current, progress(), dt, scarring);
            archaeology.update(current, progress(), dt, scarring, interpretation);
        }
    }
}

void SceneDirector::draw() {
    if (current >= (int)scenes.size()) return;

    auto& sc = scenes[current];
    Palette originalPal = sc.palette;
    sc.palette = scarring.fatiguePalette(originalPal);
    ClearBackground(sc.palette.bg());

    interpretation.drawRecurringMotifs(current, timer, sc.palette);
    archaeology.drawUnderlay(current, timer, progress(), sc.palette);
    SpriteRenderer::drawInstitutionalFrame(current, sc.palette, timer);
    sc.draw(timer);

    interpretation.drawSymbolicFraming(current, timer, progress(), sc.palette);
    archaeology.drawOverlay(current, timer, progress(), sc.palette);
    interpretation.drawClimateLayer(current, timer, sc.palette, scarring);

    // Memory ghosts + phosphor residue — machine haunted by prior states
    scarring.drawMemoryGhosts(timer);
    scarring.drawPhosphorResidue(timer);
    scarring.drawBurnMarks();

    if (!transitioning)
        scarring.drawPremonition(current, timer, progress());
    scarring.applyCrtLayer(current, timer, progress());

    if (transitioning) {
        float p = transTimer / transDuration;
        float wipe = 1.0f - p;

        switch (transition) {
            case Transition::WIPE_RIGHT: {
                int edge = (int)(160.0f * wipe);
                SpriteRenderer::drawRect(edge, 0, 160 - edge, 160, sc.palette.bg());
                break;
            }
            case Transition::WIPE_LEFT: {
                int edge = (int)(160.0f * (1.0f - wipe));
                SpriteRenderer::drawRect(0, 0, edge, 160, sc.palette.bg());
                break;
            }
            case Transition::WIPE_DOWN: {
                int edge = (int)(160.0f * wipe);
                SpriteRenderer::drawRect(0, edge, 160, 160 - edge, sc.palette.bg());
                break;
            }
            case Transition::FLASH: {
                if (p < 0.5f) {
                    Color flash = {255, 255, 255, (unsigned char)(255 * (p*2))};
                    SpriteRenderer::drawRect(0, 0, 160, 160, flash);
                }
                break;
            }
            default: break;
        }
    }

    sc.palette = originalPal;
}

const Scene& SceneDirector::active() const {
    return scenes[current];
}

bool SceneDirector::isLast() const {
    return current >= (int)scenes.size() - 1;
}

int SceneDirector::sceneCount() const {
    return (int)scenes.size();
}

float SceneDirector::progress() const {
    if (current >= (int)scenes.size()) return 1.0f;
    return timer / scenes[current].duration;
}
