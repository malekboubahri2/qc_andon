#ifndef ANDON_COLORS_HPP
#define ANDON_COLORS_HPP

#include <touchgfx/Color.hpp>
#include <gui/common/BoardTypes.hpp>

/**
 * PMP brand palette for the andon board — the single source is the dashboard's
 * docs/dashboard/visual_identity.md ("industrial luxury": deep teal + scarce
 * gold on a warm cream background). Tokens here mirror those exactly.
 *
 * Severity maps to the muted semantic colours (success/warning/danger) — no
 * fire-engine reds, no alarm yellows — with a neutral ink-muted grey for
 * "no data yet". Tile tints are soft washes of those colours over white.
 *
 * Colours are applied in code (the Designer only sets static colours):
 * Box::setColor, TextArea::setColor, the Circle painter, etc.
 */
namespace AndonColors
{
using touchgfx::colortype;
using touchgfx::Color;

// ── Brand / surfaces / text (visual_identity.md tokens) ──────────────────────
inline colortype brand()     { return Color::getColorFromRGB(0x1A, 0x55, 0x60); } // brand / ink-heading
inline colortype brandDark() { return Color::getColorFromRGB(0x13, 0x43, 0x49); }
inline colortype accent()    { return Color::getColorFromRGB(0xD4, 0xB7, 0x65); } // gold (scarce)
inline colortype cream()     { return Color::getColorFromRGB(0xFA, 0xEE, 0xE3); } // page background
inline colortype creamSub()  { return Color::getColorFromRGB(0xF5, 0xE8, 0xDC); } // tracks / dividers / neutral tint
inline colortype ink()       { return Color::getColorFromRGB(0x1A, 0x55, 0x60); } // headings/labels = brand teal
inline colortype inkBody()   { return Color::getColorFromRGB(0x2D, 0x2D, 0x2D); } // body text
inline colortype inkMuted()  { return Color::getColorFromRGB(0x6B, 0x6B, 0x6B); } // captions / timestamps
inline colortype info()      { return Color::getColorFromRGB(0x3E, 0x7B, 0x86); } // informational (e.g. connecting)

// ── Severity foreground (value text, bar fill, connection dot) ───────────────
inline colortype good()     { return Color::getColorFromRGB(0x2E, 0x7D, 0x5B); } // success
inline colortype moderate() { return Color::getColorFromRGB(0xC8, 0x92, 0x38); } // warning
inline colortype critical() { return Color::getColorFromRGB(0xB8, 0x45, 0x45); } // danger
inline colortype unknown()  { return Color::getColorFromRGB(0x6B, 0x6B, 0x6B); } // ink-muted (neutral)

// ── Severity tile tint (soft wash of the semantic colour over white) ─────────
inline colortype goodBg()     { return Color::getColorFromRGB(0xD9, 0xE8, 0xE2); }
inline colortype moderateBg() { return Color::getColorFromRGB(0xF5, 0xEB, 0xDB); }
inline colortype criticalBg() { return Color::getColorFromRGB(0xF2, 0xDE, 0xDE); }
inline colortype unknownBg()  { return Color::getColorFromRGB(0xF5, 0xE8, 0xDC); } // cream-subtle

/** Foreground colour for a severity (value text / bar fill / dot). */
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

/** Soft tile-background tint for a severity. */
inline colortype severityBg(Severity s)
{
    switch (s)
    {
    case Severity::Good:     return goodBg();
    case Severity::Moderate: return moderateBg();
    case Severity::Critical: return criticalBg();
    case Severity::Unknown:  // fall through
    default:                 return unknownBg();
    }
}

} // namespace AndonColors

#endif // ANDON_COLORS_HPP
