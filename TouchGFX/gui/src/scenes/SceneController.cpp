#include <gui/scenes/SceneController.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <touchgfx/widgets/Box.hpp>

namespace
{
const int SCREEN_W    = 480;
// Cross-scene transition: a fade through the background colour (the board has no
// GPU and plain Containers aren't alpha-aware, so we fade a full-screen curtain
// over the swap instead of cross-dissolving the two scenes). Even count so the
// cover/reveal split is clean.
const int TRANS_TICKS = 24;   // ~0.4 s fade

// After a manual (touch) scene pick, hold that scene this long before the
// auto-rotation resumes. ~60 fps.
const uint32_t MANUAL_HOLD_TICKS = 60u * 30u;   // 30 s

// A single product needs a real sample before it alone can raise the wall
// alert. Without this, 1 NC out of 1-2 parts (a very high per-product NC rate)
// latches the board for the whole shift and never clears when the global Taux
// NC recovers — because diluting the global rate doesn't lower that one
// product's rate. The global rate itself is unguarded: it is already a
// plant-wide sample.
const int32_t ALERT_MIN_PARTS = 10;
}

SceneController::SceneController()
    : rotationCount(0),
      rotIndex(0),
      bootScene(0),
      alertScene(0),
      currentScene(0),
      incomingScene(0),
      mode(ModeBoot),
      dwellCounter(0),
      transitioning(false),
      transTick(0),
      alertActive(false),
      manualActive(false),
      curtain(0)
{
    for (int i = 0; i < MAX_ROTATION; ++i)
    {
        rotation[i] = 0;
        dwell[i] = 0;
    }
}

void SceneController::park(SceneBehavior* s, int16_t x, bool visible)
{
    if (s == 0)
    {
        return;
    }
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
    park(s, (int16_t)SCREEN_W, false); // off-screen, hidden
}

void SceneController::setBootScene(SceneBehavior* s)
{
    bootScene = s;
    park(s, 0, true);   // boot is the first thing shown
    currentScene = s;
    currentScene->onEnter();
}

void SceneController::setAlertScene(SceneBehavior* s)
{
    alertScene = s;
    park(s, (int16_t)SCREEN_W, false);
}

void SceneController::setCurtain(touchgfx::Box* c)
{
    curtain = c;
}

void SceneController::beginSwitch(SceneBehavior* next)
{
    if (next == 0 || next == currentScene || transitioning)
    {
        return;
    }
    incomingScene = next;
    // Pre-place the incoming scene at its final spot but hidden; the rising
    // curtain hides the swap, which happens at the fully-covered midpoint.
    incomingScene->sceneContainer().moveTo(0, 0);
    incomingScene->sceneContainer().setVisible(false);
    incomingScene->onEnter();
    if (curtain)
    {
        curtain->setAlpha(0);
        curtain->setVisible(true);
        curtain->invalidate();
    }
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
        // Global Taux NC Critical always arms the alert (plant-wide sample).
        if (s.globalSeverity == Severity::Critical)
        {
            crit = true;
        }
        // A product can also arm it, but only once it has a meaningful sample,
        // so a couple of early defects don't latch the board for the shift.
        for (int i = 0; !crit && i < s.productCount && i < ANDON_MAX_PRODUCTS; ++i)
        {
            if (s.products[i].severity == Severity::Critical &&
                s.products[i].parts >= ALERT_MIN_PARTS)
            {
                crit = true;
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
        const int half = TRANS_TICKS / 2;

        // Curtain alpha: 0 -> 255 (cover) over the first half, 255 -> 0 (reveal)
        // over the second. Peak opacity sits at the midpoint, where we swap.
        if (curtain)
        {
            int a = (transTick <= half)
                        ? (255 * transTick) / half
                        : (255 * (TRANS_TICKS - transTick)) / (TRANS_TICKS - half);
            if (a < 0)   { a = 0; }
            if (a > 255) { a = 255; }
            curtain->setAlpha((uint8_t)a);
            curtain->setVisible(a > 0);
            curtain->invalidate();
        }

        // Swap exactly once, fully hidden behind the curtain.
        if (transTick == half)
        {
            if (currentScene)
            {
                currentScene->onExit();
                currentScene->sceneContainer().setVisible(false);
                currentScene->sceneContainer().moveTo((int16_t)SCREEN_W, 0);
            }
            if (incomingScene)
            {
                incomingScene->sceneContainer().moveTo(0, 0);
                incomingScene->sceneContainer().setVisible(true);
            }
            currentScene = incomingScene;
            incomingScene = 0;
        }

        if (transTick >= TRANS_TICKS)
        {
            transitioning = false;
            if (curtain)
            {
                curtain->setAlpha(0);
                curtain->setVisible(false);
                curtain->invalidate();
            }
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
        manualActive = false;
        beginSwitch(rotation[0]);
        return;
    }

    if (mode == ModeRotating && rotationCount > 1)
    {
        // A touch-picked scene holds for MANUAL_HOLD_TICKS; otherwise each scene
        // shows for its own configured dwell, then the rotation auto-advances.
        const uint32_t limit = manualActive ? MANUAL_HOLD_TICKS : dwell[rotIndex];
        if (++dwellCounter >= limit)
        {
            dwellCounter = 0;
            manualActive = false;
            rotIndex = (rotIndex + 1) % rotationCount;
            beginSwitch(rotation[rotIndex]);
        }
    }
}

void SceneController::advanceManual()
{
    // A tap jumps to the next rotation scene immediately and pins it for 30 s
    // before the auto-rotation resumes. Ignored during boot / alert / a running
    // transition (the alert owns the screen while Critical).
    if (mode != ModeRotating || rotationCount < 2 || transitioning)
    {
        return;
    }
    dwellCounter = 0;
    manualActive = true;
    rotIndex = (rotIndex + 1) % rotationCount;
    beginSwitch(rotation[rotIndex]);
}
