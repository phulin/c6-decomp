#include "GameCore/AI/PlayerUnitsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bccc0
void PlayerUnitsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
    if (analysis.Player) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcce0
bool PlayerUnitsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto& units = analysis.Player->GetUnits()->GetList();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    // SlotOrder compares the low 16 bits first, regardless of creation serial.
    if (index > 0xffff) return false;
    for (auto it = units.lower_bound(unsigned(index)); it != units.end(); ++it) {
        index = int(it->first & 0xffff) + 1;
        analysis.Unit = &it->second;
        if (!analysis.Unit->operations.IsDelayedDeath()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bcd70
void PlayerUnitsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
