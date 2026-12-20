#include "GameCore/AI/CityPlotYieldAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc3b0
void CityPlotYieldAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc3d0
bool CityPlotYieldAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    using Hex = Simulation::FoundCity::CityHexspace;
    if (!analysis.City) return false;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    auto& index = analysis.CollectionIndex.IteratorIndex;
    const int count = int(Hex::GetNumPlots());
    while (index < count) {
        const auto* cell = Hex::GetPlotFromCityIndex(map->grid, *analysis.City, index++);
        if (!cell) continue;
        const auto* plot = map->BorrowPlot(cell->index);
        if (Simulation::TeleportOperations::GetOwningCity(plot->tile()) != analysis.City->GetComponentID()) continue;
        analysis.Plot = plot;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc480
void CityPlotYieldAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Plot = nullptr;
}

} // namespace GameCore::AI
