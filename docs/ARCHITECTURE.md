# SAAM architecture

## Target
- GTA SA Android 2.00
- ARM32 / armeabi-v7a
- AML Core 1.3.0+ target (runtime compatibility still requires device testing)
- Android_Unprotected installation
- Build through GitHub Actions

## Native frontend integration
SAAM uses the native menu module from the MIT-licensed gtasa-android-plugins-base project at pinned commit
9b0f47714f3206cbbb2ef5870f276c0fb21155f4. It registers tiles in the game's Pause and Settings menus and
uses native list/carousel screens, options and sliders. The game owns touch/controller selection and dispatches
the registered callbacks on its game thread.

## Functional action integration
- World time sliders call the template's native clock API.
- Weather selection calls the game's weather preset API; Restore Natural Weather releases forced weather.
- Player health and armor actions first check FindPlayerPed(-1), then update the current ped's health/max-health
  and armor fields.
- Wanted Level calls CPlayerPed::SetWantedLevel with a clamped range of 0–6.
- Teleport to Waypoint resolves the game's radar waypoint, requests destination streaming/collision, finds ground
  height and teleports the player or current vehicle.
- If no player ped exists (for example, in the title menu), player actions log that the player is unavailable.

These are actual game-side operations, not decorative controls. Save/load, stats, native pause lifecycle and map
viewport controls are not exposed as implemented SAAM actions yet.

## Transition integration
The first animation slice uses the template's shared ImGui/RenderWare backend to draw a temporary black
foreground scrim over the game's already-switched native menu. The scrim fades linearly from opaque to
transparent (190 ms default) when opening the SAAM hub or its child screens.

This is a reveal transition, not a custom replacement menu. Native Back navigation and stock GTA transitions
are not intercepted yet. Pause-to-Map expansion and map zoom/pan are separate behaviors; the supplied reference
video shows both, but SAAM does not yet have a verified native map renderer/input hook.

## CLEO and native split
- CLEO scripts are planned for script-level actions and user-editable automation.
- The AML .so owns native frontend registration, game hooks, RenderWare access and operations that need
  native game structures.
- A later bridge will be added only after a stable, documented CLEO interface is selected and tested.

## Current milestone
Native frontend with functional World, Player and Tools actions plus an initial SAAM-owned fade-in reveal.
Source changes are not considered device-verified until the ARM32 workflow passes and the mod is tested on
GTA SA Android 2.00 with AML Core 1.3.0+.
