#ifndef ANDON_SCENE_UTIL_HPP
#define ANDON_SCENE_UTIL_HPP

#include <touchgfx/widgets/TextArea.hpp>
#include <touchgfx/Unicode.hpp>

/**
 * Text helpers. TextArea clips to its width/height, so dynamic text needs the
 * widget resized to fit or it vanishes. These resize-to-fit and then optionally
 * re-anchor, so text shows regardless of the Designer widget size or alignment.
 */
namespace SceneUtil
{
/** Fit the widget to its text and centre it horizontally at centerX. */
inline void centerH(touchgfx::TextArea& ta, int16_t centerX)
{
    ta.invalidate();                       // old rect
    ta.resizeToCurrentText();
    ta.setX((int16_t)(centerX - ta.getWidth() / 2));
    ta.invalidate();                       // new rect
}

/** Fit the widget to its text, keeping its left edge (left-anchored). */
inline void fitLeft(touchgfx::TextArea& ta)
{
    ta.invalidate();
    ta.resizeToCurrentText();
    ta.invalidate();
}

/** Append " %" to an already-formatted Unicode buffer, robustly (does not rely
 *  on Unicode::snprintf supporting "%%"). The font still needs the '%' glyph
 *  (0x25) in the typed text's wildcard range. */
inline void appendPercent(touchgfx::Unicode::UnicodeChar* buf, uint16_t cap)
{
    uint16_t n = touchgfx::Unicode::strlen(buf);
    if ((uint16_t)(n + 2) < cap)
    {
        buf[n]     = (touchgfx::Unicode::UnicodeChar)' ';
        buf[n + 1] = (touchgfx::Unicode::UnicodeChar)'%';
        buf[n + 2] = (touchgfx::Unicode::UnicodeChar)0;
    }
}
}

#endif // ANDON_SCENE_UTIL_HPP
