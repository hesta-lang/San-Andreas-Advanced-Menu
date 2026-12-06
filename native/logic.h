#pragma once

#include <initializer_list>
#include <string>

class MusicPlayer;

namespace Logic {
std::string FindAsset(std::initializer_list<const char *> names);
bool IsPlayerReady();
bool IsGameMenuShowing();
void SetTime(int hour, int minute);
inline constexpr int weatherPresetCount = 8;
extern const char *const weatherPresetNames[weatherPresetCount];
void SetWeatherPreset(int index);
void RestoreWeather();
const char *TeleportToWaypoint();

// Player actions used by SAAM's native menu callbacks. Game thread only.
const char *RestoreHealth();
const char *RestoreArmor();
const char *ClearWantedLevel();
const char *SetWantedLevel(int level);

MusicPlayer &Music();
const char *PlayMusic(float volume, bool looping);
void Shutdown();
} // namespace Logic
