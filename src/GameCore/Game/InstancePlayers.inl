#pragma once

#include "GameCore/Game/Instance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x24251c0
inline const GameCore::Player::Manager & Instance::GetPlayerManager() const {
    return *m_pkPlayers;
}

} // namespace GameCore::Game
