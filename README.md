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
SAAM registers a native entry in the title, Pause and Settings menus, then opens native GTA list/carousel screens.
The game's own menu system handles selection, touch input, scrolling, sliders and callbacks; SAAM is not a
decorative overlay pretending to be a menu.

## Functional controls
- **World:** hour/minute sliders change the in-game clock; weather selection applies a real weather preset;
  Restore Natural Weather releases the forced weather.
- **Player:** Restore Health sets the player's health to their current maximum; Restore Armor sets armor to 100;
  Wanted Level applies the selected level (0–6); Clear Wanted Level resets it.
- **Tools:** Teleport to Waypoint reads the game's waypoint blip, streams the destination/collision and teleports
  the player or current vehicle. It reports when no waypoint or player is available.

The native callbacks run on the game thread. Actions that require a loaded player return a clear log message when
used from a title/menu state without an active player. Labels are informational and are not presented as buttons.

## Transitions
The current animation slice is a short black-scrim fade-in when opening the SAAM hub or its child screens.
It does not yet animate stock GTA pages, Options tabs, Pause-to-Map expansion, or map pan/zoom. Those behaviors
remain separate implementation tasks and will not be faked with a global zoom.

## Build
Open **Actions → Android ARM32 Build → Run workflow**, or push a commit to main.
The workflow fetches a pinned MIT-licensed AML GTA SA template, overlays SAAM's own native sources and compiles
libSAAM.so. A successful compile is not proof of on-device compatibility.

## Installation
Copy libSAAM.so from the Actions artifact into:
Android_Unprotected/data/com.rockstargames.gtasa/mods/

See docs/ARCHITECTURE.md and docs/SAAM_ANIMATION_ARCHITECTURE.md for implementation details.
