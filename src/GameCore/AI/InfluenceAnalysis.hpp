#pragma once

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::InfluenceAnalysis {

inline const Influence::EnvoyOrders* Orders(const GameCore::Player::Instance& owner) {
    return owner.game && owner.game->signals ? owner.game->signals->envoys : nullptr;
}

inline int Tributaries(const GameCore::Player::Instance& owner) {
    if (const auto* orders = Orders(owner)) return orders->Tributaries(owner.GetID());
    const auto* upkeep = owner.active_upkeep();
    return upkeep ? Influence::CountTributaries(owner.GetID(), upkeep->influence_context.alive_suzerains) : 0;
}

inline const GameCore::Player::Influence* Giver(const GameCore::Player::Instance& owner) {
    if (const auto* orders = Orders(owner); orders && orders->players.contains(owner.GetID())) {
        if (!Influence::CanGiveInfluence(orders->Owner(owner.GetID()))) return nullptr;
        return &orders->players.at(owner.GetID()).influence;
    }
    const auto* upkeep = owner.active_upkeep();
    return upkeep && Influence::CanGiveInfluence(upkeep->influence_context.owner) ? owner.GetInfluence() : nullptr;
}

inline GameCore::FixedPoint Normalize(const GameCore::AI::GameModifierAnalysis& analysis, int amount) {
    using GameCore::AI::ValueManager;
    const GameCore::PseudoYieldTypes type{ValueManager::PseudoYieldIndex("PSEUDOYIELD_INFLUENCE")};
    return ValueManager::NormalizePseudoYields(GameCore::FixedPoint{amount}, type, analysis.Player,
                                               GameCore::PlayerTypes{-1});
}

inline void AddTokens(GameCore::AI::GameModifierAnalysis& analysis, int points) {
    const auto value = GameCore::AI::ValueManager::DiscountFixedAmount(
        Normalize(analysis, points), GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    YieldAnalysis::Accumulate(analysis, value.AsInt());
}

} // namespace Simulation::InfluenceAnalysis
