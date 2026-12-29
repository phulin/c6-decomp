#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2ca9910
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) {
    m_eFromPlayer = ePlayer;
}

// Linux XP2 RVA 0x2ca9920
inline void Instance::SetToPlayer(PlayerTypes ePlayer) {
    m_eToPlayer = ePlayer;
}

// Linux XP2 RVA 0x206f330
inline int Instance::GetDuration() const { return m_iDuration; }

// Linux XP2 RVA 0x206f240
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x206f250
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2c6dab0
inline void Instance::SetPlayers(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
}

// Linux XP2 RVA 0x2c6a0d0
inline uint Instance::GetID() const { return m_id; }

// Linux XP2 RVA 0x2c6fe60
inline void Instance::SetParentID(uint uiID) { m_uiParentID = uiID; }

} // namespace GameCore::Diplomacy::Deal::Item
