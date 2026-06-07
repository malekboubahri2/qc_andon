#ifndef ANDON_SCENE_CONTROLLER_HPP
#define ANDON_SCENE_CONTROLLER_HPP

#include <stdint.h>
#include <touchgfx/containers/Container.hpp>
#include <gui/common/BoardTypes.hpp>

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

    void init(touchgfx::Container* host);
    void addRotationScene(SceneBehavior* s, uint32_t dwellTicks);
    void setBootScene(SceneBehavior* s);
    void setAlertScene(SceneBehavior* s);

    void setBoard(const BoardSnapshot& s);
    void setState(ScreenState st);
    void applyTheme();
    void tick();

private:
    enum Mode { ModeBoot, ModeRotating, ModeAlert };

    void addManaged(SceneBehavior* s, int16_t x, bool visible);
    void beginSwitch(SceneBehavior* next);

    touchgfx::Container* host;

    SceneBehavior* rotation[MAX_ROTATION];
    uint32_t       dwell[MAX_ROTATION];
    int            rotationCount;
    int            rotIndex;

    SceneBehavior* bootScene;
    SceneBehavior* alertScene;
    SceneBehavior* currentScene;
    SceneBehavior* incomingScene;

    Mode     mode;
    uint32_t dwellCounter;
    bool     transitioning;
    int      transTick;
    bool     alertActive;
};

#endif // ANDON_SCENE_CONTROLLER_HPP
