#include <gui/containers/AlerteScene.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <gui/scenes/SceneUtil.hpp>
#include <images/BitmapDatabase.hpp>

namespace
{
const uint32_t PULSE_PERIOD = 90;   // ~1.5 s throb
const uint8_t  ALPHA_MIN    = 110;
const uint8_t  ALPHA_MAX    = 255;
const char* const PLACEHOLDER = "\xE2\x80\x94";
}

AlerteScene::AlerteScene()
    : pulseTick(0)
{
}

void AlerteScene::initialize()
{
    AlerteSceneBase::initialize();

    vignette.setBitmap(touchgfx::Bitmap(BITMAP_ALERT_VIGNETTE_ID));
    icon.setBitmap(touchgfx::Bitmap(BITMAP_ICON_ALERT_ID));

    critName.setWildcard(nameBuf);
    critValue.setWildcard(valueBuf);

    applyTheme();
    setBoard(BoardSnapshot());
}

void AlerteScene::setBoard(const BoardSnapshot& s)
{
    // Pick the worst critical item: the highest-NC critical product, else the
    // global rate if it is the one that is Critical.
    const char* itemName = "TAUX NC";
    int32_t itemX10 = s.valid ? s.ncRateX10 : 0;
    int32_t worst = -1;

    if (s.valid)
    {
        for (int i = 0; i < s.productCount && i < ANDON_MAX_PRODUCTS; ++i)
        {
            if (s.products[i].severity == Severity::Critical &&
                s.products[i].ncRateX10 > worst)
            {
                worst = s.products[i].ncRateX10;
                itemName = s.products[i].name;
                itemX10 = s.products[i].ncRateX10;
            }
        }
    }

    touchgfx::Unicode::fromUTF8((const uint8_t*)itemName, nameBuf, ANDON_NAME_LEN);
    SceneUtil::centerH(critName, 240);

    if (s.valid)
    {
        touchgfx::Unicode::snprintf(valueBuf, 8, "%d.%d",
                                    (int)(itemX10 / 10), (int)(itemX10 % 10));
        SceneUtil::appendPercent(valueBuf, 8);
    }
    else
    {
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, valueBuf, 8);
    }
    SceneUtil::centerH(critValue, 240);
}

void AlerteScene::onEnter()
{
    pulseTick = 0;
}

void AlerteScene::update()
{
    pulseTick = (pulseTick + 1) % PULSE_PERIOD;
    const uint32_t half = PULSE_PERIOD / 2;
    uint32_t t = (pulseTick < half) ? pulseTick : (PULSE_PERIOD - pulseTick);
    uint8_t a = (uint8_t)(ALPHA_MIN + ((uint32_t)(ALPHA_MAX - ALPHA_MIN) * t) / half);
    vignette.setAlpha(a);
    vignette.invalidate();
}

void AlerteScene::applyTheme()
{
    bg.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BG_DAY_ID, BITMAP_BG_NIGHT_ID)));
    const touchgfx::colortype c = AndonColors::critical();
    critLabel.setColor(c);
    critName.setColor(AndonColors::ink());
    critValue.setColor(c);
    invalidate();
}
