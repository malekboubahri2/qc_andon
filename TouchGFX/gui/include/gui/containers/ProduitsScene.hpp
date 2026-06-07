#ifndef PRODUITSSCENE_HPP
#define PRODUITSSCENE_HPP

#include <gui_generated/containers/ProduitsSceneBase.hpp>
#include <gui/scenes/SceneBehavior.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

/** Products scene: one product at a time (name, big NC%, gauge bar, parts),
 *  sub-cycling through the active products with position dots. */
class ProduitsScene : public ProduitsSceneBase, public SceneBehavior
{
public:
    ProduitsScene();
    virtual ~ProduitsScene() {}

    virtual void initialize();

    virtual touchgfx::Container& sceneContainer() { return *this; }
    virtual void setBoard(const BoardSnapshot& s);
    virtual void applyTheme();
    virtual void update();
    virtual void onEnter();

private:
    void renderCurrent();
    void renderDots();
    touchgfx::Image* dotAt(int i);

    ProductInfo products[ANDON_MAX_PRODUCTS];
    int productCount;
    int subIndex;
    int subTick;

    touchgfx::Unicode::UnicodeChar nameBuf[ANDON_NAME_LEN];
    touchgfx::Unicode::UnicodeChar clientBuf[24];
    touchgfx::Unicode::UnicodeChar valueBuf[8];
    touchgfx::Unicode::UnicodeChar partsBuf[12];
};

#endif // PRODUITSSCENE_HPP
