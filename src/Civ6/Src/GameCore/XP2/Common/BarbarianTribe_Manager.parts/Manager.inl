#pragma once

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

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
