#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <gui/model/Model.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{
}

void Screen1Presenter::activate()
{
    // Push the Model's current state on screen entry so we don't wait for the
    // next change to paint.
    if (model)
    {
        view.setScreenState(model->state());
        view.updateBoard(model->board());
    }
}

void Screen1Presenter::deactivate()
{
}

void Screen1Presenter::notifyBoardUpdated(const BoardSnapshot& snapshot)
{
    view.updateBoard(snapshot);
}

void Screen1Presenter::notifyStateChanged(ScreenState state)
{
    view.setScreenState(state);
}
