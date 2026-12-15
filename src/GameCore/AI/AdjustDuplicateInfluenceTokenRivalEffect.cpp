#include "GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8a10
GameEffectAnalysis::AnalysisData* AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &TokenData::m_Amount);
}

// Linux XP2 RVA 0x20d8b00
bool AdjustDuplicateInfluenceTokenRivalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TokenData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* giver = Simulation::InfluenceAnalysis::Giver(*analysis.Player);
    if (!giver) return true;
    const int threshold = giver->GetPointsThreshold();
    const auto* orders = Simulation::InfluenceAnalysis::Orders(*analysis.Player);
    if (!orders) return true;
    for (const auto minor : analysis.Player->game->GetPlayerManager().GetAliveMinors()) {
        const int suzerain = orders->GetSuzerain(minor);
        if (suzerain == -1) continue;
        if (orders->GetCurrentGovernment(analysis.Player->GetID()) == orders->GetCurrentGovernment(suzerain))
            continue;
        Simulation::InfluenceAnalysis::AddTokens(analysis, int(unsigned(data->m_Amount) * unsigned(threshold)));
    }
    return true;
}

// Linux XP2 RVA 0x20e0690
AdjustDuplicateInfluenceTokenRivalEffect::TokenData::TokenData() = default;

// Linux XP2 RVA 0x20e2890
AdjustDuplicateInfluenceTokenRivalEffect::TokenData::~TokenData() = default;

} // namespace GameCore::AI
