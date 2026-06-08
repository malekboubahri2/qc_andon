#ifndef ANDON_SCENE_CONTROLLER_HPP
#define ANDON_SCENE_CONTROLLER_HPP

#include <stdint.h>
#include <touchgfx/containers/Container.hpp>
#include <gui/common/BoardTypes.hpp>

namespace touchgfx { class Box; }
class SceneBehavior;

/**
 * Drives the rotation of focused scenes on the wall board.
 *
 * - Rotation scenes (Pulse / Produits / Defauts) cycle on a per-scene dwell.
 * - A Boot scene shows until the first Live snapshot.
 * - An Alert scene pre-empts the rotation while anything is Critical and is
 *   released when it clears.
 * Transitions are a manual horizontal slide (no GPU needed). The controller is
 * ticked from the host View's handleTickEvent(). Scenes are Designer custom
 * containers implementing SceneBehavior.
 */
class SceneController
{
public:
    enum { MAX_ROTATION = 6 };

    SceneController();

    // The host View must add() each scene's container to itself before
    // registering it here (Screen isn't a Container, so the controller can't
    // add them — it only positions / shows / hides).
    void addRotationScene(SceneBehavior* s, uint32_t dwellTicks);
    void setBootScene(SceneBehavior* s);
    void setAlertScene(SceneBehavior* s);
    // Full-screen curtain the controller fades in/out to cross-scene transition.
    void setCurtain(touchgfx::Box* c);

    void setBoard(const BoardSnapshot& s);
    void setState(ScreenState st);
    void applyTheme();
    void tick();

    // Touch: jump to the next rotation scene and hold it 30 s before auto-resume.
    void advanceManual();

private:
    enum Mode { ModeBoot, ModeRotating, ModeAlert };

    void park(SceneBehavior* s, int16_t x, bool visible);
    void beginSwitch(SceneBehavior* next);

    SceneBehavior* rotation[MAX_ROTATION];
    uint32_t       dwell[MAX_ROTATION];
    int            rotationCount;
    int            rotIndex;

    SceneBehavior* bootScene;
    SceneBehavior* alertScene;
    SceneBehavior* currentScene;
    SceneBehavior* incomingScene;

    Mode           mode;
    uint32_t       dwellCounter;
    bool           transitioning;
    int            transTick;
    bool           alertActive;
    bool           manualActive;   // current scene was touch-picked (30 s hold)
    touchgfx::Box* curtain;        // transition curtain (owned by the host View)
};

#endif // ANDON_SCENE_CONTROLLER_HPP
