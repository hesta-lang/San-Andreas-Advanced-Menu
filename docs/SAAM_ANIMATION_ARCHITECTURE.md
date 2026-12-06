# SAAM Animation Architecture

**Status:** incremental implementation  
**Target:** GTA San Andreas Android 2.00, ARM32 (`armeabi-v7a`), AML Core 1.3.0+, Android_Unprotected, RenderWare  
**Reference:** user-supplied TrueMenu video, 91.26 s, 1280x720, approximately 60 fps.

## 1. Evidence rules

The video was reopened and inspected around the Pause/Map sequence. Observations below are limited to what is visible; they do not imply access to TrueMenu source code or its internal implementation.

- **Observed:** directly visible in the supplied recording.
- **Timing range:** bounded by sampled timestamps, not a frame-accurate measurement.
- **Unverified:** the visual cause or exact implementation is unknown.

Do not convert a visual observation into a guessed native game API.

## 2. Reference behavior

| Area | Observation | Engineering interpretation |
|---|---|---|
| Main menu | Vertical menu over a darkened background | Separate page layout and selection/input state |
| Options | Category changes update the settings/detail panels while retaining the page structure | Treat category selection as panel state, not necessarily a full page transition |
| Pause | Pause page shows a centered map preview with navigation categories below | Pause layout is distinct from full Map |
| Pause → Map | Between approximately 34.5 s and 36.0 s the small map preview gives way to a larger map view | A dedicated map-opening transition is plausible; exact transform is not established by these samples |
| Map interaction | From approximately 36 s onward the map scale and visible region change repeatedly | Zoom/pan are map viewport operations, not generic screen transitions |
| Map → Pause | Around 42 s the small Pause map preview is visible again | Reverse navigation restores the Pause presentation; exact interpolation is not measured |
| Backdrop | Pause/Map appears over a dark, soft-focus gameplay backdrop | Whether this is live blur, a cached image, or a game effect is unverified |

The Pause-to-Map sequence must not be represented as one generic fade. It contains at least two conceptually separate behaviors: entering the Map page and manipulating the map viewport.

## 3. SAAM transition architecture

### 3.1 Page transitions
Owns source/destination page state, duration, easing and completion. The existing first slice uses a black foreground scrim that fades away after the game's native menu API has switched to the new screen.

Current limitations:
- only SAAM callbacks request this effect;
- native Back and stock frontend transitions are not intercepted;
- native menu widgets are not individually alpha-modulated;
- the 190 ms default is provisional, not a universal measured constant.

### 3.2 Panel updates
Options categories and similar tabs should update their data/panel state without rebuilding the whole navigation stack unless the native frontend requires it.

### 3.3 Map viewport controller
Separate module responsibilities:
- zoom level and zoom limits;
- pan offset and map bounds;
- cursor and selected location;
- map filters and detail panel;
- opening/closing shared map presentation.

No viewport transform is enabled yet. The current repository does not expose a verified SAAM-owned map renderer or a safe native map input hook. Drawing fake zoom buttons without changing the game's map state would be misleading.

### 3.4 Pause lifecycle
Pause/resume of world simulation must be independent from movement between Pause, Map, Brief, Stats and Options. Internal navigation must not resume and pause the world repeatedly.

## 4. Functional input architecture

Every visible control must map to a semantic action and a game-side callback. A button is not complete merely because it receives touch input or changes its highlight.

Current functional controls:
- World time sliders call the game's clock API.
- Weather option calls the game's weather preset API.
- Restore Natural Weather releases forced weather.
- Player health and armor buttons write the player's current health/armor fields after checking that the player ped exists.
- Wanted Level slider calls the player ped's native wanted-level method.
- Clear Wanted Level sets wanted level to zero.
- Teleport to Waypoint resolves the game's waypoint blip, streams destination collision, finds ground height and teleports the player/current vehicle.

For each new control, document: input source, callback, game API, preconditions, failure behavior and runtime test.

## 5. Module responsibilities

- **MenuStateManager:** logical page and selected subcategory.
- **TransitionManager:** page transition lifecycle only.
- **PanelController:** category-specific panel state.
- **MapController:** map zoom/pan/cursor/filter state.
- **PlayerActions:** health, armor, wanted level and later verified player operations.
- **WorldActions:** clock, weather and other verified world operations.
- **InputManager:** translates touch/controller input to semantic commands.
- **GamePauseController:** owns world pause/resume lifecycle.
- **LayerRenderer:** draws SAAM-owned layers and restores RenderWare states.

## 6. Implementation milestones

### Completed in source (not yet device-verified)
- Native title/Pause/Settings entries and SAAM hub.
- World controls and waypoint teleport.
- Player health/armor restore and wanted-level controls.
- Configurable fade-in reveal for SAAM-owned screen openings.

### Next
1. Verify the ARM32 workflow and install the artifact on GTA SA Android 2.00.
2. Confirm callbacks execute correctly in gameplay and when the player is unavailable.
3. Identify the game's native map screen entry, rendering path and input path.
4. Implement map viewport zoom/pan and Pause↔Map presentation without inventing a parallel map.
5. Hook native Back/page-stack changes only after verifying the exact AML/Android 2.00 symbols.

## 7. Acceptance criteria

- ARM32 build succeeds.
- Each visible control invokes its documented game-side action.
- Unavailable-player cases fail safely and do not dereference null pointers.
- Repeated navigation does not corrupt the native menu stack.
- No false claim of map, save/load, stats, or pause functionality before their native operations are connected.
- Device compatibility is claimed only after testing on the target phone.


## 18. Functional input and action status (2026-12-06)

The current frontend is not a static visual mock-up. The pinned native menu module owns touch/controller selection,
scrolling, option cycling, slider dragging, and callback dispatch. SAAM uses those callbacks for the following
game-side operations:

| Menu control | Actual operation | Status |
|---|---|---|
| Hour / Minute | Calls the game's clock setter | Implemented in code; device test pending |
| Weather | Forces one of eight game weather presets | Implemented in code; device test pending |
| Restore Natural Weather | Releases forced weather | Implemented in code; device test pending |
| Restore Health | Sets player health to the current maximum | Implemented in code; device test pending |
| Restore Armor | Sets player armor to 100 | Implemented in code; device test pending |
| Wanted Level | Calls the player wanted-level setter (0–6) | Implemented in code; device test pending |
| Clear Wanted Level | Sets wanted level to zero | Implemented in code; device test pending |
| Teleport to Waypoint | Finds the radar waypoint, streams the destination and teleports the player/current vehicle | Implemented in code; device test pending |

Actions requiring a loaded player report that condition rather than silently pretending to succeed. The existing
native GTA title/Pause/Settings menus remain in control of their original Resume, New Game, Load Game, Options,
and Quit actions; SAAM has not replaced those game flows with fake equivalents.

The transition engine is still intentionally limited to the fade-in reveal. Map expansion and map pan/zoom are
not implemented because the current SAAM screen stack does not own the stock game's map viewport. A future map
adapter must bind to the actual native map lifecycle and transform its viewport, rather than scaling the entire
screen or merely animating a decorative map image.
