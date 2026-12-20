#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustFaithDispersalEffect.hpp"

#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ca0
GameEffectAnalysis::AnalysisData* AdjustFaithDispersalEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &FaithDispersalData::m_amount);
}

// Linux XP2 RVA 0x20c7d90
bool AdjustFaithDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    if (!analysis.Player->external_targets) return false;
    const auto camps = analysis.Player->GetTargets().GetKnowledgeBase().NumKnownCamps();
    const auto count = std::min(FixedPoint{int(camps)}, FixedPoint{5});
    const auto* data = static_cast<const FaithDispersalData*>(baseData);
    const auto faith = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH"));
    const auto amount = ValueManager::NormalizeYields(count * FixedPoint{data->m_amount}, faith, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de9f0
AdjustFaithDispersalEffect::FaithDispersalData::FaithDispersalData() = default;

// Linux XP2 RVA 0x20e15f0
AdjustFaithDispersalEffect::FaithDispersalData::~FaithDispersalData() = default;

} // namespace GameCore::AI
