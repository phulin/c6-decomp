#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2004220
inline const GameCore::AI::ArmyKnowledge & CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    return m_playerArmies[int(player)];
}

} // namespace GameCore::AI
