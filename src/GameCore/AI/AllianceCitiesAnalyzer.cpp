#include "GameCore/AI/AllianceCitiesAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameCore/AI/AllianceCitiesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbe40
void AllianceCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbe60
bool AllianceCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) {
        return false;
    }

    const GameCore::Player::Cities & playerCities = analysis.Player->GetCities();
    while (analysis.CollectionIndex.IteratorIndex <= playerCities.GetList().GetLastIndex()) {
        analysis.City = playerCities.GetList().GetAtIndex(analysis.CollectionIndex.IteratorIndex++);
        if (analysis.City) {
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bbef0
void AllianceCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
