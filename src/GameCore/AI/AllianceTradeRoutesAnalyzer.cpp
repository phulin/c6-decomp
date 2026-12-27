#include "GameCore/AI/AllianceTradeRoutesAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "au/GameCore/AI/AllianceTradeRoutesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc140
void AllianceTradeRoutesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
}

// Linux XP2 RVA 0x20bc150
bool AllianceTradeRoutesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1) || analysis.CollectionIndex.FoundItem)
        return false;
    analysis.CollectionIndex.FoundItem = true;
    return true;
}

// Linux XP2 RVA 0x20bc180
void AllianceTradeRoutesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis &) const {}

} // namespace GameCore::AI
