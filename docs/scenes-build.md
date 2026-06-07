# Scenes — Designer build spec

Build each scene as a **Custom Container** (TouchGFX Designer). The firmware
wires behavior (values, severity colours, day/night bitmap swap, the gauge
sweep, rotation, animations), so **names must match exactly** — container names
and the widget names listed here. Position/size to taste (sketches are a guide);
just keep the names and widget types.

After building: **Generate Code (F4)** so the bitmap IDs and TypedTexts exist.

## Conventions

- Each scene container is **480×272**.
- **Images whose bitmap I set in code** (backgrounds, glow, shell, glass, bar
  track): just drop the Image widget with *any* placeholder bitmap and name it —
  I call `setBitmap(...)` per theme/severity.
- **Text widgets**: pick the font from the table; for dynamic ones use a
  `TextArea` with **one wildcard** = bare `<value>` (I write the whole string,
  incl. `%`, units, the `—` placeholder). Static labels are plain `TextArea`.
- **Circle** widgets (gauges) — drop a `Circle`; I set center/radius/arc/colour
  in code. (A Circle in the container also wires the canvas buffer for me.)

## Typography (create these Inter fonts; glyphs: digits . , : % · space, the
French accents é è ê à â ç î ô ù û, and the em dash —)

| Tag | Font | Size | Used for |
|---|---|---|---|
| XL | Inter Bold | 110 | hero numbers |
| L  | Inter Bold | 44  | big values |
| T  | Inter SemiBold | 30 | names / titles |
| M  | Inter Medium | 20 | meta lines |
| S  | Inter Medium | 15 | small labels (UPPERCASE) |

---

## Scene: `PulseScene` (global Taux NC hero)

```
            ◜‾‾‾‾‾◝
          ╱  12.4%  ╲      ← valueText (XL), arc + shell + glow
         │  TAUX NC  │     ← valueLabel (S)
          ╲         ╱
            ◟_____◞
       427 pièces · 53 NC  ← meta (M)
```

| Widget | Type | Font / bitmap | Dynamic |
|---|---|---|---|
| `bg` | Image | themed bg | code bitmap |
| `glow` | Image | gauge_glow (≈90,−20, 300×300) | code bitmap (severity) |
| `shell` | Image | gauge_shell (≈120,10, 240×240) | code bitmap (theme) |
| `arc` | Circle | — (centred on the ring) | code (angle + colour) |
| `valueText` | TextArea, 1 wildcard | XL | code (value + colour) |
| `valueLabel` | TextArea "TAUX NC" | S | static |
| `meta` | TextArea, **2 wildcards** `<value> pièces · <value> NC` | M | code |

## Scene: `ProduitsScene` (one product at a time)

```
   ╔════════════════════════════╗    card (glass)
   ║ AILE AV            Renault  ║    name (T)   ·  client (S)
   ║  21.0%   ▰▰▰▰▰▰▱▱▱         ║    valueBig (L) · barTrack+barFill
   ║  45 pièces                  ║    parts (M)
   ╚════════════════════════════╝
            ○ ○ ● ○                   dots (code)
```

| Widget | Type | Font / bitmap | Dynamic |
|---|---|---|---|
| `bg` | Image | themed bg | code |
| `card` | Image | card_glass | code bitmap (theme) |
| `name` | TextArea, 1 wildcard | T | code |
| `client` | TextArea, 1 wildcard | S | code |
| `valueBig` | TextArea, 1 wildcard | L | code (NC% + colour) |
| `barTrack` | Image | bar_track | code bitmap (theme) |
| `barFill` | Box | — | code (width + colour) |
| `parts` | TextArea, 1 wildcard | M | code |
| `dot1`..`dot4` | Image | dot_position_*_stroke | code (fill/stroke per active) |

## Scene: `DefautsScene` (top defect spotlight)

```
            COULURE                name (T)
          ◜‾‾‾‾‾◝
         │  30%  │                 ringShell + ringArc + ratioBig (L)
          ◟___◞
        22 occurrences             occ (M)
   Poussière 20% · Bavure 12%      runnerUps (S)
```

| Widget | Type | Font / bitmap | Dynamic |
|---|---|---|---|
| `bg` | Image | themed bg | code |
| `name` | TextArea, 1 wildcard | T | code (label + colour) |
| `ringShell` | Image | ring_small_shell | code bitmap (theme) |
| `ringArc` | Circle | — | code (angle + colour) |
| `ratioBig` | TextArea, 1 wildcard | L | code (+ colour) |
| `occ` | TextArea, 1 wildcard | M | code ("22 occurrences") |
| `runnerUps` | TextArea, 1 wildcard | S | code |

## Scene: `AlerteScene` (Critical pre-empt — full-bleed)

| Widget | Type | Font / bitmap | Dynamic |
|---|---|---|---|
| `bg` | Image | themed bg | code |
| `vignette` | Image **+ FadeAnimator mixin** | alert_vignette | code (alpha pulse) |
| `icon` | Image | icon_alert | static |
| `critLabel` | TextArea "CRITIQUE" | T | static (colour code) |
| `critName` | TextArea, 1 wildcard | T | code (item) |
| `critValue` | TextArea, 1 wildcard | XL | code (the bad % + colour) |

> Add the **FadeAnimator** mixin to `vignette` (right-panel → Mixins) so I can
> pulse it.

## Scene: `BootScene` (until first data)

| Widget | Type | Font / bitmap | Dynamic |
|---|---|---|---|
| `bg` | Image | themed bg | code |
| `logo` | Image | logo_mark | static |
| `connecting` | TextArea "Connexion au serveur…" | M | static |
| `pulseDot` | Box **+ FadeAnimator mixin** | — | code (liveliness pulse) |

---

## Persistent chrome (I add in code on the host — you don't build these)

A small non-sliding overlay above the scenes: the `logo_mark` top-left and a
connection **status dot** top-right (green/amber/red/grey by state).
