#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27227d0
inline Instance& Manager::EditVisibility(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) {
        if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
        const int player = static_cast<int>(ePlayer);
        if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
        return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
    }
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2722830
inline const Instance& Manager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    if (ePlayer != PlayerTypes::NO_PLAYER) {
        if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
        const int player = static_cast<int>(ePlayer);
        if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
        return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
    }
    return *m_pkNoVisibility;
}

} // namespace GameCore::Cache::Map::Player::Visibility
