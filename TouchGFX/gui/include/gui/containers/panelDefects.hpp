#ifndef PANELDEFECTS_HPP
#define PANELDEFECTS_HPP

#include <gui_generated/containers/panelDefectsBase.hpp>
#include <gui/common/BoardTypes.hpp>

class panelDefects : public panelDefectsBase
{
public:
    panelDefects();
    virtual ~panelDefects() {}

    virtual void initialize();

    /** Fan a snapshot out to the bars in visual top-to-bottom order, so the
     *  highest-count defect (index 0) lands on the top bar regardless of how
     *  the bars are declared. Unused slots go to the neutral empty look. */
    void setDefects(const BoardSnapshot& s);

private:
    void orderBarsTopToBottom(DefectBar* out[ANDON_MAX_DEFECTS]);
};

#endif // PANELDEFECTS_HPP
