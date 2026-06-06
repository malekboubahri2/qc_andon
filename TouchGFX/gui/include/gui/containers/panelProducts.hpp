#ifndef PANELPRODUCTS_HPP
#define PANELPRODUCTS_HPP

#include <gui_generated/containers/panelProductsBase.hpp>
#include <gui/common/BoardTypes.hpp>

class panelProducts : public panelProductsBase
{
public:
    panelProducts();
    virtual ~panelProducts() {}

    virtual void initialize();

    /** Fan a snapshot out to the four tiles (left to right); unused slots go
     *  to the neutral empty look. */
    void setProducts(const BoardSnapshot& s);

private:
    ProductTile* tileAt(int index);
};

#endif // PANELPRODUCTS_HPP
