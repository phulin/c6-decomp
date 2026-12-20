#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustAllianceEnvoysEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbbc0
GameEffectAnalysis::AnalysisData* AdjustAllianceEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &AllianceEnvoysData::m_Amount);
}

// Linux XP2 RVA 0x20dbcb0
bool AdjustAllianceEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceEnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* game = analysis.Player->game;
    const auto* ally = game ? game->GetPlayer(int(analysis.Opponent)) : nullptr;
    if (!ally) return false;
    const int count = Simulation::InfluenceAnalysis::Tributaries(*ally);
    const auto income = Simulation::InfluenceAnalysis::Normalize(analysis, int(unsigned(count) * unsigned(data->m_Amount)));
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    return value.AsInt() != 0;
}

// Linux XP2 RVA 0x20e0b20
AdjustAllianceEnvoysEffect::AllianceEnvoysData::AllianceEnvoysData() = default;

// Linux XP2 RVA 0x20e2af0
AdjustAllianceEnvoysEffect::AllianceEnvoysData::~AllianceEnvoysData() = default;

} // namespace GameCore::AI
