#include <gui/common/AndonTheme.hpp>

namespace Theme
{
static AndonTheme g_theme = ANDON_THEME_DEFAULT;

AndonTheme current()
{
    return g_theme;
}

void set(AndonTheme t)
{
    g_theme = t;
}

uint16_t bmp(uint16_t dayId, uint16_t nightId)
{
    return (g_theme == AndonTheme::Night) ? nightId : dayId;
}
}
