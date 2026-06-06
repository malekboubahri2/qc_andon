#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>
#include <gui/common/BoardTypes.hpp>

class ModelListener
{
public:
    ModelListener() : model(0) {}

    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    /** A fresh board snapshot is ready (per-item severities computed). */
    virtual void notifyBoardUpdated(const BoardSnapshot& /*snapshot*/) {}

    /** The screen lifecycle state changed (Boot/Connecting/Live/Stale/Offline). */
    virtual void notifyStateChanged(ScreenState /*state*/) {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
