#pragma once

#include "GameCore/Cache/Player/Manager.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x2715d10
inline bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && m_aIDToIndex[unsigned(ePlayer)] != -1;
}

} // namespace GameCore::Cache::Player
