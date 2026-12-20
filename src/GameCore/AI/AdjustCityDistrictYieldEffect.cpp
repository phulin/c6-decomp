#include "GameCore/AI/AdjustCityDistrictYieldEffect.hpp"

#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3c50
GameEffectAnalysis::AnalysisData* AdjustCityDistrictYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &DistrictYieldData::m_amount);
}

// Linux XP2 RVA 0x20c42b0
bool AdjustCityDistrictYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto* districts = analysis.City->GetDistricts().production;
    if (!districts) return false;
    const int count = districts->GetNumDistricts(true, true, true, false, false);
    // At zero rate XP2 branches to the final add with the count still in eax.
    if (analysis.DiscountRate == 0.0f) {
        Simulation::YieldAnalysis::Accumulate(analysis, count);
    } else {
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{total}, data->m_yield);
    }
    return true;
}

// Linux XP2 RVA 0x20de2f0
AdjustCityDistrictYieldEffect::DistrictYieldData::DistrictYieldData() = default;

// Linux XP2 RVA 0x20e1290
AdjustCityDistrictYieldEffect::DistrictYieldData::~DistrictYieldData() = default;

} // namespace GameCore::AI
