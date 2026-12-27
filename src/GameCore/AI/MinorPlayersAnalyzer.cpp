#include "GameCore/AI/MinorPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/MinorPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc6b0
void MinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc6c0
bool MinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player->GetTargets().GetKnowledgeBase();
    const auto & players = GameCore::Player::Manager::GetInstance().GetAliveMinors();
    while (analysis.CollectionIndex.IteratorIndex < players.size()) {
        const auto * player = players[analysis.CollectionIndex.IteratorIndex];
        if (player->IsAlive()) {
            analysis.Opponent = player->GetID();
            return true;
        }
        ++analysis.CollectionIndex.IteratorIndex;
    }
    return false;
}

// Linux XP2 RVA 0x20bc760
void MinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Opponent = static_cast<GameCore::PlayerTypes>(-1);
}

} // namespace GameCore::AI
