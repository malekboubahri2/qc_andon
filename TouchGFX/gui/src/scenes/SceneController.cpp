#include <gui/scenes/SceneController.hpp>
#include <gui/scenes/SceneBehavior.hpp>

namespace
{
const int SCREEN_W    = 480;
const int TRANS_TICKS = 16;   // ~0.27 s slide
}

SceneController::SceneController()
    : host(0),
      rotationCount(0),
      rotIndex(0),
      bootScene(0),
      alertScene(0),
      currentScene(0),
      incomingScene(0),
      mode(ModeBoot),
      dwellCounter(0),
      transitioning(false),
      transTick(0),
      alertActive(false)
{
    for (int i = 0; i < MAX_ROTATION; ++i)
    {
        rotation[i] = 0;
        dwell[i] = 0;
    }
}

void SceneController::init(touchgfx::Container* h)
{
    host = h;
}

void SceneController::addManaged(SceneBehavior* s, int16_t x, bool visible)
{
    if (s == 0 || host == 0)
    {
        return;
    }
    host->add(s->sceneContainer());
    s->sceneContainer().moveTo(x, 0);
    s->sceneContainer().setVisible(visible);
}

void SceneController::addRotationScene(SceneBehavior* s, uint32_t dwellTicks)
{
    if (rotationCount >= MAX_ROTATION)
    {
        return;
    }
    rotation[rotationCount] = s;
    dwell[rotationCount] = dwellTicks;
    ++rotationCount;
    addManaged(s, (int16_t)SCREEN_W, false); // parked off-screen, hidden
}

void SceneController::setBootScene(SceneBehavior* s)
{
    bootScene = s;
    addManaged(s, 0, true);   // boot is the first thing shown
    currentScene = s;
    currentScene->onEnter();
}

void SceneController::setAlertScene(SceneBehavior* s)
{
    alertScene = s;
    addManaged(s, (int16_t)SCREEN_W, false);
}

void SceneController::beginSwitch(SceneBehavior* next)
{
    if (next == 0 || next == currentScene || transitioning)
    {
        return;
    }
    incomingScene = next;
    incomingScene->sceneContainer().moveTo((int16_t)SCREEN_W, 0);
    incomingScene->sceneContainer().setVisible(true);
    incomingScene->onEnter();
    transitioning = true;
    transTick = 0;
}

void SceneController::setBoard(const BoardSnapshot& s)
{
    for (int i = 0; i < rotationCount; ++i)
    {
        rotation[i]->setBoard(s);
    }
    if (bootScene)  { bootScene->setBoard(s); }
    if (alertScene) { alertScene->setBoard(s); }

    bool crit = false;
    if (s.valid)
    {
        if (s.globalSeverity == Severity::Critical)
        {
            crit = true;
        }
        for (int i = 0; i < s.productCount && i < ANDON_MAX_PRODUCTS; ++i)
        {
            if (s.products[i].severity == Severity::Critical)
            {
                crit = true;
                break;
            }
        }
    }
    alertActive = crit;
}

void SceneController::setState(ScreenState st)
{
    if (st == ScreenState::Live || st == ScreenState::Stale)
    {
        if (mode == ModeBoot && rotationCount > 0)
        {
            mode = ModeRotating;
            rotIndex = 0;
            dwellCounter = 0;
            beginSwitch(rotation[0]);
        }
    }
    else if (st == ScreenState::Boot || st == ScreenState::Connecting)
    {
        if (mode != ModeBoot && bootScene)
        {
            mode = ModeBoot;
            beginSwitch(bootScene);
        }
    }
    // Offline keeps the current scene (it renders its own offline indicator).
}

void SceneController::applyTheme()
{
    for (int i = 0; i < rotationCount; ++i)
    {
        rotation[i]->applyTheme();
    }
    if (bootScene)  { bootScene->applyTheme(); }
    if (alertScene) { alertScene->applyTheme(); }
}

void SceneController::tick()
{
    if (transitioning)
    {
        ++transTick;
        int16_t off = (int16_t)((SCREEN_W * transTick) / TRANS_TICKS);
        if (currentScene)  { currentScene->sceneContainer().moveTo((int16_t)(-off), 0); }
        if (incomingScene) { incomingScene->sceneContainer().moveTo((int16_t)(SCREEN_W - off), 0); }

        if (transTick >= TRANS_TICKS)
        {
            if (currentScene)
            {
                currentScene->onExit();
                currentScene->sceneContainer().setVisible(false);
                currentScene->sceneContainer().moveTo((int16_t)SCREEN_W, 0);
            }
            currentScene = incomingScene;
            incomingScene = 0;
            transitioning = false;
            if (currentScene) { currentScene->sceneContainer().moveTo(0, 0); }
        }
        return;
    }

    if (currentScene)
    {
        currentScene->update();
    }

    // Critical pre-empts the rotation; release when it clears.
    if (mode == ModeRotating && alertActive && alertScene && currentScene != alertScene)
    {
        mode = ModeAlert;
        beginSwitch(alertScene);
        return;
    }
    if (mode == ModeAlert && !alertActive && rotationCount > 0)
    {
        mode = ModeRotating;
        rotIndex = 0;
        dwellCounter = 0;
        beginSwitch(rotation[0]);
        return;
    }

    if (mode == ModeRotating && rotationCount > 1)
    {
        if (++dwellCounter >= dwell[rotIndex])
        {
            dwellCounter = 0;
            rotIndex = (rotIndex + 1) % rotationCount;
            beginSwitch(rotation[rotIndex]);
        }
    }
}
