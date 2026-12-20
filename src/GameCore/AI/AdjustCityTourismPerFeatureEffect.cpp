#include "GameCore/AI/AdjustCityTourismPerFeatureEffect.hpp"

#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Simulation/CityEffectAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3090
GameEffectAnalysis::AnalysisData* AdjustCityTourismPerFeatureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityTourismFeatureData::m_Amount);
}

// Linux XP2 RVA 0x20c3180
bool AdjustCityTourismPerFeatureEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    using Hex = Simulation::FoundCity::CityHexspace;
    unsigned count = 0;
    const int size = int(Hex::GetNumPlots());
    for (int index = 0; index < size; ++index) {
        const auto* cell = Hex::GetPlotFromCityIndex(map->grid, *analysis.City, index);
        if (!cell) continue;
        const auto* plot = map->BorrowPlot(cell->index);
        if (plot && plot->GetFeature().GetType() != -1) ++count;
    }
    Simulation::AICities::AddTourism(analysis, FixedPoint{int(count + unsigned(data->m_Amount))});
    return true;
}

// Linux XP2 RVA 0x20de180
AdjustCityTourismPerFeatureEffect::CityTourismFeatureData::CityTourismFeatureData() = default;

// Linux XP2 RVA 0x20e1210
AdjustCityTourismPerFeatureEffect::CityTourismFeatureData::~CityTourismFeatureData() = default;

} // namespace GameCore::AI
