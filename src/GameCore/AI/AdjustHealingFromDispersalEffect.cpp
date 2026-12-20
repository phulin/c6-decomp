#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustHealingFromDispersalEffect.hpp"

#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9710
GameEffectAnalysis::AnalysisData* AdjustHealingFromDispersalEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &DispersalHealingData::m_amount);
}

// Linux XP2 RVA 0x20c9800
bool AdjustHealingFromDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DispersalHealingData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto& player = *analysis.Player;
    if (!player.external_targets) return false;
    const auto healing = FixedPoint{(FixedPoint{data->m_amount} / FixedPoint{10}).Ceil()};
    const auto camps = FixedPoint{int(player.GetTargets().GetKnowledgeBase().NumKnownCamps())};
    const auto amount = std::min(camps, FixedPoint{5}) * healing;
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_COMBAT")};
    auto income = ValueManager::NormalizePseudoYields(amount, yield, &player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20deae0
AdjustHealingFromDispersalEffect::DispersalHealingData::DispersalHealingData() = default;

// Linux XP2 RVA 0x20e16b0
AdjustHealingFromDispersalEffect::DispersalHealingData::~DispersalHealingData() = default;

} // namespace GameCore::AI
