#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263d2d0
inline ClansManager& Manager::EditClansManager() {
    return m_kClansManager.edit();
}

} // namespace GameCore::Barbarian
