#include "GameCore/AI/GrantInfluenceTokenEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d54f0
GameEffectAnalysis::AnalysisData* GrantInfluenceTokenEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &GrantInfluenceTokenData::m_amount);
}

// Linux XP2 RVA 0x20d55e0
bool GrantInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantInfluenceTokenData*>(baseData);
    if (!data) return false;
    int threshold = 30;
    if (analysis.Player) {
        const auto* influence = analysis.Player->GetInfluence();
        if (!influence) return false;
        threshold = influence->GetPointsThreshold();
    }
    const int points = int(unsigned(data->m_amount) * unsigned(threshold));
    Simulation::InfluenceAnalysis::AddTokens(analysis, points);
    return true;
}

// Linux XP2 RVA 0x20e0090
GrantInfluenceTokenEffect::GrantInfluenceTokenData::GrantInfluenceTokenData() = default;

// Linux XP2 RVA 0x20e2160
GrantInfluenceTokenEffect::GrantInfluenceTokenData::~GrantInfluenceTokenData() = default;

} // namespace GameCore::AI
