#include "GameCore/AI/PlayerUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/PlayerUnitsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bccc0
void PlayerUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    if (analysis.Player) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcce0
bool PlayerUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) {
        return false;
    }

    while (analysis.CollectionIndex.IteratorIndex <=
           analysis.Player->GetUnits().GetList().GetLastIndex()) {
        analysis.Unit = analysis.Player->GetUnits().GetList().GetAtIndex(
            analysis.CollectionIndex.IteratorIndex++);
        if (analysis.Unit && !analysis.Unit->IsDelayedDeath()) {
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bcd70
void PlayerUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
