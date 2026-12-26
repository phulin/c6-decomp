#pragma once

#include "GameCore/AI/CivKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2004220
inline const GameCore::AI::ArmyKnowledge & CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    return m_playerArmies[int(player)];
}

} // namespace GameCore::AI
