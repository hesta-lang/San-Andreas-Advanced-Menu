# San Andreas Advanced Menu (SAAM)

An original native menu extension for GTA San Andreas Android. SAAM is inspired by the general idea of an
advanced in-game trainer menu; it does not port or copy TrueMenu code, assets, or protected UI resources.

## Target platform
- GTA SA Android 2.00
- ARM32 (armeabi-v7a)
- AML Core 1.3.0+ target
- Android_Unprotected
- GitHub Actions build; no local PC toolchain required

## What this project changes
SAAM adds a native entry to the title, Pause and Settings menus, then opens native GTA list/carousel screens.
It does not replace the stock frontend renderer. Menu actions are connected to game-side callbacks rather than
being decorative controls.

## Functional controls currently implemented
- World: set game hour/minute, select one of eight weather presets, restore natural weather
- Player: restore health, restore armor, set wanted level from 0 to 6, clear wanted level
- Tools: teleport the player or current vehicle to the map waypoint after loading destination collision
- Navigation: native carousel tiles open the corresponding SAAM screens

## Transitions
SAAM currently applies a configurable black-scrim reveal when opening the hub and its child screens.
This does not animate stock GTA screens or intercept the native Back action yet. The uploaded reference video
shows the Pause map preview expanding into the full map and then separate map zoom/pan behavior. These are
different systems: map viewport animation will be implemented separately from page transitions, after the
native map rendering/input path is identified. No fake map controls are added.

## Build
Open Actions → Android ARM32 Build → Run workflow, or push a commit to main.
The workflow fetches a pinned MIT-licensed AML GTA SA template, overlays SAAM's native sources and compiles
libSAAM.so. A green build confirms compilation only; runtime compatibility still requires testing on the phone.

## Installation
Copy libSAAM.so from the Actions artifact into:
Android_Unprotected/data/com.rockstargames.gtasa/mods/

See docs/ARCHITECTURE.md and docs/SAAM_ANIMATION_ARCHITECTURE.md for implementation details.
