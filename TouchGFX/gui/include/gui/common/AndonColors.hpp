#ifndef ANDON_COLORS_HPP
#define ANDON_COLORS_HPP

#include <touchgfx/Color.hpp>
#include <gui/common/BoardTypes.hpp>
#include <gui/common/AndonTheme.hpp>

/**
 * PMP brand palette for the andon board, theme-aware (day / night).
 *
 * The single source for the brand tokens is the dashboard's
 * docs/dashboard/visual_identity.md ("industrial luxury": deep teal + scarce
 * gold on a warm cream background). Day uses those directly; night flips
 * text/surfaces for a dark, glowing wall look and brightens the severity
 * colours so they pop on dark.
 *
 * Severity maps to the muted semantic colours (success / warning / danger) with
 * a neutral grey for "no data yet". Colours are applied in code (the Designer
 * only sets static colours): Box::setColor, TextArea::setColor, Circle painter.
 */
namespace AndonColors
{
using touchgfx::colortype;
using touchgfx::Color;

// ── Brand / surfaces / text (day | night) ───────────────────────────────────
inline colortype brand()    { return Color::getColorFromRGB(0x1A, 0x55, 0x60); }
inline colortype accent()   { return Theme::isNight() ? Color::getColorFromRGB(0xE4, 0xCD, 0x8B)
                                                       : Color::getColorFromRGB(0xD4, 0xB7, 0x65); }
/** Primary text/labels: teal on cream (day), warm cream on deep teal (night). */
inline colortype ink()      { return Theme::isNight() ? Color::getColorFromRGB(0xFA, 0xEE, 0xE3)
                                                       : Color::getColorFromRGB(0x1A, 0x55, 0x60); }
/** Secondary text. */
inline colortype inkMuted() { return Theme::isNight() ? Color::getColorFromRGB(0x9F, 0xB4, 0xB1)
                                                       : Color::getColorFromRGB(0x6B, 0x6B, 0x6B); }
/** Neutral track / divider fill. */
inline colortype track()    { return Theme::isNight() ? Color::getColorFromRGB(0x1B, 0x4A, 0x52)
                                                       : Color::getColorFromRGB(0xF5, 0xE8, 0xDC); }
/** Scene background base colour (matches bg_day / bg_night art) — used for the
 *  fade-through-background transition curtain. */
inline colortype surface()  { return Theme::isNight() ? Color::getColorFromRGB(0x0E, 0x35, 0x3C)
                                                       : Color::getColorFromRGB(0xFA, 0xEE, 0xE3); }

// ── Severity foreground (value text, gauge arc, bar fill, dot) ───────────────
inline colortype good()     { return Theme::isNight() ? Color::getColorFromRGB(0x3C, 0xB5, 0x84)
                                                       : Color::getColorFromRGB(0x2E, 0x7D, 0x5B); }
inline colortype moderate() { return Theme::isNight() ? Color::getColorFromRGB(0xE6, 0xA6, 0x40)
                                                       : Color::getColorFromRGB(0xC8, 0x92, 0x38); }
inline colortype critical() { return Theme::isNight() ? Color::getColorFromRGB(0xDD, 0x5E, 0x5E)
                                                       : Color::getColorFromRGB(0xB8, 0x45, 0x45); }
inline colortype unknown()  { return Theme::isNight() ? Color::getColorFromRGB(0x7E, 0x90, 0x8D)
                                                       : Color::getColorFromRGB(0x6B, 0x6B, 0x6B); }

/** Foreground colour for a severity (value text / gauge arc / bar fill / dot). */
inline colortype severityFg(Severity s)
{
    switch (s)
    {
    case Severity::Good:     return good();
    case Severity::Moderate: return moderate();
    case Severity::Critical: return critical();
    case Severity::Unknown:  // fall through
    default:                 return unknown();
    }
}

// ── Compatibility shims (used by the soon-retired single-screen UI) ──────────
// Removed once the old Screen1 layout + ProductTile/DefectBar/panels are gone.
inline colortype creamSub() { return track(); }
inline colortype info()     { return Color::getColorFromRGB(0x3E, 0x7B, 0x86); }
inline colortype severityBg(Severity s)
{
    switch (s)
    {
    case Severity::Good:     return Color::getColorFromRGB(0xD9, 0xE8, 0xE2);
    case Severity::Moderate: return Color::getColorFromRGB(0xF5, 0xEB, 0xDB);
    case Severity::Critical: return Color::getColorFromRGB(0xF2, 0xDE, 0xDE);
    case Severity::Unknown:  // fall through
    default:                 return Color::getColorFromRGB(0xF5, 0xE8, 0xDC);
    }
}

} // namespace AndonColors

#endif // ANDON_COLORS_HPP
