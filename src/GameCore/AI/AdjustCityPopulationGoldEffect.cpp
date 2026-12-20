#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"

#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4650
GameEffectAnalysis::AnalysisData* AdjustCityPopulationGoldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &PopulationGoldData::m_amount);
}

// Linux XP2 RVA 0x20c4740
bool AdjustCityPopulationGoldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int population = analysis.City->city.GetPopulation();
    // The zero-rate branch jumps to the add with population still in eax.
    if (analysis.DiscountRate == 0.0f) {
        Simulation::YieldAnalysis::Accumulate(analysis, population);
    } else {
        const int amount = static_cast<const PopulationGoldData*>(baseData)->m_amount;
        const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
        Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{int(unsigned(amount) * unsigned(population))}, gold);
    }
    return true;
}

// Linux XP2 RVA 0x20de390
AdjustCityPopulationGoldEffect::PopulationGoldData::PopulationGoldData() = default;

// Linux XP2 RVA 0x20e12f0
AdjustCityPopulationGoldEffect::PopulationGoldData::~PopulationGoldData() = default;

} // namespace GameCore::AI
