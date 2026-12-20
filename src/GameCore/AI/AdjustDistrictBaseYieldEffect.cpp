#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustDistrictBaseYieldEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5a50
GameEffectAnalysis::AnalysisData* AdjustDistrictBaseYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldModifierData::m_amount);
}

// Linux XP2 RVA 0x20c5b80
bool AdjustDistrictBaseYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                  analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    } else if (analysis.Plot) {
        analysis.Yield = data->m_yield;
        Simulation::YieldAnalysis::Accumulate(analysis, data->m_amount);
    }
    return true;
}

// Linux XP2 RVA 0x20de630
AdjustDistrictBaseYieldEffect::YieldModifierData::YieldModifierData() = default;

// Linux XP2 RVA 0x20e1430
AdjustDistrictBaseYieldEffect::YieldModifierData::~YieldModifierData() = default;

} // namespace GameCore::AI
