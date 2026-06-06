#ifndef ANDON_BOARDTYPES_HPP
#define ANDON_BOARDTYPES_HPP

#include <stdint.h>

/**
 * Shared value types for the KPI andon board (ADR-020). The Model owns one
 * BoardSnapshot; the Presenter pushes it to the View, which renders it.
 */

/**
 * UI severity for a value, mapped to a brand colour by AndonColors.
 * Unknown is the boot / stale value (grey) so the board never shows green
 * before it has real data.
 */
enum class Severity
{
    Unknown,
    Good,
    Moderate,
    Critical
};

/** Screen lifecycle, driven by connection state + data freshness. */
enum class ScreenState
{
    Boot,        // powered on, nothing fetched yet
    Connecting,  // Wi-Fi / auth in progress
    Live,        // fresh data on screen
    Stale,       // data older than the freshness window
    Offline      // link or auth lost
};

enum
{
    ANDON_MAX_PRODUCTS = 4,
    ANDON_MAX_DEFECTS  = 4,
    ANDON_NAME_LEN     = 20,   // product name buffer (UTF-8 in, matches ProductTile)
    ANDON_LABEL_LEN    = 28    // defect label buffer (matches DefectBar)
};

/** One product under inspection today. ncRateX10 is percent ×10 (124 = 12.4%). */
struct ProductInfo
{
    char     name[ANDON_NAME_LEN];
    int32_t  parts;
    int32_t  ncRateX10;
    Severity severity;
};

/** One trending defect. ratioX10 is its share of all defects, percent ×10. */
struct DefectInfo
{
    char     label[ANDON_LABEL_LEN];
    int32_t  count;
    int32_t  ratioX10;
    Severity severity;
};

/** A full board snapshot. All counts are for the current plant-local day. */
struct BoardSnapshot
{
    bool        valid;            // false until the first successful fetch
    int32_t     ncRateX10;        // global NC rate, percent ×10
    int32_t     inspectedParts;
    int32_t     ncParts;
    Severity    globalSeverity;
    ProductInfo products[ANDON_MAX_PRODUCTS];
    int32_t     productCount;
    DefectInfo  defects[ANDON_MAX_DEFECTS];
    int32_t     defectCount;
};

/** Severity thresholds (percent ×10). Defaults per ADR-020; on real hardware
 *  these come from the device config (Octo-SPI), not hardcoded behaviour. */
struct SeverityThresholds
{
    int32_t ncGoodMaxX10;       // <= this  -> Good      (default 5.0%  = 50)
    int32_t ncModerateMaxX10;   // <= this  -> Moderate  (default 10.0% = 100)
    int32_t shareGoodMaxX10;    // <  this  -> Good      (default 20.0% = 200)
    int32_t shareModerateMaxX10;// <  this  -> Moderate  (default 35.0% = 350)
};

inline SeverityThresholds andonDefaultThresholds()
{
    SeverityThresholds t;
    t.ncGoodMaxX10        = 50;
    t.ncModerateMaxX10    = 100;
    t.shareGoodMaxX10     = 200;
    t.shareModerateMaxX10 = 350;
    return t;
}

/** NC-rate severity (used for products and the global Taux NC). */
inline Severity severityFromNcRate(int32_t rateX10, const SeverityThresholds& t)
{
    if (rateX10 < 0)                    return Severity::Unknown;
    if (rateX10 <= t.ncGoodMaxX10)      return Severity::Good;
    if (rateX10 <= t.ncModerateMaxX10)  return Severity::Moderate;
    return Severity::Critical;
}

/** Defect-share severity (a dominant defect is a systemic problem). */
inline Severity severityFromShare(int32_t shareX10, const SeverityThresholds& t)
{
    if (shareX10 < 0)                     return Severity::Unknown;
    if (shareX10 < t.shareGoodMaxX10)     return Severity::Good;
    if (shareX10 < t.shareModerateMaxX10) return Severity::Moderate;
    return Severity::Critical;
}

#endif // ANDON_BOARDTYPES_HPP
