#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantYieldEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6630
GameEffectAnalysis::AnalysisData* GrantYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &GrantYieldData::m_amount);
}

// Linux XP2 RVA 0x20d6760
bool GrantYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantYieldData*>(baseData);
    if (!data) return false;
    const auto amount = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e01a0
GrantYieldEffect::GrantYieldData::GrantYieldData() = default;

// Linux XP2 RVA 0x20e2240
GrantYieldEffect::GrantYieldData::~GrantYieldData() = default;

} // namespace GameCore::AI
