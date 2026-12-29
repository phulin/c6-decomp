#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
