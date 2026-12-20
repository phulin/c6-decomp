#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustPolicyAmenityEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca6a0
GameEffectAnalysis::AnalysisData* AdjustPolicyAmenityEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &PolicyAmenityData::m_amount);
}

// Linux XP2 RVA 0x20ca790
bool AdjustPolicyAmenityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyAmenityData*>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, data->m_amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20deba0
AdjustPolicyAmenityEffect::PolicyAmenityData::PolicyAmenityData() = default;

// Linux XP2 RVA 0x20e1770
AdjustPolicyAmenityEffect::PolicyAmenityData::~PolicyAmenityData() = default;

} // namespace GameCore::AI
