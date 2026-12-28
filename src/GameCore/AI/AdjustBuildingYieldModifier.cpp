#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingYieldModifier.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBuildingYieldModifier.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bea50
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldModifier::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX && yield != UINT32_MAX) {
        const int amount = processor.GetNumericValue("Amount", 0).AsInt();
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            887, 0x33, 0) BuildingYieldData;
        data->m_amount = amount / 100;
        data->m_building = BuildingTypes(int(building));
        data->m_yield = YieldTypes(int(yield));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bec20
bool AdjustBuildingYieldModifier::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        if (analysis.City->GetBuildings().HasBuilding(data->m_building)) {
            const auto bonus = ValueManager::NormalizeYields(
                analysis.City->CalculateYieldFromOwnedBuilding(data->m_building, data->m_yield) * data->m_amount,
                data->m_yield, analysis.Player);
            const auto normalBonus = ValueManager::DiscountTimedIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
            analysis.ExpectedBonusValue += normalBonus.AsInt();
        }
        return true;
    }
    return true;
}

} // namespace GameCore::AI
