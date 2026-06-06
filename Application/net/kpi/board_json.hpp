#ifndef ANDON_BOARD_JSON_HPP
#define ANDON_BOARD_JSON_HPP

#include <gui/common/BoardTypes.hpp>

/**
 * Parse a `GET /kpi/board` JSON body into a BoardSnapshot.
 *
 * Tailored to the server's fixed-shape payload (ADR-020):
 *   {"nc_rate":0.124,"inspected_parts":427,"nc_parts":53,"ok_parts":374,
 *    "products":[{"name":"Capot","parts":260,"nc_rate":0.131}, ...],
 *    "defects":[{"label":"Coulure","count":22,"ratio":0.30}, ...]}
 *
 * Rates (fractions 0..1) are converted to percent ×10 (0.124 -> 124). Severity
 * is left untouched — the Model computes it from the thresholds. Strings are
 * copied as raw UTF-8 (the server emits non-ASCII unescaped). No allocation.
 *
 * @return true if the body parsed into a usable snapshot.
 */
bool board_json_parse(const char* json, int len, BoardSnapshot& out);

#endif // ANDON_BOARD_JSON_HPP
