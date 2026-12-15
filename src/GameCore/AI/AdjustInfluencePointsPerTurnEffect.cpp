#include "GameCore/AI/AdjustInfluencePointsPerTurnEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9af0
GameEffectAnalysis::AnalysisData* AdjustInfluencePointsPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &InfluenceData::m_amount);
}

// Linux XP2 RVA 0x20c9be0
bool AdjustInfluencePointsPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const InfluenceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto income = Simulation::InfluenceAnalysis::Normalize(analysis, data->m_amount);
    Simulation::YieldAnalysis::AddIncome(analysis, income);
    return true;
}

// Linux XP2 RVA 0x20deb00
AdjustInfluencePointsPerTurnEffect::InfluenceData::InfluenceData() = default;

// Linux XP2 RVA 0x20e16d0
AdjustInfluencePointsPerTurnEffect::InfluenceData::~InfluenceData() = default;

} // namespace GameCore::AI
