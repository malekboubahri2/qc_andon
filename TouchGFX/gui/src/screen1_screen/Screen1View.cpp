#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/common/AndonColors.hpp>

namespace
{
const uint32_t TICKS_PER_SEC = 60u;
const uint32_t ROTATE_TICKS  = 8u * TICKS_PER_SEC;   // swap panels every ~8 s
const char* const PLACEHOLDER = "\xE2\x80\x94";       // UTF-8 em dash "—"
}

Screen1View::Screen1View()
    : screenState(ScreenState::Boot),
      showingProducts(true),
      rotateCounter(0),
      secondCounter(0),
      clockSecAccum(0),
      secondsSinceUpdate(0),
      minutesOfDay(8u * 60u)   // 08:00 demo seed
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    // The screen-level wildcard texts have no generated buffers — wire ours.
    tauxNcValue.setWildcard(tauxNcBuf);
    partsCount.setWildcard1(partsWc1Buf);
    partsCount.setWildcard2(partsWc2Buf);
    updatedAgo.setWildcard(updatedBuf);
    clock.setWildcard(clockBuf);

    applyStaticTheme();
    showProducts(true);

    // Neutral until the first snapshot arrives.
    updateBoard(BoardSnapshot());
    refreshClockAndAge();
    setScreenState(ScreenState::Boot);
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::applyStaticTheme()
{
    tauxNcLabel.setColor(AndonColors::ink());
    partsCount.setColor(AndonColors::inkMuted());
    updatedAgo.setColor(AndonColors::inkMuted());
    clock.setColor(AndonColors::inkMuted());
    loadingText.setColor(AndonColors::ink());

    tauxNcLabel.invalidate();
    partsCount.invalidate();
    updatedAgo.invalidate();
    clock.invalidate();
    loadingText.invalidate();
}

void Screen1View::showProducts(bool products)
{
    showingProducts = products;
    panelProducts1.setVisible(products);
    panelDefects1.setVisible(!products);
    panelProducts1.invalidate();
    panelDefects1.invalidate();
}

void Screen1View::updateBoard(const BoardSnapshot& s)
{
    if (s.valid)
    {
        touchgfx::Unicode::snprintf(tauxNcBuf, 8, "%d.%d %%",
                                    (int)(s.ncRateX10 / 10), (int)(s.ncRateX10 % 10));
        tauxNcValue.setColor(AndonColors::severityFg(s.globalSeverity));
        touchgfx::Unicode::snprintf(partsWc1Buf, 8, "%d", (int)s.inspectedParts);
        touchgfx::Unicode::snprintf(partsWc2Buf, 8, "%d", (int)s.ncParts);
    }
    else
    {
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, tauxNcBuf, 8);
        tauxNcValue.setColor(AndonColors::unknown());
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, partsWc1Buf, 8);
        touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, partsWc2Buf, 8);
    }
    tauxNcValue.resizeToCurrentText();
    tauxNcValue.invalidate();
    partsCount.invalidate();

    panelProducts1.setProducts(s);
    panelDefects1.setDefects(s);

    secondsSinceUpdate = 0;
    refreshClockAndAge();
}

void Screen1View::setScreenState(ScreenState st)
{
    screenState = st;

    const bool showOverlay = (st == ScreenState::Boot) || (st == ScreenState::Connecting);
    loadingOverlay.setVisible(showOverlay);
    loadingOverlay.invalidate();

    touchgfx::colortype dot;
    switch (st)
    {
    case ScreenState::Live:    dot = AndonColors::good();     break;
    case ScreenState::Stale:   dot = AndonColors::moderate(); break;
    case ScreenState::Offline: dot = AndonColors::critical(); break;
    case ScreenState::Boot:    // fall through
    case ScreenState::Connecting:
    default:                   dot = AndonColors::info();     break;
    }
    connDotPainter.setColor(dot);
    connDot.invalidate();
}

void Screen1View::handleTickEvent()
{
    // Rotate the body between products and defects only while data is on screen.
    if (screenState == ScreenState::Live || screenState == ScreenState::Stale)
    {
        if (++rotateCounter >= ROTATE_TICKS)
        {
            rotateCounter = 0;
            showProducts(!showingProducts);
        }
    }
    else
    {
        rotateCounter = 0;
    }

    // Once-per-second housekeeping: freshness label + demo clock.
    if (++secondCounter >= TICKS_PER_SEC)
    {
        secondCounter = 0;
        secondsSinceUpdate++;
        if (++clockSecAccum >= 60u)
        {
            clockSecAccum = 0;
            minutesOfDay = (minutesOfDay + 1u) % (24u * 60u);
        }
        refreshClockAndAge();
    }
}

void Screen1View::refreshClockAndAge()
{
    touchgfx::Unicode::snprintf(clockBuf, 8, "%02d:%02d",
                                (int)(minutesOfDay / 60u), (int)(minutesOfDay % 60u));
    clock.invalidate();

    touchgfx::Unicode::snprintf(updatedBuf, 16, "MAJ %ds", (int)secondsSinceUpdate);
    updatedAgo.invalidate();
}
