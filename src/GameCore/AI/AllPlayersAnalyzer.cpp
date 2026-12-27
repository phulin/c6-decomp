#include "GameCore/AI/AllPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/AllPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbbc0
void AllPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = analysis.Player != nullptr;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbbe0
bool AllPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.CollectionIndex.FoundItem) {
        analysis.CollectionIndex.IteratorIndex = 64;
        analysis.CollectionIndex.FoundItem = false;
        return true;
    }

    while (analysis.CollectionIndex.IteratorIndex < 64) {
        const GameCore::PlayerTypes ePlayer =
            static_cast<GameCore::PlayerTypes>(analysis.CollectionIndex.IteratorIndex++);
        if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER && analysis.Player &&
            analysis.Player->GetID() != ePlayer) {
            continue;
        }

        if (GameCore::Player::Manager::GetInstance().IsValid(ePlayer)) {
            const GameCore::Player::Instance & player =
                GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
            if (player.IsAlive()) {
                analysis.Player = &player;
                return true;
            }
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bbca0
void AllPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI
