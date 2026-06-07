#include <gui/containers/DefautsScene.hpp>
#include <gui/common/AndonColors.hpp>
#include <gui/common/AndonTheme.hpp>
#include <gui/scenes/SceneUtil.hpp>
#include <images/BitmapDatabase.hpp>
#include <stdio.h>

namespace
{
const char* const PLACEHOLDER = "\xE2\x80\x94"; // em dash
}

DefautsScene::DefautsScene()
    : sev(Severity::Unknown)
{
}

void DefautsScene::initialize()
{
    DefautsSceneBase::initialize();

    // Resize/centre the arc onto the small ring (Designer leaves it small).
    // Ring centre = ringShell (174,70) + 66 = (240,136).
    ringArc.setPosition(174, 70, 132, 132);
    ringArc.setCenter(66.0f, 66.0f);
    ringArc.setRadius(52.0f);
    ringArc.setLineWidth(12.0f);
    ringArc.setArc(0, 0);

    name.setWildcard(nameBuf);
    ratioBig.setWildcard(ratioBuf);
    occ.setWildcard(occBuf);
    runnerUps.setWildcard(runnerBuf);

    applyTheme();
    showEmpty();
}

void DefautsScene::showEmpty()
{
    sev = Severity::Unknown;
    touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, nameBuf, 28);
    touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, ratioBuf, 8);
    touchgfx::Unicode::fromUTF8((const uint8_t*)"", occBuf, 20);
    touchgfx::Unicode::fromUTF8((const uint8_t*)"", runnerBuf, 48);
    ringArc.setArc(0, 0);
    ratioBig.setColor(AndonColors::severityFg(sev));
    ringArcPainter.setColor(AndonColors::severityFg(sev));
    SceneUtil::centerH(name, 240);
    SceneUtil::centerH(ratioBig, 240);
    SceneUtil::centerH(occ, 240);
    SceneUtil::centerH(runnerUps, 240);
    invalidate();
}

void DefautsScene::setBoard(const BoardSnapshot& s)
{
    if (!s.valid || s.defectCount <= 0)
    {
        showEmpty();
        return;
    }

    const DefectInfo& top = s.defects[0];
    sev = top.severity;

    touchgfx::Unicode::fromUTF8((const uint8_t*)top.label, nameBuf, 28);
    SceneUtil::centerH(name, 240);

    touchgfx::Unicode::snprintf(ratioBuf, 8, "%d", (int)(top.ratioX10 / 10));
    SceneUtil::appendPercent(ratioBuf, 8);
    ratioBig.setColor(AndonColors::severityFg(sev));
    SceneUtil::centerH(ratioBig, 240);

    touchgfx::Unicode::snprintf(occBuf, 20, "%d occurrences", (int)top.count);
    SceneUtil::centerH(occ, 240);

    // Runner-ups: "label 20%  ·  label 12%"
    char tmp[64];
    int n = 0;
    tmp[0] = '\0';
    for (int i = 1; i < s.defectCount && i < 3; ++i)
    {
        if (n > 0)
        {
            int r = snprintf(tmp + n, sizeof(tmp) - n, "  \xC2\xB7  ");
            if (r > 0) { n += r; }
        }
        int r = snprintf(tmp + n, sizeof(tmp) - n, "%s %d%%",
                         s.defects[i].label, (int)(s.defects[i].ratioX10 / 10));
        if (r > 0) { n += r; }
    }
    touchgfx::Unicode::fromUTF8((const uint8_t*)tmp, runnerBuf, 48);
    SceneUtil::centerH(runnerUps, 240);

    // Ratio ring: full circle at 100% share.
    int32_t span = (int32_t)(((int64_t)360 * top.ratioX10) / 1000);
    if (span > 360) { span = 360; }
    ringArcPainter.setColor(AndonColors::severityFg(sev));
    ringArc.setArc(0, (int)span);
    ringArc.invalidate();
}

void DefautsScene::applyTheme()
{
    bg.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_BG_DAY_ID, BITMAP_BG_NIGHT_ID)));
    ringShell.setBitmap(touchgfx::Bitmap(Theme::bmp(BITMAP_RING_SMALL_SHELL_DAY_ID,
                                                    BITMAP_RING_SMALL_SHELL_NIGHT_ID)));
    name.setColor(AndonColors::ink());
    occ.setColor(AndonColors::inkMuted());
    runnerUps.setColor(AndonColors::inkMuted());
    ratioBig.setColor(AndonColors::severityFg(sev));
    ringArcPainter.setColor(AndonColors::severityFg(sev));
    invalidate();
}
