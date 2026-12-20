#include "GameCore/AI/AllianceCitiesAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbe40
void AllianceCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbef0
void AllianceCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
