#ifndef ANDON_SCENE_BEHAVIOR_HPP
#define ANDON_SCENE_BEHAVIOR_HPP

#include <gui/common/BoardTypes.hpp>

namespace touchgfx { class Container; }

/**
 * Behaviour the SceneController drives on each scene.
 *
 * A scene is a TouchGFX **Designer Custom Container** (it holds the art + text
 * widgets, with fonts) that *also* implements this interface — its
 * sceneContainer() returns itself. The firmware fills values, severity colours,
 * themed bitmaps, the gauge and animations; the controller adds/moves/shows the
 * container and rotates the scenes.
 */
class SceneBehavior
{
public:
    virtual ~SceneBehavior() {}

    /** The Designer container this behaviour drives (usually `return *this;`). */
    virtual touchgfx::Container& sceneContainer() = 0;

    virtual void setBoard(const BoardSnapshot& /*s*/) {}
    virtual void applyTheme() {}
    virtual void update() {}
    virtual void onEnter() {}
    virtual void onExit() {}
};

#endif // ANDON_SCENE_BEHAVIOR_HPP
