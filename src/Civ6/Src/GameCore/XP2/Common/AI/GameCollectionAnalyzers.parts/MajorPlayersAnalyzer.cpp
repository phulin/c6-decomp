#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

#include "au/GameCore/AI/OwnerAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc770
void OwnerAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
}

// Linux XP2 RVA 0x20bc780
bool OwnerAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.CollectionIndex.FoundItem) return false;
    analysis.CollectionIndex.FoundItem = true;
    return true;
}

} // namespace GameCore::AI
