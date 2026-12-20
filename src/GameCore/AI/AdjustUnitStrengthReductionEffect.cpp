#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitStrengthReductionEffect.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db2a0
GameEffectAnalysis::AnalysisData* AdjustUnitStrengthReductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &StengthData::m_Amount);
}

// Linux XP2 RVA 0x20db390
bool AdjustUnitStrengthReductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const StengthData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit) return true;
    const auto* game = analysis.Unit->roster ? &analysis.Unit->roster->game
                                             : analysis.Player ? analysis.Player->game : nullptr;
    const auto* owner = game ? game->GetPlayer(analysis.Unit->GetOwner()) : nullptr;
    if (!owner || !owner->GetStats()) return false;
    // Unlike era-tag production, XP2 divides directly, even before any unit was trained.
    const float relative = float(analysis.Unit->health.GetCombat(false)) /
                           float(owner->GetStats()->GetMaxMeleeStrengthTrained());
    const FixedPoint amount{float(data->m_Amount) * (relative * 0.5f) * 0.01f};
    const auto combat = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_COMBAT")};
    const auto bonus = ValueManager::NormalizePseudoYields(amount, combat, owner, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0ac0
AdjustUnitStrengthReductionEffect::StengthData::StengthData() = default;

// Linux XP2 RVA 0x20e2a90
AdjustUnitStrengthReductionEffect::StengthData::~StengthData() = default;

} // namespace GameCore::AI
