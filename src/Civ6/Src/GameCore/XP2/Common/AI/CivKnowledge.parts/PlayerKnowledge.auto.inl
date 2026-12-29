#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
namespace GameCore::AI {
inline PlayerKnowledge::PlayerKnowledge()
    : m_playerId(static_cast<decltype(m_playerId)>(-1)), m_victoryProgress(0) {}
}
namespace GameCore::AI {
inline void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_playerId = player;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint PlayerKnowledge::VictoryProgress() const {
    return m_victoryProgress;
}
}
