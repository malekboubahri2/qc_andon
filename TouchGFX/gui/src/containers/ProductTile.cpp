#include <gui/containers/ProductTile.hpp>
#include <gui/common/AndonColors.hpp>
#include <touchgfx/EasingEquations.hpp>

/* UTF-8 em dash "—" used as the no-data placeholder. The tile fonts must
 * include U+2014 (along with the French accents for product names). */
static const char* const PLACEHOLDER = "\xE2\x80\x94";

ProductTile::ProductTile()
    : lastSeverity(Severity::Unknown)
{
}

void ProductTile::initialize()
{
    ProductTileBase::initialize();

    // tileNc / tileParts are wildcard texts without a generated buffer; give
    // them one. tileName already has tileNameBuffer wired by the base.
    tileNc.setWildcard(ncBuffer);
    tileParts.setWildcard(partsBuffer);

    tileName.setColor(AndonColors::ink());
    tileParts.setColor(AndonColors::inkMuted());

    setEmpty();
}

void ProductTile::setProduct(const ProductInfo& p)
{
    touchgfx::Unicode::fromUTF8((const uint8_t*)p.name, tileNameBuffer, TILENAME_SIZE);
    tileName.resizeToCurrentText();
    tileName.invalidate();

    touchgfx::Unicode::snprintf(ncBuffer, 8, "%d.%d %%",
                                (int)(p.ncRateX10 / 10), (int)(p.ncRateX10 % 10));
    tileNc.invalidate();

    touchgfx::Unicode::snprintf(partsBuffer, 12, "%d pcs", (int)p.parts);
    tileParts.invalidate();

    applySeverity(p.severity);

    if (p.severity == Severity::Critical && lastSeverity != Severity::Critical)
    {
        pulse();
    }
    lastSeverity = p.severity;
}

void ProductTile::setEmpty()
{
    touchgfx::Unicode::fromUTF8((const uint8_t*)"", tileNameBuffer, TILENAME_SIZE);
    tileName.resizeToCurrentText();
    tileName.invalidate();

    touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, ncBuffer, 8);
    tileNc.invalidate();
    touchgfx::Unicode::fromUTF8((const uint8_t*)PLACEHOLDER, partsBuffer, 12);
    tileParts.invalidate();

    applySeverity(Severity::Unknown);
    lastSeverity = Severity::Unknown;
}

void ProductTile::applySeverity(Severity s)
{
    tileBg.setColor(AndonColors::severityBg(s));
    tileNc.setColor(AndonColors::severityFg(s));
    tileBg.invalidate();
    tileNc.invalidate();
}

void ProductTile::pulse()
{
    tilePulse.setColor(AndonColors::critical());
    tilePulse.setAlpha(90);
    tilePulse.invalidate();
    tilePulse.startFadeAnimation(0, 20, touchgfx::EasingEquations::cubicEaseOut);
}
