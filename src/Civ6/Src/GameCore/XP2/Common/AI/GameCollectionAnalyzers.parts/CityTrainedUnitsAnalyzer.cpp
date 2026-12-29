#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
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

} // namespace GameCore::AI
