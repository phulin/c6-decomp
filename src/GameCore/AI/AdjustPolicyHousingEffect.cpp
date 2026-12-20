#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustPolicyHousingEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca820
GameEffectAnalysis::AnalysisData* AdjustPolicyHousingEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &PolicyHousingData::m_amount);
}

// Linux XP2 RVA 0x20ca910
bool AdjustPolicyHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyHousingData*>(baseData);
    if (!data || !analysis.City || !analysis.City->HasCityBuildAI()) return false;
    const auto& city = *analysis.City;
    // XP2 passes the signed comparison result as the housing increment.
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.city.GetPopulation(), data->m_amount > 0,
        analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20debc0
AdjustPolicyHousingEffect::PolicyHousingData::PolicyHousingData() = default;

// Linux XP2 RVA 0x20e1790
AdjustPolicyHousingEffect::PolicyHousingData::~PolicyHousingData() = default;

} // namespace GameCore::AI
