#include <gui/containers/DefectBar.hpp>
#include <gui/common/AndonColors.hpp>
#include <touchgfx/EasingEquations.hpp>

/* Full width of the ratio track (barTrack/barFill are 313 px wide). */
static const int16_t BAR_FULL_WIDTH = 313;

static const char* const PLACEHOLDER = "\xE2\x80\x94"; // UTF-8 em dash "—"

DefectBar::DefectBar()
    : lastSeverity(Severity::Unknown)
{
}

void DefectBar::initialize()
{
    DefectBarBase::initialize();

    // barPct is a wildcard text without a generated buffer; barLabel already
    // has barLabelBuffer wired by the base.
    barPct.setWildcard(pctBuffer);

    barTrack.setColor(AndonColors::creamSub());
    barTrack.invalidate();

    setEmpty();
}

void DefectBar::setDefect(const DefectInfo& d)
{
    touchgfx::Unicode::fromUTF8((const uint8_t*)d.label, barLabelBuffer, BARLABEL_SIZE);
    barLabel.resizeToCurrentText();
    barLabel.invalidate();

    touchgfx::Unicode::snprintf(pctBuffer, 8, "%d %%", (int)(d.ratioX10 / 10));
    barPct.invalidate();

    setFillRatio(d.ratioX10);
    applySeverity(d.severity);

    if (d.severity == Severity::Critical && lastSeverity != Severity::Critical)
    {
        pulse();
    }
    lastSeverity = d.severity;
}

void DefectBar::setEmpty()
{
    touchgfx::Unicode::fromUTF8((const uint8_t*)"", barLabelBuffer, BARLABEL_SIZE);
    barLabel.resizeToCurrentText();
    barLabel.invalidate();

    touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, pctBuffer, 8);
    barPct.invalidate();

    setFillRatio(0);
    applySeverity(Severity::Unknown);
    lastSeverity = Severity::Unknown;
}

void DefectBar::setFillRatio(int32_t ratioX10)
{
    if (ratioX10 < 0)    { ratioX10 = 0; }
    if (ratioX10 > 1000) { ratioX10 = 1000; }

    int16_t w = (int16_t)(((int32_t)BAR_FULL_WIDTH * ratioX10) / 1000);

    barFill.invalidate();          // old rect
    barFill.setWidth(w);
    barFill.invalidate();          // new rect
}

void DefectBar::applySeverity(Severity s)
{
    barFill.setColor(AndonColors::severityFg(s));
    barPct.setColor(AndonColors::severityFg(s));
    barFill.invalidate();
    barPct.invalidate();
}

void DefectBar::pulse()
{
    barPulse.setColor(AndonColors::critical());
    barPulse.setAlpha(80);
    barPulse.invalidate();
    barPulse.startFadeAnimation(0, 20, touchgfx::EasingEquations::cubicEaseOut);
}
