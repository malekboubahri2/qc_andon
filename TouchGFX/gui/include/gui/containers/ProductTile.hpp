#ifndef PRODUCTTILE_HPP
#define PRODUCTTILE_HPP

#include <gui_generated/containers/ProductTileBase.hpp>

class ProductTile : public ProductTileBase
{
public:
    ProductTile();
    virtual ~ProductTile() {}

    virtual void initialize();
protected:
};

#endif // PRODUCTTILE_HPP
