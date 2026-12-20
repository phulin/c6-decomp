#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantSpyEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6280
GameEffectAnalysis::AnalysisData* GrantSpyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &SpyData::m_amount);
}

// Linux XP2 RVA 0x20d6370
bool GrantSpyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const SpyData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_SPY")};
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0160
GrantSpyEffect::SpyData::SpyData() = default;

// Linux XP2 RVA 0x20e2200
GrantSpyEffect::SpyData::~SpyData() = default;

} // namespace GameCore::AI
