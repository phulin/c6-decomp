#include "GameCore/AI/AdjustDistrictYieldModifierEffect.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/District/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5e90
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldModifierEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldModifierData::m_multiplier);
}

// Linux XP2 RVA 0x20c5fc0
bool AdjustDistrictYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (!analysis.DistrictInstance) return true;
    const auto* yields = analysis.DistrictInstance->work.yields;
    if (!yields) return false;
    const float scale = float(data->m_multiplier) * 0.01f;
    const int current = yields->GetYield(int(data->m_yield));
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{float(current) * scale}, data->m_yield);
    return true;
}

// Linux XP2 RVA 0x20de670
AdjustDistrictYieldModifierEffect::YieldModifierData::YieldModifierData() = default;

// Linux XP2 RVA 0x20e1470
AdjustDistrictYieldModifierEffect::YieldModifierData::~YieldModifierData() = default;

} // namespace GameCore::AI
