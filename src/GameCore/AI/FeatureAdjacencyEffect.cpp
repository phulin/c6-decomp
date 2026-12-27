#include "GameCore/PlotCoordXY.inl"
#include "HEXVecConstructors.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/FeatureAdjacencyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "HEXVec_i.hpp"
#include "Hex/EnumerateNeighborhood.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/FeatureAdjacencyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1c90
GameEffectAnalysis::AnalysisData* FeatureAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    FeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || feature == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5962, 0x33, 0) FeatureData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_feature = FeatureTypes(int(feature));
    data->m_district = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d1e50
bool FeatureAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const FeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (!analysis.City->GetCityBuildAI().HasFeature(data->m_feature, true, true)) return true;

    const auto* district = analysis.City->GetDistricts().GetDistrict(data->m_district, false);
    if (district) {
        const HEXVec_i location(district->GetLocation().x, district->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numNeighbors = 0;
        // Linux XP2 RVA 0x20dc8e0
        auto checkFeatureFcn = [&map, &numNeighbors, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetFeatureType() == data->m_feature) ++numNeighbors;
        };
        Hex::EnumerateNeighborhood(location, 1, checkFeatureFcn);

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
        // Linux XP2 RVA 0x20dc950
        auto checkFeatureFcn = [&map, &numTiles, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetFeatureType() == data->m_feature) ++numTiles;
        };
        Hex::EnumerateNeighborhood(location, 3, checkFeatureFcn);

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
