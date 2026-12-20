#include "GameCore/AI/AllianceUnitsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc190
void AllianceUnitsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) cursor.IteratorIndex = cursor.IteratorIndex2 = cursor.IteratorIndex3 = 0;
}

// Linux XP2 RVA 0x20bc1d0
bool AllianceUnitsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1} || analysis.CollectionIndex.FoundItem)
        return false;
    const auto* units = analysis.Player->GetUnits();
    if (!units) return false;
    const auto& slots = units->GetList().Slots();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (index <= int(slots.LastIndex())) {
        analysis.Unit = slots.GetAtIndex(index++);
        if (analysis.Unit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc2a0
void AllianceUnitsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
