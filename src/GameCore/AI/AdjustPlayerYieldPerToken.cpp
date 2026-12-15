#include "GameCore/AI/AdjustPlayerYieldPerToken.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9e00
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerToken::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &PlayerYieldData::m_amount, &PlayerYieldData::m_Yield);
}

// Linux XP2 RVA 0x20d9f30
bool AdjustPlayerYieldPerToken::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_Yield) return true;
    const auto* orders = Simulation::InfluenceAnalysis::Orders(*analysis.Player);
    if (!orders) return true;
    const int count = orders->CountTokensGivenToAnyPlayer(analysis.Player->GetID());
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    const auto income = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_Yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                               analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0860
AdjustPlayerYieldPerToken::PlayerYieldData::PlayerYieldData() = default;

// Linux XP2 RVA 0x20e2990
AdjustPlayerYieldPerToken::PlayerYieldData::~PlayerYieldData() = default;

} // namespace GameCore::AI
