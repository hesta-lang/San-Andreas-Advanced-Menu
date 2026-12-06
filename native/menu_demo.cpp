#include "menu_demo.h"

#include <mod/logger.h>
#include <mod/menu/menu.h>
#include <src/logic.h>
#include <src/transition_overlay.h>

namespace MenuDemo {
namespace {
int g_hour = 12;
int g_minute = 0;
int g_weather = 0;

void OpenScreenWithFade(void *data) {
    if (!data)
        return;

    SAAM::TransitionOverlay::StartFadeIn(190);
    Menu::Open(static_cast<Menu::Screen *>(data));
}

void OnHourChanged(int, int value, void *) {
    g_hour = value;
    Logic::SetTime(g_hour, g_minute);
}

void OnMinuteChanged(int, int value, void *) {
    g_minute = value;
    Logic::SetTime(g_hour, g_minute);
}

void OnWeatherChanged(int, int value, void *) {
    g_weather = value;
    Logic::SetWeatherPreset(g_weather);
}

void OnRestoreWeather(void *) {
    Logic::RestoreWeather();
    logger->Info("SAAM: natural weather restored");
}

void OnTeleport(void *) {
    logger->Info("SAAM: %s", Logic::TeleportToWaypoint());
}
} // namespace

void Init(const char *modName) {
    Menu::List *world = Menu::NewList("World");
    world->AddSlider("Hour", 0, 23, g_hour, OnHourChanged);
    world->AddSlider("Minute", 0, 59, g_minute, OnMinuteChanged);
    world->AddOption("Weather", {"Sunny (LA)", "Extra Sunny", "Cloudy", "Sunny (SF)",
                                 "Rainy (SF)", "Foggy (SF)", "Desert", "Sandstorm"},
                     g_weather, OnWeatherChanged);
    world->AddButton("Restore Natural Weather", OnRestoreWeather);

    Menu::List *player = Menu::NewList("Player");
    player->AddLabel("Status", "Native menu ready");
    player->AddLabel("Modules", "More features planned");

    Menu::List *tools = Menu::NewList("Tools");
    tools->AddButton("Teleport to Waypoint", OnTeleport);

    Menu::Carousel *root = Menu::NewCarousel();
    root->AddTile("World", "menu_mainsettings", OpenScreenWithFade, world);
    root->AddTile("Player", "menu_mainstats", OpenScreenWithFade, player);
    root->AddTile("Tools", "menu_mainplay", OpenScreenWithFade, tools);

    // The title, Pause and Settings entries open the same native SAAM hub.
    // The fade is an overlay reveal; the stock GTA frontend remains responsible for menu rendering.
    Menu::AddTile(Menu::Location::MainMenu, modName, "menu_mainsettings", OpenScreenWithFade, root);
    Menu::AddTile(Menu::Location::Pause, modName, "menu_mainsettings", OpenScreenWithFade, root);
    Menu::AddTile(Menu::Location::Settings, modName, "menu_mainsettings", OpenScreenWithFade, root);
    Menu::AddLabel(Menu::Tab::Game, "SAAM", "0.1 - ARM32");
}
} // namespace MenuDemo
