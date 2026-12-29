#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
