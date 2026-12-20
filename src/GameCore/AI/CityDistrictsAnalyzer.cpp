#include "GameCore/AI/CityDistrictsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc2b0
void CityDistrictsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc2d0
bool CityDistrictsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.City) return false;
    const auto* districts = analysis.City->GetDistricts().production;
    if (!districts) return false;
    const int count = districts->GetNumDistricts(false, false, false, false, false);
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (index < count) {
        const auto* work = districts->GetDistrictByIndex(index++);
        analysis.DistrictInstance = work ? work->native : nullptr;
        analysis.Plot = nullptr;
        if (!analysis.DistrictInstance) continue;
        const auto* map = Context::Globals::GetMap();
        if (map) {
            const auto* plot = analysis.DistrictInstance->GetPlot(map->grid);
            if (plot) analysis.Plot = map->BorrowPlot(plot->index);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc390
void CityDistrictsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.DistrictInstance = nullptr;
    analysis.Plot = nullptr;
}

} // namespace GameCore::AI
