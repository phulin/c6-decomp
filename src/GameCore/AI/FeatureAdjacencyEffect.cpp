#include "GameCore/Definition/Feature.hpp"
#include "GameCore/AI/FeatureAdjacencyEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "Hex/EnumerateNeighborhood.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1c90
GameEffectAnalysis::AnalysisData* FeatureAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || feature == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<FeatureData>();
    data->m_amount = amount;
    data->m_district = DistrictTypes(int(district));
    data->m_feature = FeatureTypes(int(feature));
    data->m_yield = YieldTypes(int(yield));
    return data.release();
}

// Linux XP2 RVA 0x20d1e50
bool FeatureAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (!analysis.City->m_pCityBuildAI ||
        !analysis.City->GetCityBuildAI().HasFeature(data->m_feature, true, true)) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto* districts = analysis.City->GetDistricts().production;
    const auto* district = districts ? districts->GetDistrict(int(data->m_district), false) : nullptr;
    const auto location = district ? map->grid.GetPlotXY(district->plot) : analysis.City->GetLocation();
    const HEXVec_i center(location.x, location.y);
    unsigned count = 0;
    // Linux XP2 RVA 0x20dc8e0
    // Linux XP2 RVA 0x20dc950
    auto visit = [&](const HEXVec_i& point) {
        const auto* cell = map->grid.GetPlotAtHex(point.i, point.j);
        const auto* plot = cell ? map->BorrowPlot(cell->index) : nullptr;
        if (plot && plot->GetFeature().GetType() == int(data->m_feature)) ++count;
    };
    Hex::EnumerateNeighborhood(center, district ? 1 : 3, visit);
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{int(count * unsigned(data->m_amount))},
                                          data->m_yield, analysis.Player);
    return true;
}

// Linux XP2 RVA 0x20df9d0
FeatureAdjacencyEffect::FeatureData::FeatureData() = default;

// Linux XP2 RVA 0x20e1e90
FeatureAdjacencyEffect::FeatureData::~FeatureData() = default;

} // namespace GameCore::AI
