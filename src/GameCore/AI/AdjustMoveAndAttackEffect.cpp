#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/UnitModifierValue.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf0e0
GameEffectAnalysis::AnalysisData* AdjustMoveAndAttackEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<AttackData>();
    data->m_enable = processor.GetBooleanValue("CanAttack", true);
    return data.release();
}

// Linux XP2 RVA 0x20cf1a0
bool AdjustMoveAndAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    const auto& moving = analysis.Player->GetUnits()->movement.units.at(analysis.Unit->GetID());
    if (analysis.Unit->attack_after_moving || (moving.base_moves && moving.GetMaxMoves() > *moving.base_moves) ||
        !static_cast<const AttackData*>(baseData)->m_enable) return true;
    const auto cost = Simulation::UnitModifierValue::Cost(analysis);
    const float amount = Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT() * float(cost);
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto value = ValueManager::NormalizeYields(FixedPoint{amount}, production, analysis.Player);
    const auto bonus = ValueManager::DiscountFixedAmount(value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20df200
AdjustMoveAndAttackEffect::AttackData::AttackData() = default;

// Linux XP2 RVA 0x20e1b00
AdjustMoveAndAttackEffect::AttackData::~AttackData() = default;

} // namespace GameCore::AI
