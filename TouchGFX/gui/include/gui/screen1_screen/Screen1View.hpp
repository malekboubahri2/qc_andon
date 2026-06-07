#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <gui/common/BoardTypes.hpp>

#include <gui/scenes/SceneController.hpp>
#include <gui/containers/PulseScene.hpp>
#include <gui/containers/ProduitsScene.hpp>
#include <gui/containers/DefautsScene.hpp>
#include <gui/containers/AlerteScene.hpp>
#include <gui/containers/BootScene.hpp>

#include <touchgfx/widgets/Image.hpp>
#include <touchgfx/widgets/canvas/Circle.hpp>
#include <touchgfx/widgets/canvas/PainterRGB888.hpp>

/**
 * Host for the multi-scene andon UI. Hides the retired single-screen widgets,
 * builds the five scenes + the SceneController, and adds a persistent overlay
 * (logo + connection status dot) that doesn't slide with the scenes.
 */
class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

    void updateBoard(const BoardSnapshot& s);
    void setScreenState(ScreenState st);

private:
    void hideRetiredWidgets();
    void buildOverlay();

    SceneController controller;
    PulseScene      pulseScene;
    ProduitsScene   produitsScene;
    DefautsScene    defautsScene;
    AlerteScene     alerteScene;
    BootScene       bootScene;

    touchgfx::Image          overlayLogo;
    touchgfx::Circle         statusDot;
    touchgfx::PainterRGB888  statusDotPainter;
};

#endif // SCREEN1VIEW_HPP
