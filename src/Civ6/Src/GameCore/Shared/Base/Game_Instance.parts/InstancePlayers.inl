#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x24251c0
inline const GameCore::Player::Manager & Instance::GetPlayerManager() const {
    return *m_pkPlayers;
}

} // namespace GameCore::Game
