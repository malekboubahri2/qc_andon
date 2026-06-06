#ifndef DEFECTBAR_HPP
#define DEFECTBAR_HPP

#include <gui_generated/containers/DefectBarBase.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

class DefectBar : public DefectBarBase
{
public:
    DefectBar();
    virtual ~DefectBar() {}

    virtual void initialize();

    /** Populate from a defect (label, ratio, severity) and colour it; the fill
     *  width is proportional to the ratio. Auto-pulses on entering Critical. */
    void setDefect(const DefectInfo& d);

    /** Neutral "no data" look for an unused slot or the boot state. */
    void setEmpty();

private:
    void applySeverity(Severity s);
    void setFillRatio(int32_t ratioX10);
    void pulse();

    touchgfx::Unicode::UnicodeChar pctBuffer[8];
    Severity lastSeverity;
};

#endif // DEFECTBAR_HPP
