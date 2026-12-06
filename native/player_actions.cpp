#include "player_actions.h"

#include <algorithm>

#include <plugin-sdk/game_sa/entity/PlayerPed.h>

namespace PlayerActions {

bool RestoreHealth() {
    CPlayerPed *player = FindPlayerPed ? FindPlayerPed(-1) : nullptr;
    if (!player)
        return false;

    player->m_fHealth = player->m_fMaxHealth;
    return true;
}

bool RestoreArmor() {
    CPlayerPed *player = FindPlayerPed ? FindPlayerPed(-1) : nullptr;
    if (!player)
        return false;

    player->m_fArmour = 100.0f;
    return true;
}

bool SetWantedLevel(int level) {
    CPlayerPed *player = FindPlayerPed ? FindPlayerPed(-1) : nullptr;
    if (!player)
        return false;

    player->SetWantedLevel(std::max(0, std::min(level, 6)));
    return true;
}

} // namespace PlayerActions
