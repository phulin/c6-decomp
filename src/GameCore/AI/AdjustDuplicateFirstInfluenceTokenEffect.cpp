#include "GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8810
GameEffectAnalysis::AnalysisData* AdjustDuplicateFirstInfluenceTokenEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &TokenData::m_Amount);
}

// Linux XP2 RVA 0x20d8900
bool AdjustDuplicateFirstInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TokenData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* giver = Simulation::InfluenceAnalysis::Giver(*analysis.Player);
    if (!giver) return true;
    const auto minors = analysis.Player->game->GetPlayerManager().GetAliveMinorsCount();
    const int points = int(unsigned(giver->GetPointsThreshold()) * minors * unsigned(data->m_Amount));
    Simulation::InfluenceAnalysis::AddTokens(analysis, points);
    return true;
}

// Linux XP2 RVA 0x20e0650
AdjustDuplicateFirstInfluenceTokenEffect::TokenData::TokenData() = default;

// Linux XP2 RVA 0x20e2870
AdjustDuplicateFirstInfluenceTokenEffect::TokenData::~TokenData() = default;

} // namespace GameCore::AI
