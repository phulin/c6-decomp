#include "GameCore/AI/OwnerAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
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

// Linux XP2 RVA 0x20bc7a0
void OwnerAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {}

} // namespace GameCore::AI
