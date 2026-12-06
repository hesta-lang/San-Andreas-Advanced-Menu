#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/menu/menu.h>
#include <plugin-sdk/game_sa/Events.h>

#include <src/logic.h>
#include <src/menu_demo.h>
#include <src/transition_overlay.h>

MYMOD(hesta.saam, SAAM, 0.1, hesta_lang)

ON_MOD_LOAD() {
    logger->SetTag("SAAM");
    logger->Info("San Andreas Advanced Menu loading");

    // Register entries in the game's native frontend menus.
    Menu::Init();

    // The overlay only draws a short transition scrim over SAAM-owned screens.
    // If RenderWare initialization fails, the native menu remains functional without animation.
    if (SAAM::TransitionOverlay::Init())
        Events::shutdownRwEvent += SAAM::TransitionOverlay::Shutdown;

    MenuDemo::Init("SAAM");

    Events::shutdownRwEvent += Logic::Shutdown;
    logger->Info("Native menu registration completed");
}
