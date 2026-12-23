#pragma once

#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2ca9910
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) {
    m_eFromPlayer = ePlayer;
}

// Linux XP2 RVA 0x2ca9920
inline void Instance::SetToPlayer(PlayerTypes ePlayer) {
    m_eToPlayer = ePlayer;
}

} // namespace GameCore::Diplomacy::Deal::Item
