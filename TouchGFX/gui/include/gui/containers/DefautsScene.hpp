#ifndef DEFAUTSSCENE_HPP
#define DEFAUTSSCENE_HPP

#include <gui_generated/containers/DefautsSceneBase.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

/** Top-defect spotlight: the dominant defect's label, a ratio ring, occurrence
 *  count and the runner-up defects. */
class DefautsScene : public DefautsSceneBase, public SceneBehavior
{
public:
    DefautsScene();
    virtual ~DefautsScene() {}

    virtual void initialize();

    virtual touchgfx::Container& sceneContainer() { return *this; }
    virtual void setBoard(const BoardSnapshot& s);
    virtual void applyTheme();

private:
    void showEmpty();

    Severity sev;

    touchgfx::Unicode::UnicodeChar nameBuf[28];
    touchgfx::Unicode::UnicodeChar ratioBuf[8];
    touchgfx::Unicode::UnicodeChar occBuf[20];
    touchgfx::Unicode::UnicodeChar runnerBuf[48];
};

#endif // DEFAUTSSCENE_HPP
