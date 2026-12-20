#include "GameCore/AI/PlayerTokenForTradeRouteEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cadf0
GameEffectAnalysis::AnalysisData* PlayerTokenForTradeRouteEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &PlayerTokenForTradeRouteData::m_amount);
}

// Linux XP2 RVA 0x20caee0
bool PlayerTokenForTradeRouteEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerTokenForTradeRouteData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* influence = analysis.Player->GetInfluence();
    if (!influence) return false;
    const int points = int(unsigned(data->m_amount) * unsigned(influence->GetPointsThreshold()));
    Simulation::YieldAnalysis::Accumulate(analysis, Simulation::InfluenceAnalysis::Normalize(analysis, points).AsInt());
    return true;
}

// Linux XP2 RVA 0x20dec30
PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData::PlayerTokenForTradeRouteData() = default;

// Linux XP2 RVA 0x20e17f0
PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData::~PlayerTokenForTradeRouteData() = default;

} // namespace GameCore::AI
