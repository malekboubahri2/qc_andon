#ifndef ALERTESCENE_HPP
#define ALERTESCENE_HPP

#include <gui_generated/containers/AlerteSceneBase.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

/** Critical pre-empt scene: full-bleed, the worst item huge with a pulsing
 *  red vignette. */
class AlerteScene : public AlerteSceneBase, public SceneBehavior
{
public:
    AlerteScene();
    virtual ~AlerteScene() {}

    virtual void initialize();

    virtual touchgfx::Container& sceneContainer() { return *this; }
    virtual void setBoard(const BoardSnapshot& s);
    virtual void applyTheme();
    virtual void update();
    virtual void onEnter();

private:
    uint32_t pulseTick;

    touchgfx::Unicode::UnicodeChar nameBuf[ANDON_NAME_LEN];
    touchgfx::Unicode::UnicodeChar valueBuf[8];
};

#endif // ALERTESCENE_HPP
