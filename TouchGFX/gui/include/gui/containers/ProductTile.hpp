#ifndef PRODUCTTILE_HPP
#define PRODUCTTILE_HPP

#include <gui_generated/containers/ProductTileBase.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

class ProductTile : public ProductTileBase
{
public:
    ProductTile();
    virtual ~ProductTile() {}

    virtual void initialize();

    /** Populate from a product (name, parts, NC%, severity) and colour it.
     *  Auto-pulses when the tile transitions into Critical. */
    void setProduct(const ProductInfo& p);

    /** Neutral "no data" look for an unused slot or the boot state. */
    void setEmpty();

private:
    void applySeverity(Severity s);
    void pulse();

    touchgfx::Unicode::UnicodeChar ncBuffer[8];
    touchgfx::Unicode::UnicodeChar partsBuffer[12];
    Severity lastSeverity;
};

#endif // PRODUCTTILE_HPP
