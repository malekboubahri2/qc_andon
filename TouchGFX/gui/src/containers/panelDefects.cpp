#include <gui/containers/panelDefects.hpp>
#include <gui/common/AndonColors.hpp>

panelDefects::panelDefects()
{
}

void panelDefects::initialize()
{
    panelDefectsBase::initialize();

    defectsTitle.setColor(AndonColors::ink());
    defectsTitle.invalidate();

    setDefects(BoardSnapshot()); // start empty/neutral
}

void panelDefects::orderBarsTopToBottom(DefectBar* out[ANDON_MAX_DEFECTS])
{
    out[0] = &defectBar1;
    out[1] = &defectBar2;
    out[2] = &defectBar3;
    out[3] = &defectBar4;

    // Insertion sort by Y (the bars are not declared in vertical order).
    for (int i = 1; i < ANDON_MAX_DEFECTS; ++i)
    {
        DefectBar* key = out[i];
        int j = i - 1;
        while (j >= 0 && out[j]->getY() > key->getY())
        {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
}

void panelDefects::setDefects(const BoardSnapshot& s)
{
    DefectBar* bars[ANDON_MAX_DEFECTS];
    orderBarsTopToBottom(bars);

    for (int i = 0; i < ANDON_MAX_DEFECTS; ++i)
    {
        if (s.valid && i < s.defectCount)
        {
            bars[i]->setDefect(s.defects[i]);
        }
        else
        {
            bars[i]->setEmpty();
        }
    }
}
