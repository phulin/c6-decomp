#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantFaithFromFeature.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5830
GameEffectAnalysis::AnalysisData* GrantFaithFromFeature::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &FaithData::m_amount);
}

// Linux XP2 RVA 0x20d5920
bool GrantFaithFromFeature::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithData*>(baseData);
    const auto faith = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH"));
    const auto amount = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, faith, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e00d0
GrantFaithFromFeature::FaithData::FaithData() = default;

// Linux XP2 RVA 0x20e21a0
GrantFaithFromFeature::FaithData::~FaithData() = default;

} // namespace GameCore::AI
