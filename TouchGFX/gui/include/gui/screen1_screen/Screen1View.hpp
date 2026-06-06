#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <gui/common/BoardTypes.hpp>
#include <touchgfx/Unicode.hpp>

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

    /** Render a board snapshot: header Taux NC + counts and both panels. */
    void updateBoard(const BoardSnapshot& s);

    /** React to the screen lifecycle: loading overlay + connection dot colour. */
    void setScreenState(ScreenState st);

private:
    void applyStaticTheme();
    void showProducts(bool products);
    void refreshClockAndAge();

    ScreenState screenState;
    bool        showingProducts;
    uint32_t    rotateCounter;       // ticks toward the next panel swap
    uint32_t    secondCounter;       // ticks toward the next 1 s update
    uint32_t    clockSecAccum;       // seconds toward the next demo-clock minute
    uint32_t    secondsSinceUpdate;  // for the "MAJ <n>s" freshness label
    uint32_t    minutesOfDay;        // demo wall clock (TODO: drive from RTC)

    touchgfx::Unicode::UnicodeChar tauxNcBuf[8];
    touchgfx::Unicode::UnicodeChar partsWc1Buf[8];
    touchgfx::Unicode::UnicodeChar partsWc2Buf[8];
    touchgfx::Unicode::UnicodeChar updatedBuf[16];
    touchgfx::Unicode::UnicodeChar clockBuf[8];
};

#endif // SCREEN1VIEW_HPP
