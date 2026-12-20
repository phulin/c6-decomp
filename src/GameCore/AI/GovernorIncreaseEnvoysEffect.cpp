#include "GameCore/AI/GovernorIncreaseEnvoysEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d27e0
GameEffectAnalysis::AnalysisData* GovernorIncreaseEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<EnvoysData>();
    data->m_amount = FixedPoint{float(amount) * 0.01f};
    return data.release();
}

// Linux XP2 RVA 0x20d2920
bool GovernorIncreaseEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto* game = analysis.Player->game;
    const auto* owner = game ? game->GetPlayer(analysis.City->GetOwner()) : nullptr;
    if (!owner || !owner->m_pkDiplomaticAi) return false;
    const auto* envoys = Simulation::WarEvaluation::Envoys(*owner);
    if (!envoys) return false;
    const int received = envoys->GetTokensReceived(owner->GetID(), analysis.Player->GetID());
    const int tokens = (data->m_amount * FixedPoint{received}).AsInt();
    const auto value = ValueManager::InfluenceValue(tokens, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon, *analysis.Player, *owner, &owner->GetDiplomaticAI().GetInfluenceModifiers());
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dfa30
GovernorIncreaseEnvoysEffect::EnvoysData::EnvoysData() = default;

// Linux XP2 RVA 0x20e1ed0
GovernorIncreaseEnvoysEffect::EnvoysData::~EnvoysData() = default;

} // namespace GameCore::AI
