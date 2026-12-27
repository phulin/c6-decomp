#include "GameCore/AI/MajorPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/MajorPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc5f0
void MajorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc600
bool MajorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player->GetTargets().GetKnowledgeBase();
    const auto & playerManager = GameCore::Player::Manager::GetInstance();
    const auto & majorPlayers = playerManager.GetAliveMajors();
    playerManager.GetAliveMinors();

    while (analysis.CollectionIndex.IteratorIndex < majorPlayers.size()) {
        const auto * player = majorPlayers[analysis.CollectionIndex.IteratorIndex];
        if (player->IsAlive()) {
            analysis.Opponent = player->GetID();
            ++analysis.CollectionIndex.IteratorIndex;
            return true;
        }
        ++analysis.CollectionIndex.IteratorIndex;
    }

    return false;
}

// Linux XP2 RVA 0x20bc6a0
void MajorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Opponent = static_cast<PlayerTypes>(-1);
}

} // namespace GameCore::AI
