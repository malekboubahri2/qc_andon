#ifndef MODEL_HPP
#define MODEL_HPP

#include <stdint.h>
#include <gui/common/BoardTypes.hpp>

// Demo feed runs in the simulator automatically; build the target with
// -DANDON_DEMO_FEED to also drive it on the board (UI test without the network).
#if defined(SIMULATOR) || defined(ANDON_DEMO_FEED)
#define ANDON_DEMO 1
#endif

class ModelListener;

/**
 * Holds the latest KPI board snapshot and the screen lifecycle state.
 *
 * The network task hands raw snapshots in via submitBoard() (rates only); the
 * GUI thread's tick() promotes them, computes per-item severity from the
 * configured thresholds, ages the data (Live -> Stale -> Offline), and notifies
 * the Presenter. No business logic lives in the View.
 */
class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    // ── Called from the data/network task (or the simulator stub) ────────────
    /** Hand the Model a fresh raw snapshot (rates filled; severities ignored). */
    void submitBoard(const BoardSnapshot& raw);
    /** Report the link/fetch dropped; the board transitions to Offline. */
    void submitLinkLost();

    // ── Read by the Presenter ────────────────────────────────────────────────
    const BoardSnapshot& board() const { return snapshot; }
    ScreenState state() const { return screenState; }

protected:
    ModelListener* modelListener;

private:
    void recomputeSeverities();
    void setState(ScreenState s);
#ifdef ANDON_DEMO
    void simulateTick();
    uint32_t simCounter;
    uint32_t simStep;
#endif

    BoardSnapshot      snapshot;         // GUI-thread copy currently displayed
    BoardSnapshot      pendingSnapshot;  // written by the data task
    SeverityThresholds thresholds;
    ScreenState        screenState;
    uint32_t           ticksSinceUpdate;
    volatile bool      pending;          // data task -> GUI handoff flag
    volatile bool      linkLost;
};

#endif // MODEL_HPP
