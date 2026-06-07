#include <gui/containers/BootScene.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <images/BitmapDatabase.hpp>

namespace
{
const uint32_t PULSE_PERIOD = 120;  // ~2 s breathe
const uint8_t  ALPHA_MIN    = 60;
const uint8_t  ALPHA_MAX    = 255;
}

BootScene::BootScene()
    : pulseTick(0)
{
}

void BootScene::initialize()
{
    BootSceneBase::initialize();
    logo.setBitmap(touchgfx::Bitmap(BITMAP_LOGO_MARK_ID));
    applyTheme();
}

void BootScene::onEnter()
{
    pulseTick = 0;
}

void BootScene::update()
{
    pulseTick = (pulseTick + 1) % PULSE_PERIOD;
    const uint32_t half = PULSE_PERIOD / 2;
    uint32_t t = (pulseTick < half) ? pulseTick : (PULSE_PERIOD - pulseTick);
    uint8_t a = (uint8_t)(ALPHA_MIN + ((uint32_t)(ALPHA_MAX - ALPHA_MIN) * t) / half);
    pulseDot.setAlpha(a);
    pulseDot.invalidate();
}

void BootScene::applyTheme()
{
    bg.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BG_DAY_ID, BITMAP_BG_NIGHT_ID)));
    connecting.setColor(AndonColors::ink());
    pulseDot.setColor(AndonColors::accent());
    invalidate();
}
