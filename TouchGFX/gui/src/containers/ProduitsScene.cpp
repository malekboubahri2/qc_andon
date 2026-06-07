#include <gui/containers/ProduitsScene.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <gui/scenes/SceneUtil.hpp>
#include <images/BitmapDatabase.hpp>
#include <string.h>

namespace
{
const int32_t FULLSCALE_X10 = 250;   // 25% NC fills the bar
const int16_t BAR_MAX_W     = 285;
const int     SUB_TICKS      = 180;   // ~3 s per product
const char* const PLACEHOLDER = "\xE2\x80\x94";
}

ProduitsScene::ProduitsScene()
    : productCount(0), subIndex(0), subTick(0)
{
    memset(products, 0, sizeof(products));
}

void ProduitsScene::initialize()
{
    ProduitsSceneBase::initialize();

    // The track sits above the fill in z-order; bring the fill to the front.
    remove(barFill);
    add(barFill);

    name.setWildcard(nameBuf);
    client.setWildcard(clientBuf);
    valueBig.setWildcard(valueBuf);
    parts.setWildcard(partsBuf);

    applyTheme();
    setBoard(BoardSnapshot());
}

touchgfx::Image* ProduitsScene::dotAt(int i)
{
    switch (i)
    {
    case 0:  return &dot1;
    case 1:  return &dot2;
    case 2:  return &dot3;
    default: return &dot4;
    }
}

void ProduitsScene::renderDots()
{
    const uint16_t fillBmp   = Theme::bmp(BITMAP_DOT_POSITION_DAY_FILL_ID,
                                          BITMAP_DOT_POSITION_NIGHT_FILL_ID);
    const uint16_t strokeBmp = Theme::bmp(BITMAP_DOT_POSITION_DAY_STROKE_ID,
                                          BITMAP_DOT_POSITION_NIGHT_STROKE_ID);
    for (int i = 0; i < ANDON_MAX_PRODUCTS; ++i)
    {
        touchgfx::Image* d = dotAt(i);
        if (i < productCount)
        {
            d->setBitmap(touchgfx::Bitmap((i == subIndex) ? fillBmp : strokeBmp));
            d->setVisible(true);
        }
        else
        {
            d->setVisible(false);
        }
        d->invalidate();
    }
}

void ProduitsScene::renderCurrent()
{
    if (productCount <= 0)
    {
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, nameBuf, ANDON_NAME_LEN);
        touchgfx::Unicode::fromUTF8((const uint8_t*)"", clientBuf, 24);
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, valueBuf, 8);
        touchgfx::Unicode::fromUTF8((const uint8_t*)"", partsBuf, 12);
        valueBig.setColor(AndonColors::severityFg(Severity::Unknown));
        barFill.setColor(AndonColors::severityFg(Severity::Unknown));
        barFill.invalidate();
        barFill.setWidth(0);
        SceneUtil::fitLeft(name);
        SceneUtil::fitLeft(valueBig);
        SceneUtil::fitLeft(parts);
        invalidate();
        renderDots();
        return;
    }

    if (subIndex >= productCount)
    {
        subIndex = 0;
    }
    const ProductInfo& p = products[subIndex];

    touchgfx::Unicode::fromUTF8((const uint8_t*)p.name, nameBuf, ANDON_NAME_LEN);
    SceneUtil::fitLeft(name);

    // Client isn't in the board payload yet — leave it blank for now.
    touchgfx::Unicode::fromUTF8((const uint8_t*)"", clientBuf, 24);
    client.invalidate();

    touchgfx::Unicode::snprintf(valueBuf, 8, "%d.%d",
                                (int)(p.ncRateX10 / 10), (int)(p.ncRateX10 % 10));
    SceneUtil::appendPercent(valueBuf, 8);
    valueBig.setColor(AndonColors::severityFg(p.severity));
    SceneUtil::fitLeft(valueBig);

    touchgfx::Unicode::snprintf(partsBuf, 12, "%d pcs", (int)p.parts);
    SceneUtil::fitLeft(parts);

    int32_t rate = p.ncRateX10 < 0 ? 0 : p.ncRateX10;
    int16_t w = (int16_t)(((int32_t)BAR_MAX_W * rate) / FULLSCALE_X10);
    if (w > BAR_MAX_W) { w = BAR_MAX_W; }
    barFill.setColor(AndonColors::severityFg(p.severity));
    barFill.invalidate();
    barFill.setWidth(w);
    barFill.invalidate();

    renderDots();
}

void ProduitsScene::setBoard(const BoardSnapshot& s)
{
    productCount = (s.valid && s.productCount > 0) ? s.productCount : 0;
    if (productCount > ANDON_MAX_PRODUCTS)
    {
        productCount = ANDON_MAX_PRODUCTS;
    }
    for (int i = 0; i < productCount; ++i)
    {
        products[i] = s.products[i];
    }
    if (subIndex >= productCount)
    {
        subIndex = 0;
    }
    subTick = 0;
    renderCurrent();
}

void ProduitsScene::onEnter()
{
    subIndex = 0;
    subTick = 0;
    renderCurrent();
}

void ProduitsScene::update()
{
    if (productCount <= 1)
    {
        return;
    }
    if (++subTick >= SUB_TICKS)
    {
        subTick = 0;
        subIndex = (subIndex + 1) % productCount;
        renderCurrent();
    }
}

void ProduitsScene::applyTheme()
{
    bg.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BG_DAY_ID, BITMAP_BG_NIGHT_ID)));
    card.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_CARD_GLASS_DAY_ID, BITMAP_CARD_GLASS_NIGHT_ID)));
    barTrack.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BAR_TRACK_DAY_ID, BITMAP_BAR_TRACK_NIGHT_ID)));
    name.setColor(AndonColors::ink());
    client.setColor(AndonColors::inkMuted());
    parts.setColor(AndonColors::inkMuted());
    invalidate();
    renderCurrent();
}
