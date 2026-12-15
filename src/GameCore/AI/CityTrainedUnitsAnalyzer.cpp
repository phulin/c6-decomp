#include "GameCore/AI/CityTrainedUnitsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc490
void CityTrainedUnitsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc4b0
bool CityTrainedUnitsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.City || analysis.CollectionIndex.FoundItem) return false;
    analysis.CollectionIndex.FoundItem = true;
    return true;
}

// Linux XP2 RVA 0x20bc4d0
void CityTrainedUnitsAnalyzer::ClearCollection(GameModifierAnalysis&) const {}

} // namespace GameCore::AI
