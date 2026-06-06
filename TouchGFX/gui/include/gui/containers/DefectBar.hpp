#ifndef DEFECTBAR_HPP
#define DEFECTBAR_HPP

#include <gui_generated/containers/DefectBarBase.hpp>

class DefectBar : public DefectBarBase
{
public:
    DefectBar();
    virtual ~DefectBar() {}

    virtual void initialize();
protected:
};

#endif // DEFECTBAR_HPP
