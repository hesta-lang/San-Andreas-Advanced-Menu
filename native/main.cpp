#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/menu/menu.h>
#include <plugin-sdk/game_sa/Events.h>

#include <src/logic.h>
#include <src/menu_demo.h>

MYMOD(hesta.saam, SAAM, 0.1, hesta_lang)

ON_MOD_LOAD() {
    logger->SetTag("SAAM");
    logger->Info("San Andreas Advanced Menu loading");

    // Register entries in the game's native frontend menus.
    Menu::Init();
    MenuDemo::Init("SAAM");

    Events::shutdownRwEvent += Logic::Shutdown;
    logger->Info("Native menu registration completed");
}
