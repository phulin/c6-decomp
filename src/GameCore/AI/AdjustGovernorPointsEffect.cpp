#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"

#include "GameCore/AI/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8130
GameEffectAnalysis::AnalysisData* AdjustGovernorPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int delta = FixedPoint::FromRaw(processor.GetNumericValue("Delta", 0)).AsInt();
    if (!delta) return nullptr;
    auto data = std::make_unique<GovernorData>();
    data->m_amount = delta;
    return data.release();
}

// Linux XP2 RVA 0x20c8220
bool AdjustGovernorPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GovernorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* governors = Governors::Find(*analysis.Player);
    if (!governors || !governors->boundTo(*analysis.Player))
        throw std::logic_error("governor points require a bound governor AI");
    const auto amount = governors->BestGovernorValue() * FixedPoint{data->m_amount};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_GOVERNOR")};
    const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dea30
AdjustGovernorPointsEffect::GovernorData::GovernorData() = default;

// Linux XP2 RVA 0x20e1630
AdjustGovernorPointsEffect::GovernorData::~GovernorData() = default;

} // namespace GameCore::AI
