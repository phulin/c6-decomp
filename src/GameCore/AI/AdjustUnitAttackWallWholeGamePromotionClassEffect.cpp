#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdb70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallWholeGamePromotionClassEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4900, 0x33, 0) AttackPromotionClassData;
    const bool enable = processor.GetBooleanValue("Enable", true);
    data->m_enable = enable;
    data->m_ClassTag = UnitPromotionClassTypes(processor.GetDefinitionIndex(
        "PromotionClass", Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20cdc70
bool AdjustUnitAttackWallWholeGamePromotionClassEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const AttackPromotionClassData*>(baseData);
    if (!data->m_enable) return true;
    if (data->m_ClassTag == static_cast<UnitPromotionClassTypes>(-1)) return true;

    const int numUnits = analysis.Player->GetStats().GetNumUnitsOfPromotionClass(data->m_ClassTag);
    FixedPointT<8> modifierBonus = ValueManager::NormalizePseudoYields(
        FixedPoint{numUnits}, GameCore::PSEUDOYIELD_UNIT_COMBAT,
        analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        modifierBonus, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
