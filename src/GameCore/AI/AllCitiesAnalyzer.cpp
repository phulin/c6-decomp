#include "GameCore/AI/AllCitiesAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bb910
void AllCitiesAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
    analysis.CollectionIndex.FoundItem = false;
    if (analysis.Player) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bb940
bool AllCitiesAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto& cities = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (index < int(cities.size())) {
        const auto id = cities[index++].GetId();
        const auto* map = Context::Globals::GetMap();
        if (!map) throw std::logic_error("known city analysis needs the active map");
        analysis.City = City::CManager::GetCity(id, map->GetImprovementBuilder());
        if (analysis.City) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bba00
void AllCitiesAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
