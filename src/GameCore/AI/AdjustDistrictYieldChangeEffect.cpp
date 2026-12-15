#include "GameCore/AI/AdjustDistrictYieldChangeEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5c50
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldChangeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldModifierData::m_amount);
}

// Linux XP2 RVA 0x20c5d80
bool AdjustDistrictYieldChangeEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance)
        Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{data->m_amount}, data->m_yield);
    return true;
}

// Linux XP2 RVA 0x20de650
AdjustDistrictYieldChangeEffect::YieldModifierData::YieldModifierData() = default;

// Linux XP2 RVA 0x20e1450
AdjustDistrictYieldChangeEffect::YieldModifierData::~YieldModifierData() = default;

} // namespace GameCore::AI
