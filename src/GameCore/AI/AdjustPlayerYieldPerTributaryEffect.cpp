#include "GameCore/AI/AdjustPlayerYieldPerTributaryEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d7f70
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerTributaryEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldChangeData::m_amount);
}

// Linux XP2 RVA 0x20d80a0
bool AdjustPlayerYieldPerTributaryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_yield) return true;
    const int count = Simulation::InfluenceAnalysis::Tributaries(*analysis.Player);
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{amount}, data->m_yield, analysis.Player);
    return true;
}

// Linux XP2 RVA 0x20e0320
AdjustPlayerYieldPerTributaryEffect::YieldChangeData::YieldChangeData() = default;

// Linux XP2 RVA 0x20e2350
AdjustPlayerYieldPerTributaryEffect::YieldChangeData::~YieldChangeData() = default;

} // namespace GameCore::AI
