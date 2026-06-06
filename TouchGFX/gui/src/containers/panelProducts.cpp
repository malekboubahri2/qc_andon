#include <gui/containers/panelProducts.hpp>
#include <gui/common/AndonColors.hpp>

panelProducts::panelProducts()
{
}

void panelProducts::initialize()
{
    panelProductsBase::initialize();

    productsTitle.setColor(AndonColors::ink());
    productsTitle.invalidate();

    setProducts(BoardSnapshot()); // start empty/neutral
}

ProductTile* panelProducts::tileAt(int index)
{
    switch (index)
    {
    case 0:  return &productTile1;   // x=10   (leftmost)
    case 1:  return &productTile2;   // x=127
    case 2:  return &productTile3;   // x=247
    default: return &productTile4;   // x=364  (rightmost)
    }
}

void panelProducts::setProducts(const BoardSnapshot& s)
{
    for (int i = 0; i < ANDON_MAX_PRODUCTS; ++i)
    {
        if (s.valid && i < s.productCount)
        {
            tileAt(i)->setProduct(s.products[i]);
        }
        else
        {
            tileAt(i)->setEmpty();
        }
    }
}
