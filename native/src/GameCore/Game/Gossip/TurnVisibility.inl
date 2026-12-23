#pragma once

#include "GameCore/Game/Gossip/TurnVisibility.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x2756a20
inline TurnVisibility::TurnVisibility() : m_iTurn(0), m_cViewingPlayer(-1), m_cViewedPlayer(-1),
      m_cVisibility(-1), m_cSource(-1), m_iSourceNameIndex(-1) {}

} // namespace GameCore::Game::Gossip
