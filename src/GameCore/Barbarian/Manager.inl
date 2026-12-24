#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263d2d0
inline ClansManager& Manager::EditClansManager() {
    return m_kClansManager.edit();
}

// Linux XP2 RVA 0x263cdd0
inline TribeInstanceVector & Manager::EditTribes() {
    return m_tribes.edit();
}

// Linux XP2 RVA 0x263d340
inline const Player::Instance * Manager::GetPlayer() const {
    return m_player;
}

} // namespace GameCore::Barbarian
