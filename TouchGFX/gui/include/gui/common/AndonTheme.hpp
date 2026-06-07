#ifndef ANDON_THEME_HPP
#define ANDON_THEME_HPP

#include <stdint.h>

/**
 * Day / night skin for the andon board. One scene system, two looks:
 *   Day   — cream brand world, teal text, light glass.
 *   Night — deep-teal background, light text, glowing numbers (distance look).
 *
 * Colours come from AndonColors (theme-aware); themed art is chosen with
 * Theme::bmp(dayId, nightId). The active theme is global and switchable at
 * runtime (later: from config / a pushed flag).
 */
enum class AndonTheme
{
    Day,
    Night
};

#ifndef ANDON_THEME_DEFAULT
#define ANDON_THEME_DEFAULT AndonTheme::Night
#endif

namespace Theme
{
AndonTheme current();
void       set(AndonTheme t);

inline bool isNight() { return current() == AndonTheme::Night; }

/** Pick the day or night bitmap id for the active theme. */
uint16_t bmp(uint16_t dayId, uint16_t nightId);
}

#endif // ANDON_THEME_HPP
