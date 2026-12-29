#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/TerrainAdjacencyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d73a0
GameEffectAnalysis::AnalysisData* TerrainAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TerrainData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto terrain = processor.GetDefinitionIndex("TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || terrain == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7536, 0x33, 0) TerrainData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_terrain = TerrainTypes(int(terrain));
    data->m_district = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d7560
bool TerrainAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TerrainData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    const auto* district = analysis.City->GetDistricts().GetDistrict(data->m_district, false);
    if (district) {
        const HEXVec_i location(district->GetLocation().x, district->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numNeighbors = 0;
        // Linux XP2 RVA 0x20dcaf0
        auto checkTerrainFcn = [&map, &numNeighbors, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetTerrainType() == data->m_terrain) ++numNeighbors;
        };
        Hex::EnumerateNeighborhood(location, 1, checkTerrainFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numNeighbors * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    } else {
        const HEXVec_i location(analysis.City->GetLocation().x, analysis.City->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numTiles = 0;
        // Linux XP2 RVA 0x20dcb60
        auto checkTerrainFcn = [&map, &numTiles, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetTerrainType() == data->m_terrain) ++numTiles;
        };
        Hex::EnumerateNeighborhood(location, 3, checkTerrainFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numTiles * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
