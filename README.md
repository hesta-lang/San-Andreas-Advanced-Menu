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
SAAM adds a native entry to the **title, Pause and Settings menus**, then opens native GTA list/carousel screens. The title-screen entry currently opens the SAAM feature hub; it does not yet replace the stock title-screen layout, background or selection rendering.
It also uses native Settings rows, options and sliders. A first transition overlay reveals SAAM's hub and child screens with a configurable linear fade-in; it does not replace the game's native menu renderer or animate stock GTA screens.

## First milestone
- World screen: hour/minute controls and weather presets
- Restore natural weather
- Tools screen: teleport to map waypoint
- Player screen reserved for future modules
- Initial 190 ms fade-in when opening the SAAM hub and its World/Player/Tools screens
- ARM32-only GitHub Actions artifact

## Build
Open **Actions → Android ARM32 Build → Run workflow**, or push a commit to main.
The workflow fetches a pinned MIT-licensed AML GTA SA template, overlays SAAM's own native sources and compiles
libSAAM.so. The first build is a compile/integration test, not a claim of confirmed on-device compatibility.

## Installation
Copy libSAAM.so from the Actions artifact into:
Android_Unprotected/data/com.rockstargames.gtasa/mods/

## CLEO integration
CLEO support is planned as a separate script layer. Native menu registration and game-structure operations remain
in the AML plugin. A CLEO-to-native bridge will be implemented after the base plugin is confirmed working.

See docs/ARCHITECTURE.md and docs/SAAM_ANIMATION_ARCHITECTURE.md for implementation details.
