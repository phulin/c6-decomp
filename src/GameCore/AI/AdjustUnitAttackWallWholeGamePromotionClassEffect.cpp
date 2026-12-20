#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdb70
GameEffectAnalysis::AnalysisData* AdjustUnitAttackWallWholeGamePromotionClassEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<AttackPromotionClassData>();
    data->m_enable = processor.GetBooleanValue("Enable", true);
    data->m_ClassTag = UnitPromotionClassTypes(processor.GetDefinitionIndex(
        "PromotionClass", Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20cdc70
bool AdjustUnitAttackWallWholeGamePromotionClassEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AttackPromotionClassData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || !data->m_enable || int(data->m_ClassTag) == -1) return true;
    const auto count = analysis.Player->GetStats()->GetNumUnitsOfPromotionClass(int(data->m_ClassTag));
    const auto type = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_COMBAT");
    const auto amount = ValueManager::NormalizePseudoYields(FixedPoint{count}, PseudoYieldTypes(type),
                                                            analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(amount, FixedPoint{analysis.DiscountRate},
                                                               analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20defd0
AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData::AttackPromotionClassData() = default;

// Linux XP2 RVA 0x20e1a20
AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData::~AttackPromotionClassData() = default;

} // namespace GameCore::AI
