#include "GameCore/AI/GovernorGrantEnvoysEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2610
GameEffectAnalysis::AnalysisData* GovernorGrantEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &EnvoysData::m_amount);
}

// Linux XP2 RVA 0x20d2700
bool GovernorGrantEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto* game = analysis.Player->game;
    const auto* owner = game ? game->GetPlayer(analysis.City->GetOwner()) : nullptr;
    if (!owner || !owner->m_pkDiplomaticAi) return false;
    const int tokens = data->m_amount;
    const auto value = ValueManager::InfluenceValue(tokens, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon, *analysis.Player, *owner, &owner->GetDiplomaticAI().GetInfluenceModifiers());
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dfa10
GovernorGrantEnvoysEffect::EnvoysData::EnvoysData() = default;

// Linux XP2 RVA 0x20e1eb0
GovernorGrantEnvoysEffect::EnvoysData::~EnvoysData() = default;

} // namespace GameCore::AI
