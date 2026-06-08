#include <gui/containers/PulseScene.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <gui/scenes/SceneUtil.hpp>
#include <images/BitmapDatabase.hpp>

namespace
{
// NC rate that fills the ring completely (percent x10). 100% -> the arc
// coverage is proportional to the NC rate.
const int32_t FULLSCALE_X10 = 1000;
// Where the arc begins. TouchGFX Circle angles: 0 = 12 o'clock, clockwise. The
// fill starts at the left (9 o'clock = 270) and sweeps clockwise from there.
const int START_ANGLE = 270;
const char* const PLACEHOLDER = "\xE2\x80\x94"; // em dash

uint16_t glowBitmap(Severity s)
{
    switch (s)
    {
    case Severity::Good:     return BITMAP_GAUGE_GLOW_GOOD_ID;
    case Severity::Moderate: return BITMAP_GAUGE_GLOW_MODERATE_ID;
    case Severity::Critical: return BITMAP_GAUGE_GLOW_CRITICAL_ID;
    case Severity::Unknown:  // fall through
    default:                 return BITMAP_GAUGE_GLOW_UNKNOWN_ID;
    }
}
}

PulseScene::PulseScene()
    : targetX10(0), displayX10(0), inspected(0), ncParts(0),
      sev(Severity::Unknown), haveData(false)
{
}

void PulseScene::initialize()
{
    PulseSceneBase::initialize();

    // Resize/centre the arc to cover the gauge (the Designer leaves it small).
    // Gauge centre is the shell centre: (120,16) + 120 = (240,136).
    circle1.setPosition(120, 16, 240, 240);
    circle1.setCenter(120.0f, 120.0f);
    circle1.setRadius(96.0f);
    circle1.setLineWidth(18.0f);
    circle1.setArc(START_ANGLE, START_ANGLE);

    // Keep just the code-drawn arc — the shell/glow art isn't centred on it.
    shell.setVisible(false);
    glow.setVisible(false);

    valueText.setWildcard(valueBuf);
    meta.setWildcard1(metaBuf1);
    meta.setWildcard2(metaBuf2);

    applyTheme();
    setBoard(BoardSnapshot()); // neutral until data
}

void PulseScene::renderValue(int rateX10)
{
    if (rateX10 < 0)
    {
        rateX10 = 0;
    }
    touchgfx::Unicode::snprintf(valueBuf, 8, "%d.%d",
                                (int)(rateX10 / 10), (int)(rateX10 % 10));
    SceneUtil::appendPercent(valueBuf, 8);
    SceneUtil::centerH(valueText, 240);

    int32_t span = (int32_t)(((int64_t)360 * rateX10) / FULLSCALE_X10);
    if (span > 360) { span = 360; }
    circle1.setArc(START_ANGLE, START_ANGLE + (int)span);
    circle1.invalidate();
}

void PulseScene::applySeverity()
{
    glow.setBitmap(touchgfx::Bitmap(glowBitmap(sev)));
    glow.invalidate();

    const touchgfx::colortype c = AndonColors::severityFg(sev);
    circle1Painter.setColor(c);
    valueText.setColor(c);
    circle1.invalidate();
    valueText.invalidate();
}

void PulseScene::applyTheme()
{
    bg.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BG_DAY_ID, BITMAP_BG_NIGHT_ID)));
    shell.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_GAUGE_SHELL_DAY_ID, BITMAP_GAUGE_SHELL_NIGHT_ID)));
    valueLabel.setColor(AndonColors::ink());
    meta.setColor(AndonColors::inkMuted());
    bg.invalidate();
    shell.invalidate();
    valueLabel.invalidate();
    meta.invalidate();
    applySeverity();
}

void PulseScene::setBoard(const BoardSnapshot& s)
{
    haveData = s.valid;
    if (s.valid)
    {
        targetX10 = s.ncRateX10;
        sev       = s.globalSeverity;
        inspected = s.inspectedParts;
        ncParts   = s.ncParts;
        touchgfx::Unicode::snprintf(metaBuf1, 8, "%d", (int)inspected);
        touchgfx::Unicode::snprintf(metaBuf2, 8, "%d", (int)ncParts);
    }
    else
    {
        targetX10 = 0;
        sev       = Severity::Unknown;
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, metaBuf1, 8);
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, metaBuf2, 8);
    }
    SceneUtil::centerH(meta, 240);

    applySeverity();
    displayX10 = targetX10;
    renderValue(displayX10);
}

void PulseScene::onEnter()
{
    // Count the hero number up from zero each time the scene arrives.
    displayX10 = 0;
    renderValue(0);
}

void PulseScene::update()
{
    if (displayX10 != targetX10)
    {
        int32_t diff = targetX10 - displayX10;
        displayX10 += (diff > 0) ? (diff + 4) / 5 : (diff - 4) / 5;
        if ((diff > 0 && displayX10 > targetX10) ||
            (diff < 0 && displayX10 < targetX10))
        {
            displayX10 = targetX10;
        }
        renderValue(displayX10);
    }
}
