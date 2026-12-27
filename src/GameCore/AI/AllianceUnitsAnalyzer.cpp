#include "GameCore/AI/AllianceUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameCore/AI/AllianceUnitsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc190
void AllianceUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) {
        cursor.IteratorIndex = cursor.IteratorIndex2 = 0;
        cursor.IteratorIndex3 = 0;
    }
}

// Linux XP2 RVA 0x20bc1d0
bool AllianceUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    auto& cursor = analysis.CollectionIndex;
    if (analysis.Player == nullptr) return false;
    if (analysis.Opponent == static_cast<GameCore::PlayerTypes>(-1)) return false;
    if (cursor.FoundItem) return false;

    while (cursor.IteratorIndex <= analysis.Player->GetUnits().GetList().GetLastIndex()) {
        analysis.Unit = analysis.Player->GetUnits().GetList().GetAtIndex(cursor.IteratorIndex++);
        if (analysis.Unit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc2a0
void AllianceUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
