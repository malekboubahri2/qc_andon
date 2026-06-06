#ifndef ANDON_COLORS_HPP
#define ANDON_COLORS_HPP

#include <touchgfx/Color.hpp>
#include <gui/common/BoardTypes.hpp>

/**
 * Brand-aligned palette for the andon board and the severity colour mapping.
 *
 * Charter: light-cream background (the PMP logo background), PMP teal for text
 * and labels, gold accent. Severity colours are tuned to read clearly from a
 * distance while still sitting in the same warm family as the brand — a
 * teal-leaning green, a warm amber, and a soft brick red, plus a neutral taupe
 * for "no data yet".
 *
 * Colours are applied in code (the TouchGFX Designer only sets static colours):
 * Box::setColor, TextArea::setColor, the Circle painter, etc.
 */
namespace AndonColors
{
using touchgfx::colortype;
using touchgfx::Color;

// ── Brand ────────────────────────────────────────────────────────────────────
inline colortype ink()      { return Color::getColorFromRGB(0x1A, 0x55, 0x60); } // PMP teal — headings/labels
inline colortype inkMuted() { return Color::getColorFromRGB(0x7C, 0x86, 0x83); } // muted teal-grey — secondary text
inline colortype cream()    { return Color::getColorFromRGB(0xF6, 0xEE, 0xE1); } // background
inline colortype creamSub() { return Color::getColorFromRGB(0xEA, 0xDD, 0xCB); } // bar tracks / dividers
inline colortype accent()   { return Color::getColorFromRGB(0xD4, 0xB7, 0x65); } // gold

// ── Severity foreground (value text, bar fill, connection dot) ───────────────
inline colortype good()     { return Color::getColorFromRGB(0x2F, 0x9E, 0x6B); }
inline colortype moderate() { return Color::getColorFromRGB(0xE0, 0x8A, 0x1E); }
inline colortype critical() { return Color::getColorFromRGB(0xC2, 0x3B, 0x33); }
inline colortype unknown()  { return Color::getColorFromRGB(0xA9, 0x9F, 0x8E); }

// ── Severity tile tint (soft background behind a product tile) ───────────────
inline colortype goodBg()     { return Color::getColorFromRGB(0xE2, 0xF0, 0xE8); }
inline colortype moderateBg() { return Color::getColorFromRGB(0xF7, 0xEB, 0xD3); }
inline colortype criticalBg() { return Color::getColorFromRGB(0xF6, 0xE0, 0xDC); }
inline colortype unknownBg()  { return Color::getColorFromRGB(0xEC, 0xE5, 0xD8); }

/** Foreground colour for a severity (text / bar fill / dot). */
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
