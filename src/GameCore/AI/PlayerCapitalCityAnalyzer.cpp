#include "GameCore/AI/PlayerCapitalCityAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc7b0
void PlayerCapitalCityAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
    analysis.CollectionIndex.FoundItem = false;
}

// Linux XP2 RVA 0x20bc7c0
bool PlayerCapitalCityAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (analysis.CollectionIndex.FoundItem || !analysis.Player) return false;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [slot, city] : cities->GetList()) {
        if (!city.IsCapital()) continue;
        analysis.City = &city;
        analysis.CollectionIndex.FoundItem = true;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc8b0
void PlayerCapitalCityAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
