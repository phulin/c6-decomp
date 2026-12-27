#include "GameCore/AI/MajorMinorPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/MajorMinorPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc4e0
void MajorMinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc4f0
bool MajorMinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const GameCore::Player::Manager & playerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::List & majorPlayers = playerManager.GetAliveMajors();
    const GameCore::Player::List & minorPlayers = playerManager.GetAliveMinors();

    while (analysis.CollectionIndex.IteratorIndex < majorPlayers.size() + minorPlayers.size()) {
        GameCore::Player::Instance * pkPlayer;
        if (analysis.CollectionIndex.IteratorIndex < majorPlayers.size()) {
            pkPlayer = majorPlayers[analysis.CollectionIndex.IteratorIndex];
        } else {
            pkPlayer = minorPlayers[analysis.CollectionIndex.IteratorIndex - majorPlayers.size()];
        }

        if (pkPlayer->IsAlive()) {
            analysis.Player = pkPlayer;
            return true;
        }

        ++analysis.CollectionIndex.IteratorIndex;
    }

    return false;
}

// Linux XP2 RVA 0x20bc5e0
void MajorMinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI
