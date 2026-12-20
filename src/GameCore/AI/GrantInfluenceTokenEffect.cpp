#include "GameCore/AI/ValueManager.hpp"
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

namespace Simulation::InfluenceAnalysis {

const Influence::EnvoyOrders* Orders(const GameCore::Player::Instance& owner) {
    return owner.game && owner.game->signals ? owner.game->signals->envoys : nullptr;
}

int Tributaries(const GameCore::Player::Instance& owner) {
    if (const auto* orders = Orders(owner)) return orders->Tributaries(owner.GetID());
    const auto* upkeep = owner.active_upkeep();
    return upkeep ? Influence::CountTributaries(owner.GetID(), upkeep->influence_context.alive_suzerains) : 0;
}

const GameCore::Player::Influence* Giver(const GameCore::Player::Instance& owner) {
    if (const auto* orders = Orders(owner); orders && orders->players.contains(owner.GetID())) {
        if (!Influence::CanGiveInfluence(orders->Owner(owner.GetID()))) return nullptr;
        return &orders->players.at(owner.GetID()).influence;
    }
    const auto* upkeep = owner.active_upkeep();
    return upkeep && Influence::CanGiveInfluence(upkeep->influence_context.owner) ? owner.GetInfluence() : nullptr;
}

GameCore::FixedPoint Normalize(const GameCore::AI::GameModifierAnalysis& analysis, int amount) {
    using GameCore::AI::ValueManager;
    const GameCore::PseudoYieldTypes type{ValueManager::PseudoYieldIndex("PSEUDOYIELD_INFLUENCE")};
    return ValueManager::NormalizePseudoYields(GameCore::FixedPoint{amount}, type, analysis.Player,
                                               GameCore::PlayerTypes{-1});
}

void AddTokens(GameCore::AI::GameModifierAnalysis& analysis, int points) {
    const auto value = GameCore::AI::ValueManager::DiscountFixedAmount(
        Normalize(analysis, points), GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    YieldAnalysis::Accumulate(analysis, value.AsInt());
}

} // namespace Simulation::InfluenceAnalysis
