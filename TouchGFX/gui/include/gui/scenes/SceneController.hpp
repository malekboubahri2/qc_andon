#ifndef ANDON_SCENE_CONTROLLER_HPP
#define ANDON_SCENE_CONTROLLER_HPP

#include <stdint.h>
#include <touchgfx/containers/Container.hpp>
#include <gui/common/BoardTypes.hpp>

class AbstractScene;

/**
 * Drives the rotation of focused scenes on the wall board.
 *
 * - Rotation scenes (Pulse / Produits / Defauts) cycle on a per-scene dwell.
 * - A Boot scene shows until the first Live snapshot.
 * - An Alert scene pre-empts the rotation while anything is Critical and is
 *   released when it clears.
 * Transitions are a manual horizontal slide (no GPU needed). The controller is
 * ticked from the host View's handleTickEvent().
 */
class SceneController
{
public:
    enum { MAX_ROTATION = 6 };

    SceneController();

    void init(touchgfx::Container* host);
    void addRotationScene(AbstractScene* s, uint32_t dwellTicks);
    void setBootScene(AbstractScene* s);
    void setAlertScene(AbstractScene* s);

    void setBoard(const BoardSnapshot& s);
    void setState(ScreenState st);
    void applyTheme();
    void tick();

private:
    enum Mode { ModeBoot, ModeRotating, ModeAlert };

    void addManaged(AbstractScene* s, int16_t x, bool visible);
    void beginSwitch(AbstractScene* next);

    touchgfx::Container* host;

    AbstractScene* rotation[MAX_ROTATION];
    uint32_t       dwell[MAX_ROTATION];
    int            rotationCount;
    int            rotIndex;

    AbstractScene* bootScene;
    AbstractScene* alertScene;
    AbstractScene* currentScene;
    AbstractScene* incomingScene;

    Mode     mode;
    uint32_t dwellCounter;
    bool     transitioning;
    int      transTick;
    bool     alertActive;
};

#endif // ANDON_SCENE_CONTROLLER_HPP
