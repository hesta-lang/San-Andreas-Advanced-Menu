# SAAM architecture

## Target
- GTA San Andreas Android 2.00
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

## CLEO and native split
- CLEO scripts are planned for script-level actions and user-editable automation.
- The AML .so owns native frontend registration, game hooks, RenderWare access and operations that need
  native game structures.
- A later bridge will be added only after a stable, documented CLEO interface is selected and tested.

## Current milestone
The first build is a native frontend proof of concept: Pause/Settings tiles, World/Player/Tools screens,
time sliders, weather options, restore-weather and waypoint teleport. This is not yet a device-verified release.
