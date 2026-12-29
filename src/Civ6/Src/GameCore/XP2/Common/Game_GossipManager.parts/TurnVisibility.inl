#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x2756a20
inline TurnVisibility::TurnVisibility() : m_iTurn(0), m_cViewingPlayer(-1), m_cViewedPlayer(-1),
      m_cVisibility(-1), m_cSource(-1), m_iSourceNameIndex(-1) {}

// Linux XP2 RVA 0x2756c90
inline TurnVisibility::TurnVisibility(const TurnVisibility& rhs)
    : m_iTurn(rhs.m_iTurn), m_cViewingPlayer(rhs.m_cViewingPlayer),
      m_cViewedPlayer(rhs.m_cViewedPlayer), m_cVisibility(rhs.m_cVisibility),
      m_cSource(rhs.m_cSource), m_iSourceNameIndex(rhs.m_iSourceNameIndex) {}

// Linux XP2 RVA 0x2756e20
inline int TurnVisibility::GetVisibility() const {
    return m_cVisibility;
}

// Linux XP2 RVA 0x2756fd0
inline GameCore::PlayerTypes TurnVisibility::GetViewedPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewedPlayer);
}

} // namespace GameCore::Game::Gossip
