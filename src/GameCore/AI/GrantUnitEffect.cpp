#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantUnitEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantUnitEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6420
GameEffectAnalysis::AnalysisData* GrantUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantUnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 1).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7245, 0x33, 0) GrantUnitData;
    data->m_amount = amount;
    data->m_unit = UnitTypes(type);
    return data;
}

// Linux XP2 RVA 0x20d6560
bool GrantUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantUnitData*>(baseData);
    if (!analysis.City) return true;

    const int cost = analysis.Player->GetUnits().GetCost(data->m_unit);
    const int amount = data->m_amount;
    const UnitTypes unit = data->m_unit;
    const int valuedCost = ValueManager::Value(
        unit, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, *analysis.City).AsInt();
    int unitCost = cost;
    if (cost < valuedCost) unitCost = valuedCost;
    const int bonus = static_cast<int>(static_cast<unsigned int>(unitCost) *
                                       static_cast<unsigned int>(amount));
    analysis.ExpectedBonusValue += bonus;
    return true;
}

} // namespace GameCore::AI
