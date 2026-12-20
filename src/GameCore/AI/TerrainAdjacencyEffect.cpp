#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/AI/TerrainAdjacencyEffect.hpp"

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

// Linux XP2 RVA 0x20d73a0
GameEffectAnalysis::AnalysisData* TerrainAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto terrain = processor.GetDefinitionIndex("TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || terrain == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<TerrainData>();
    data->m_amount = amount;
    data->m_district = DistrictTypes(int(district));
    data->m_terrain = TerrainTypes(int(terrain));
    data->m_yield = YieldTypes(int(yield));
    return data.release();
}

// Linux XP2 RVA 0x20d7560
bool TerrainAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TerrainData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto* districts = analysis.City->GetDistricts().production;
    const auto* district = districts ? districts->GetDistrict(int(data->m_district), false) : nullptr;
    const auto location = district ? map->grid.GetPlotXY(district->plot) : analysis.City->GetLocation();
    const HEXVec_i center(location.x, location.y);
    unsigned count = 0;
    // Linux XP2 RVA 0x20dcaf0
    // Linux XP2 RVA 0x20dcb60
    auto visit = [&](const HEXVec_i& point) {
        const auto* cell = map->grid.GetPlotAtHex(point.i, point.j);
        const auto* plot = cell ? map->BorrowPlot(cell->index) : nullptr;
        if (plot && plot->tile().GetTerrainType() == int(data->m_terrain)) ++count;
    };
    Hex::EnumerateNeighborhood(center, district ? 1 : 3, visit);
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{int(count * unsigned(data->m_amount))},
                                          data->m_yield, analysis.Player);
    return true;
}

// Linux XP2 RVA 0x20e02c0
TerrainAdjacencyEffect::TerrainData::TerrainData() = default;

// Linux XP2 RVA 0x20e22e0
TerrainAdjacencyEffect::TerrainData::~TerrainData() = default;

} // namespace GameCore::AI
