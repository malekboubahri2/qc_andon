#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <images/BitmapDatabase.hpp>
#include <touchgfx/canvas_widget_renderer/CanvasWidgetRenderer.hpp>

namespace
{
const uint32_t DWELL_PULSE    = 60u * 7u;
const uint32_t DWELL_PRODUITS = 60u * 13u;   // sub-cycles ~4 products at ~3 s
const uint32_t DWELL_DEFAUTS  = 60u * 7u;

// Canvas buffer for all CanvasWidgetRenderer arcs (the gauges + the status dot).
// Sized for the 240 px Pulse gauge; tune if a gauge renders clipped.
uint8_t s_canvasBuffer[24576];

touchgfx::colortype stateColor(ScreenState st)
{
    switch (st)
    {
    case ScreenState::Live:    return AndonColors::good();
    case ScreenState::Stale:   return AndonColors::moderate();
    case ScreenState::Offline: return AndonColors::critical();
    default:                   return AndonColors::info();  // Boot / Connecting
    }
}
}

Screen1View::Screen1View()
{
}

void Screen1View::hideRetiredWidgets()
{
    // The old single-screen layout still lives in the generated base; hide it.
    screenBg.setVisible(false);
    tauxNcLabel.setVisible(false);
    tauxNcValue.setVisible(false);
    connDot.setVisible(false);
    updatedAgo.setVisible(false);
    clock.setVisible(false);
    partsCount.setVisible(false);
    bodyArea.setVisible(false);        // hides panelProducts1 / panelDefects1
    loadingOverlay.setVisible(false);  // hides loadingText / loadingPulse
}

void Screen1View::buildOverlay()
{
    overlayLogo.setBitmap(touchgfx::Bitmap(BITMAP_LOGO_MARK_ID));
    overlayLogo.setXY(16, 12);
    add(overlayLogo);

    statusDot.setPosition(440, 2, 32, 32);
    statusDot.setCenter(16.0f, 16.0f);
    statusDot.setRadius(6.0f);
    statusDot.setLineWidth(0);          // filled disc
    statusDot.setArc(0, 360);
    statusDotPainter.setColor(stateColor(ScreenState::Boot));
    statusDot.setPainter(statusDotPainter);
    add(statusDot);
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    // Bigger canvas buffer than the generated default (which was sized for the
    // old tiny dot) so the scene gauges render fully.
    touchgfx::CanvasWidgetRenderer::setupBuffer(s_canvasBuffer, sizeof(s_canvasBuffer));

    hideRetiredWidgets();

    pulseScene.initialize();
    produitsScene.initialize();
    defautsScene.initialize();
    alerteScene.initialize();
    bootScene.initialize();

    // Add the scene containers to the screen (the controller only positions
    // and shows/hides them — Screen isn't a Container it could add to).
    add(bootScene);
    add(pulseScene);
    add(produitsScene);
    add(defautsScene);
    add(alerteScene);

    // Transition curtain: a full-screen background-colour box the controller
    // fades in then out over each scene swap (no GPU → fade-through-background
    // rather than cross-dissolve). It sits above the scenes but below the
    // persistent overlay, so the logo + status dot stay visible through the fade.
    transitionCurtain.setPosition(0, 0, 480, 272);
    transitionCurtain.setColor(AndonColors::surface());
    transitionCurtain.setAlpha(0);
    transitionCurtain.setVisible(false);
    add(transitionCurtain);
    controller.setCurtain(&transitionCurtain);

    controller.setBootScene(&bootScene);
    controller.addRotationScene(&pulseScene, DWELL_PULSE);
    controller.addRotationScene(&produitsScene, DWELL_PRODUITS);
    controller.addRotationScene(&defautsScene, DWELL_DEFAUTS);
    controller.setAlertScene(&alerteScene);
    controller.applyTheme();

    buildOverlay();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::updateBoard(const BoardSnapshot& s)
{
    controller.setBoard(s);
}

void Screen1View::setScreenState(ScreenState st)
{
    controller.setState(st);
    statusDotPainter.setColor(stateColor(st));
    statusDot.invalidate();
}

void Screen1View::handleTickEvent()
{
    controller.tick();
}

void Screen1View::handleClickEvent(const touchgfx::ClickEvent& evt)
{
    // Forward first so any interactive widget still works, then treat any press
    // on the board as "next scene" (the controller pins it for 30 s).
    Screen1ViewBase::handleClickEvent(evt);
    if (evt.getType() == touchgfx::ClickEvent::PRESSED)
    {
        controller.advanceManual();
    }
}
