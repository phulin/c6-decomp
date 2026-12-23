#include "FixedPointT.inl"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/Game/VictoryManager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffab0
PlayerKnowledge::PlayerKnowledge()
    : m_playerId{-1}, m_victoryProgress(0) {}

// Linux XP2 RVA 0x2003e10
void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_playerId = player;
}

} // namespace GameCore::AI
