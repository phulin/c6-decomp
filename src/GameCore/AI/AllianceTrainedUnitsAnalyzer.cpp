#include "GameCore/AI/AllianceTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "au/GameCore/AI/AllianceTrainedUnitsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc0e0
void AllianceTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    analysis.CollectionIndex.FoundItem = false;
}

// Linux XP2 RVA 0x20bc100
bool AllianceTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1) || analysis.CollectionIndex.FoundItem)
        return false;
    analysis.CollectionIndex.FoundItem = true;
    return true;
}

// Linux XP2 RVA 0x20bc130
void AllianceTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}

} // namespace GameCore::AI
