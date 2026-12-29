#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantSpyEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6280
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantSpyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7212, 0x33, 0) SpyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d6370
bool GrantSpyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const SpyData*>(baseData);
    if (analysis.Player) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{data->m_amount}, PSEUDOYIELD_UNIT_SPY,
                analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
        2371, 0x33, 0) GrantUnitData;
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
