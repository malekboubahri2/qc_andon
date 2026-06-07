#ifndef ANDON_ABSTRACT_SCENE_HPP
#define ANDON_ABSTRACT_SCENE_HPP

#include <touchgfx/containers/Container.hpp>
#include <gui/common/BoardTypes.hpp>

/**
 * Base for a full-screen andon "scene" (480x272). Scenes are code-built
 * Containers managed by the SceneController, which slides them in/out and
 * pre-empts to the alert scene on Critical. The Model's data and the active
 * theme are pushed in; each scene renders one focused view, big.
 */
class AbstractScene : public touchgfx::Container
{
public:
    AbstractScene()
    {
        setWidthHeight(480, 272);
    }
    virtual ~AbstractScene() {}

    /** Build child widgets. Call once, after the scene is added to its host. */
    virtual void init() {}

    /** Fresh data. */
    virtual void setBoard(const BoardSnapshot& /*s*/) {}

    /** Re-skin for the current AndonTheme (colours + themed bitmaps). */
    virtual void applyTheme() {}

    /** Per-frame hook for animations / sub-cycling while visible. */
    virtual void update() {}

    /** Becomes / stops being the visible scene. */
    virtual void onEnter() {}
    virtual void onExit() {}
};

#endif // ANDON_ABSTRACT_SCENE_HPP
