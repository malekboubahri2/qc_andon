#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include <gui/model/ModelRef.hpp>
#include <string.h>

namespace
{
// tick() runs once per frame. At ~60 fps these are roughly 12 s and 30 s — the
// data refresh is ~5 s, so Stale needs a couple of missed polls, Offline more.
const uint32_t STALE_TICKS   = 60u * 12u;
const uint32_t OFFLINE_TICKS = 60u * 30u;
}

Model::Model()
    : modelListener(0),
#ifdef ANDON_DEMO
      simCounter(0),
      simStep(0),
#endif
      thresholds(andonDefaultThresholds()),
      screenState(ScreenState::Boot),
      ticksSinceUpdate(0),
      pending(false),
      linkLost(false)
{
    memset(&snapshot, 0, sizeof(snapshot));
    memset(&pendingSnapshot, 0, sizeof(pendingSnapshot));
    snapshot.valid = false;

    // Let the network task reach this Model (see ModelRef / KpiClient).
    ModelRef::set(this);
}

void Model::submitBoard(const BoardSnapshot& raw)
{
    // Data task -> GUI handoff: stage the snapshot, then raise the flag last so
    // the GUI thread never reads a half-written struct.
    pendingSnapshot = raw;
    pending = true;
}

void Model::submitLinkLost()
{
    linkLost = true;
}

void Model::tick()
{
#ifdef ANDON_DEMO
    simulateTick();
#endif

    if (linkLost)
    {
        linkLost = false;
        setState(ScreenState::Offline);
    }

    if (pending)
    {
        pending = false;
        snapshot = pendingSnapshot;
        snapshot.valid = true;
        recomputeSeverities();
        ticksSinceUpdate = 0;
        setState(ScreenState::Live);
        if (modelListener)
        {
            modelListener->notifyBoardUpdated(snapshot);
        }
    }
    else if (screenState == ScreenState::Live || screenState == ScreenState::Stale)
    {
        ticksSinceUpdate++;
        if (screenState == ScreenState::Live && ticksSinceUpdate > STALE_TICKS)
        {
            setState(ScreenState::Stale);
        }
        else if (ticksSinceUpdate > OFFLINE_TICKS)
        {
            setState(ScreenState::Offline);
        }
    }
}

void Model::setState(ScreenState s)
{
    if (s != screenState)
    {
        screenState = s;
        if (modelListener)
        {
            modelListener->notifyStateChanged(s);
        }
    }
}

void Model::recomputeSeverities()
{
    snapshot.globalSeverity = snapshot.valid
        ? severityFromNcRate(snapshot.ncRateX10, thresholds)
        : Severity::Unknown;

    for (int32_t i = 0; i < snapshot.productCount && i < ANDON_MAX_PRODUCTS; ++i)
    {
        snapshot.products[i].severity =
            severityFromNcRate(snapshot.products[i].ncRateX10, thresholds);
    }
    for (int32_t i = 0; i < snapshot.defectCount && i < ANDON_MAX_DEFECTS; ++i)
    {
        snapshot.defects[i].severity =
            severityFromShare(snapshot.defects[i].ratioX10, thresholds);
    }
}

#ifdef ANDON_DEMO
void Model::simulateTick()
{
    // Hold on the boot overlay for ~2 s, then feed a fresh demo snapshot every
    // ~5 s so rotation, colours and bar/number animations are all visible in
    // the TouchGFX simulator. On hardware the HTTP task calls submitBoard().
    simCounter++;
    if (simCounter < 120u)
    {
        return;
    }
    if ((simCounter % 300u) != 0u)
    {
        return;
    }

    static const char* const prodNames[4] = { "Capot moteur", "Pare-chocs", "Aile AV", "Hayon" };
    static const char* const defNames[4]  = { "Coulure", "Poussiere", "Bavure", "Givrage" };
    static const int32_t      counts[4]    = { 22, 14, 9, 5 };

    const int32_t base = (int32_t)(simStep % 4u);

    BoardSnapshot s;
    memset(&s, 0, sizeof(s));
    s.valid          = true;
    s.inspectedParts = 120 + base * 37;
    s.ncParts        = 8 + base * 9;
    s.ncRateX10      = 35 + base * 16;            // 3.5% .. 8.3% (good/moderate)

    s.productCount = 4;
    for (int32_t i = 0; i < 4; ++i)
    {
        strncpy(s.products[i].name, prodNames[i], ANDON_NAME_LEN - 1);
        s.products[i].parts     = 60 - i * 12 + base * 5;
        s.products[i].ncRateX10 = 20 + ((i + base) % 3) * 28;   // 2.0% .. 7.6%
    }
    // Occasional critical spike (~every 5th update) so the Alerte scene shows
    // without dominating the rotation.
    if ((simStep % 5u) == 4u)
    {
        s.products[1].ncRateX10 = 145;            // 14.5% -> Critical
    }

    int32_t total = 0;
    for (int32_t i = 0; i < 4; ++i)
    {
        total += counts[i];
    }
    s.defectCount = 4;
    for (int32_t i = 0; i < 4; ++i)
    {
        strncpy(s.defects[i].label, defNames[(i + base) % 4], ANDON_LABEL_LEN - 1);
        s.defects[i].count    = counts[i];
        s.defects[i].ratioX10 = total ? (int32_t)((int64_t)counts[i] * 1000 / total) : 0;
    }

    simStep++;
    submitBoard(s);
}
#endif
