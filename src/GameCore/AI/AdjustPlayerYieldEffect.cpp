#include "GameCore/AI/AdjustPlayerYieldEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d7a40
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldChangeData::m_multiplier);
}

// Linux XP2 RVA 0x20d7b70
bool AdjustPlayerYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (analysis.Yield == YieldTypes{-1} || analysis.Yield == data->m_yield)
        Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{data->m_multiplier}, data->m_yield);
    return true;
}

// Linux XP2 RVA 0x20e02e0
AdjustPlayerYieldEffect::YieldChangeData::YieldChangeData() = default;

// Linux XP2 RVA 0x20e2300
AdjustPlayerYieldEffect::YieldChangeData::~YieldChangeData() = default;

} // namespace GameCore::AI
