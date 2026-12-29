#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "au/GameCore/AI/AdjustUnitProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf3a0
GameEffectAnalysis::AnalysisData* AdjustUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    UnitProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (type != UINT32_MAX && amount != 0) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5278, 0x33, 0) UnitProductionData;
        data->m_multiplier = float(amount) * 0.01f;
        data->m_unit = UnitTypes(int(type));

        if (Definitions::GetUnitDefinitions().At(type)->GetPrereqTechReference()) {
            data->m_requiredTech = TechTypes(Definitions::GetUnitDefinitions().At(type)->GetPrereqTechReference()->GetCollectionIndex());
        } else {
            data->m_requiredTech = TechTypes::NO_TECH;
        }
    }
    return data;
}

// Linux XP2 RVA 0x20cf560
bool AdjustUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const UnitProductionData*>(baseData);
    const int cost = analysis.Player->GetUnits().GetCost(data->m_unit);
    (void)cost;

    for (const auto& city : analysis.Player->GetCities().GetList()) {
        if (analysis.City && analysis.City != &city) continue;

        const int turnsToBuildWithout = city.GetBuildQueue().GetTurnsLeft(
            data->m_unit, GameCore::MilitaryFormationTypes(0), FixedPoint{0});
        (void)turnsToBuildWithout;
        const int turnsToBuildWith = city.GetBuildQueue().GetTurnsLeft(
            data->m_unit, GameCore::MilitaryFormationTypes(0), data->m_multiplier);
        int endTurn = analysis.TimeHorizon;
        if (analysis.StartTurn + turnsToBuildWith < analysis.TimeHorizon) endTurn = analysis.StartTurn + turnsToBuildWith;

        const auto& cityAi = city.GetCityBuildAI();
        const auto baseOdds = cityAi.OddsOfBuilding(data->m_unit, analysis.TimeHorizon);
        auto perTurnBonus = baseOdds * cityAi.GetCityYield(GameCore::YIELD_PRODUCTION) * data->m_multiplier;
        const FixedPoint normalBonus =
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue +=
            ValueManager::NormalizeYields(normalBonus, GameCore::YIELD_PRODUCTION, nullptr).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
