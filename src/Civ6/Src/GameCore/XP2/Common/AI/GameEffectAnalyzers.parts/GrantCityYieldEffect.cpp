#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantCityYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4b70
GameEffectAnalysis::AnalysisData* GrantCityYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantCityYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("UnitProductionPercent", 0).AsInt();
    if (amount <= 0) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6760, 0x33, 0) GrantCityYieldData;
    data->m_unitCostPercentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20d4ce0
bool GrantCityYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantCityYieldData*>(baseData);
    if (!analysis.City || !analysis.Player) return true;

    const UnitProduction& unitProduction = analysis.Player->GetGrandStrategicAI().GetUnitProduction();
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    int bestCost = 0;
    for (const UnitEfficiencyInfo& unit : unitProduction) {
        const int cost = unitDefs.At(static_cast<unsigned int>(unit.UnitType))->GetCost();
        bestCost = cost < bestCost ? bestCost : cost;
    }

    FixedPoint bonus = data->m_unitCostPercentage * FixedPoint{bestCost};
    FixedPoint bonusValue = ValueManager::NormalizeYields(bonus, data->m_yield, nullptr);
    (void)bonusValue;
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bonus * FixedPoint{0.1f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
