#include "FixedPointT.inl"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IRequirementSet.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffab0
PlayerKnowledge::PlayerKnowledge()
    : m_playerId(static_cast<decltype(m_playerId)>(-1)), m_victoryProgress(0) {}

// Linux XP2 RVA 0x1fffad0
void PlayerKnowledge::Update() {
    if (m_playerId == static_cast<GameCore::PlayerTypes>(-1)) {
        return;
    }

    m_victoryProgress = 0;
    const GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(m_playerId);
    const GameCore::Game::VictoryManager & victoryManager =
        GameCore::Context::Globals::GetGame()->GetVictoryManager();

    int totalProgress;
    int curProgress;
    for (const auto & victory : victoryManager.GetVictoryRequirements()) {
        if (victory.TeamId != player.GetTeam()) {
            continue;
        }
        if (!victory.RequirementSet) {
            continue;
        }
        if (victory.RequirementSet->GetProgress(curProgress, totalProgress) &&
            totalProgress > 0) {
            const GameCore::FixedPoint progress =
                GameCore::FixedPoint(curProgress) / GameCore::FixedPoint(totalProgress);
            m_victoryProgress = std::max(m_victoryProgress, progress);
        }
    }
}

// Linux XP2 RVA 0x2003e10
void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_playerId = player;
}

// Linux XP2 RVA 0x20046c0
GameCore::FixedPoint PlayerKnowledge::VictoryProgress() const {
    return m_victoryProgress;
}

} // namespace GameCore::AI
