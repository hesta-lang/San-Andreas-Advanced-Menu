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
uses native list/carousel screens, options and sliders. It is not an overlay-only menu.

The build workflow fetches that upstream template at a fixed commit, overlays SAAM's own entry point and menu
implementation, and compiles only armeabi-v7a. Upstream files and their third-party licenses are kept in the
temporary Actions workspace rather than copied into this repository.

## Transition integration
The first animation slice uses the template's shared ImGui/RenderWare backend to draw a temporary black
foreground scrim over the game's already-switched native menu. The scrim fades linearly from opaque to
transparent (190 ms default) when opening the SAAM hub from the title/Pause/Settings frontend or opening
World, Player, or Tools from the SAAM hub. This remains a reveal overlay, not a full screen-stack transition engine.

## Functional gameplay callbacks
The World screen applies clock and weather changes through the pinned game's plugin SDK. The Player screen now
has real callbacks for restoring health, restoring armor, setting wanted level (0–6), and clearing wanted level.
Tools teleports the player or current vehicle to the active radar waypoint after requesting destination streaming.
These operations are guarded for an unavailable player and return status text to the logger. The native menu module
handles touch/controller selection and dispatches callbacks; labels remain informational rather than fake buttons.

This is a reveal transition, not a custom replacement menu. The original GTA frontend still creates and draws
all menu screens. The transition request is sent by the native tile callback and consumed by the render-thread
callback through atomics. The transition update itself is allocation-free.

Back navigation and stock GTA screen transitions are not intercepted in this first slice. They remain native
game behavior until a safe, verified screen-stack hook is implemented. If the ImGui/RenderWare backend cannot
initialize, SAAM falls back to its existing native menus without the transition effect.

## CLEO and native split
- CLEO scripts are planned for script-level actions and user-editable automation.
- The AML .so owns native frontend registration, game hooks, RenderWare access and operations that need
  native game structures.
- A later bridge will be added only after a stable, documented CLEO interface is selected and tested.

## Current milestone
The first build is a native frontend proof of concept: Pause/Settings tiles, World/Player/Tools screens,
time sliders, weather options, restore-weather and waypoint teleport. The initial transition overlay adds
a fade-in reveal to SAAM-owned screen openings; this is not yet a device-verified release.
