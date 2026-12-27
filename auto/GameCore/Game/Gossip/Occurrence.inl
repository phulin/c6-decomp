#pragma once
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Game::Gossip {
inline GameCore::GossipTypes Occurrence::GetType() const { return m_eType; }
}
namespace GameCore::Game::Gossip {
inline AutoVariableString Occurrence::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x100);
    returnVal.sprintf("m_eType = %i, m_iGameTurn = %i, m_eViewedPlayer = %i",
                      m_eType, m_iGameTurn, m_eViewedPlayer);
    return returnVal;
}
}
