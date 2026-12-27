#include "GameCore/AI/CityTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "au/GameCore/AI/CityTrainedUnitsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc490
void CityTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc4b0
bool CityTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.City || analysis.CollectionIndex.FoundItem) return false;
    analysis.CollectionIndex.FoundItem = true;
    return true;
}

// Linux XP2 RVA 0x20bc4d0
void CityTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}

} // namespace GameCore::AI
