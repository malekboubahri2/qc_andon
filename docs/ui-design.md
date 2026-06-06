# Andon Board — UI Design v2 (multi-scene, themed)

Supersedes the single-screen layout. The board is a **wall display read from
across a room**, so the rule is: **show one thing, big, and rotate** — not a
dense dashboard. Modern depth (pseudo-3D) comes from pre-rendered art + gradients
+ TextureMapper + motion, since the H7B3 has no GPU.

The data layer is unchanged: `GET /kpi/board` → JSON parser → **Model**
(snapshot + severity + state). This is a **View-layer redesign only**.

---

## 1. Scenes (separate TouchGFX Screens, auto-rotating)

A calm loop of focused scenes; a Critical condition pre-empts the loop.

| Scene | Shows (big) | Dwell |
|---|---|---|
| **Boot** | logo + "Connexion…" with an animated glow; until first data | until Live |
| **Pulse** | global **Taux NC** as a large radial gauge, count-up number, parts·NC | ~7 s |
| **Produits** | one product at a time (name, big NC%, gauge, parts), cycles ≤4 | ~3 s each |
| **Défauts** | top defect spotlight (label, ratio ring), runner-ups small | ~7 s |
| **Alerte** | full-bleed, pulsing — the Critical item huge; pre-empts the loop | while Critical |

Rotation: Pulse → Produits(×N) → Défauts → Pulse … via TouchGFX transitions
(Slide/Cover; cube-like via TextureMapper). When `globalSeverity` or any product
is Critical, the controller inserts/holds **Alerte**. Calm = gentle motion; red =
demands attention.

```
PULSE                          PRODUITS (one at a time)        DÉFAUTS
      ◜‾‾‾‾‾◝                  ╔════════════════════╗               COULURE
    ╱  12.4%  ╲                ║ AILE AV    Renault ║             ◜‾‾‾‾◝
   │  TAUX NC  │               ║  21.0%  ▰▰▰▰▱▱▱   ║            │ 30% │
    ╲        ╱                 ║  45 pièces         ║             ◟__◞
      ◟____◞                   ╚════════════════════╝          22 occurrences
 427 pièces · 53 NC                  ○ ○ ● ○             Poussière 20% · Bavure 12%
```

---

## 2. Theme toggle (day / night)

One scene system, two skins, selected by config (`ANDON_THEME = DAY | NIGHT`,
runtime-switchable later via a flag).

- **Day (cream):** brand cream `#FAEEE3` world, teal text, white glass cards.
- **Night (dark):** deep teal `#0E353C` gradient, light/cream text, glowing
  numbers — best distance contrast.

Implications:
- **Colours** come from `AndonColors`, made theme-aware (text/surfaces switch;
  severity colours stay, brightened slightly for night).
- **Theme-dependent art** ships in two variants (`*_day` / `*_night`).
- **Severity-coloured elements are code-drawn/tinted** (gauge arc, bar fill, big
  number, dot) — you do **not** draw 4 colour copies of those.

---

## 3. Division of labour: art vs code

| Element | Source |
|---|---|
| Backgrounds, glass cards, gauge shells, glows, alert vignette, logo, decorative depth | **Your pre-rendered art** |
| Gauge **arc** sweep, bar **fill**, big **numbers** (count-up), connection dot, position dots, transitions, pulse | **Code** (severity-tinted, animated) |

So: you make the *static, photoreal, depth* layers; the firmware draws the
*dynamic, coloured, animated* layers on top.

---

## 4. Asset manifest (design these at 1× = pixels shown; PNG)

`A` = has alpha (transparent). Theme col = needs day+night variants. Sev col =
needs per-severity variants. Place under `TouchGFX/assets/images/` with these
names.

| Asset | Size (px) | A | Theme | Sev | Used in |
|---|---|---|---|---|---|
| `bg_day` / `bg_night` | 480×272 | — | ✓ | — | every scene background (gradient + faint gold curve + logo area) |
| `logo_mark` | ~96×48 | A | maybe | — | header/boot |
| `gauge_shell` | 240×240 | A | ✓ | — | Pulse: ring track/bezel (transparent center; arc drawn over it) |
| `gauge_glow` | 300×300 | A | — | ✓ | Pulse: soft radial glow behind gauge (good/moderate/critical/unknown) |
| `ring_small_shell` | 132×132 | A | ✓ | — | Défauts: small ratio-ring track |
| `card_glass` | 432×156 | A | ✓ | — | Produits: floating card surface + soft drop shadow |
| `bar_track` | 300×22 | A | ✓ | — | Produits: gauge-bar track (fill drawn over it) |
| `chip` | 150×40 | A | ✓ | — | Défauts: runner-up chip background |
| `alert_vignette` | 480×272 | A | — | — | Alerte: red glow/vignette overlay (pulses via code) |
| `icon_alert` | 72×72 | A | — | — | Alerte |
| `dot_position` | 16×16 | A | ✓ | — | Produits: page dots (or code-drawn) |

Notes for the export:
- 1× only — TouchGFX won't scale at runtime (perf). Design at the exact px above.
- Use **alpha** for everything overlaid (glass, glows, shells, vignette).
- Backgrounds can be opaque RGB (smaller); reserve a clear zone where the big
  number/gauge sits so contrast stays high.
- Glows are **per-severity** because a soft colour gradient can't be re-tinted in
  code; everything else coloured is code-tinted, so only glows multiply.
- Keep heavy art off the *continuously animated* path; transitions/pulses are
  short bursts (DMA2D handles them), but avoid full-screen TextureMapper running
  every frame.

Rough count: ~11 slots × (theme/sev variants) ≈ 20–26 PNGs.

---

## 5. Architecture (what I build)

- **Screens:** `BootScreen`, `PulseScreen`, `ProduitsScreen`, `DefautsScreen`,
  `AlerteScreen` — each a thin View + Presenter over the shared Model.
- **SceneController:** a small driver (timer + Model state) that advances scenes
  and pre-empts to `Alerte` on Critical, using TouchGFX `Application::switchScreen`
  + transitions.
- **Theme:** `AndonTheme` (DAY/NIGHT) + theme-aware `AndonColors` + a
  `themeBitmap(id_day, id_night)` helper for art selection.
- **Reused unchanged:** Model, `board_json`, `KpiClient`, severity logic. The
  old `Screen1View` / `ProductTile` / `DefectBar` / panels are **retired** (the
  scenes replace them).

Build order: (1) theme system + SceneController + empty themed Screens with
**code-drawn placeholders** → runs in the simulator immediately; (2) drop in your
art as it lands; (3) tune motion/transitions.
