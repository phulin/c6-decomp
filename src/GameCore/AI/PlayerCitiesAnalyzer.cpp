#include "GameCore/AI/PlayerCitiesAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bca60
void PlayerCitiesAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.IteratorIndex2 = 0;
    }
}

// Linux XP2 RVA 0x20bca80
bool PlayerCitiesAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    auto& index = analysis.CollectionIndex;
    while (index.IteratorIndex <= cities->GetLastIndex()) {
        analysis.City = cities->GetAtIndex(index.IteratorIndex++);
        if (!analysis.City || analysis.City->IsDelayedDeath()) continue;
        ++index.IteratorIndex2;
        return true;
    }
    // XP2 pads smaller empires to five subjects, with a null city.
    if (index.IteratorIndex2++ > 4) return false;
    analysis.City = nullptr;
    return true;
}

// Linux XP2 RVA 0x20bcb40
void PlayerCitiesAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
