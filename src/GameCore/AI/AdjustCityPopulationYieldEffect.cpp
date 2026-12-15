#include "GameCore/AI/AdjustCityPopulationYieldEffect.hpp"

#include "GameCore/City/Founding.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c43f0
GameEffectAnalysis::AnalysisData* AdjustCityPopulationYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &PopulationYieldData::m_amount);
}

// Linux XP2 RVA 0x20c4520
bool AdjustCityPopulationYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PopulationYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const int count = analysis.City->city.GetPopulation();
    // At zero rate XP2 branches to the final add with the count still in eax.
    if (analysis.DiscountRate == 0.0f) {
        Simulation::YieldAnalysis::Accumulate(analysis, count);
    } else {
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{total}, data->m_yield);
    }
    return true;
}

// Linux XP2 RVA 0x20de370
AdjustCityPopulationYieldEffect::PopulationYieldData::PopulationYieldData() = default;

// Linux XP2 RVA 0x20e12d0
AdjustCityPopulationYieldEffect::PopulationYieldData::~PopulationYieldData() = default;

} // namespace GameCore::AI
