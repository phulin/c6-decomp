#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBuildingYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20be770
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX && yield != UINT32_MAX) {
        const int amount = processor.GetNumericValue("Amount", 0).AsInt();
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            688, 0x33, 0) BuildingYieldData;
        data->m_amount = amount;
        data->m_building = static_cast<BuildingTypes>(building);
        data->m_yield = static_cast<YieldTypes>(yield);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20be900
bool AdjustBuildingYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        FixedPoint bonus = ValueManager::NormalizeYields(data->m_amount, data->m_yield, analysis.Player);
        if (!analysis.City->GetBuildings().HasBuilding(data->m_building)) bonus *= FixedPoint{0.5f};
        FixedPoint normalBonus =
            ValueManager::DiscountIncomeStream(bonus, analysis.DiscountRate, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(bonus, analysis.DiscountRate, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(normalBonus.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
