#ifndef BOOTSCENE_HPP
#define BOOTSCENE_HPP

#include <gui_generated/containers/BootSceneBase.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <gui/common/BoardTypes.hpp>

/** Boot scene: logo + "Connexion au serveur…" with a breathing dot, shown until
 *  the first Live snapshot. */
class BootScene : public BootSceneBase, public SceneBehavior
{
public:
    BootScene();
    virtual ~BootScene() {}

    virtual void initialize();

    virtual touchgfx::Container& sceneContainer() { return *this; }
    virtual void applyTheme();
    virtual void update();
    virtual void onEnter();

private:
    uint32_t pulseTick;
};

#endif // BOOTSCENE_HPP
