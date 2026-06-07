#ifndef PULSESCENE_HPP
#define PULSESCENE_HPP

#include <gui_generated/containers/PulseSceneBase.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

/** Hero scene: global Taux NC as a radial gauge (shell + severity glow + a
 *  code-drawn arc) with a count-up number. */
class PulseScene : public PulseSceneBase, public SceneBehavior
{
public:
    PulseScene();
    virtual ~PulseScene() {}

    virtual void initialize();

    // SceneBehavior
    virtual touchgfx::Container& sceneContainer() { return *this; }
    virtual void setBoard(const BoardSnapshot& s);
    virtual void applyTheme();
    virtual void update();
    virtual void onEnter();

private:
    void renderValue(int rateX10);
    void applySeverity();

    int32_t  targetX10;
    int32_t  displayX10;
    int32_t  inspected;
    int32_t  ncParts;
    Severity sev;
    bool     haveData;

    touchgfx::Unicode::UnicodeChar valueBuf[8];
    touchgfx::Unicode::UnicodeChar metaBuf1[8];
    touchgfx::Unicode::UnicodeChar metaBuf2[8];
};

#endif // PULSESCENE_HPP
