#pragma once

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Processor.hpp"

#include <stdexcept>

namespace Simulation::WarEvaluation {
using GameCore::AI::Diplomatic;
using GameCore::AI::DiplomaticActions;
using GameCore::AI::DiplomaticPreference;
using GameCore::AI::GlobalAi;
using GameCore::AI::ValueHorizon;
using GameCore::AI::ValueManager;
using GameCore::FixedPoint;
using GameCore::Player::Instance;

inline constexpr auto invalid = FixedPoint::FromRaw(AICities::invalid_value);

inline const GameCore::Game::DiplomaticRelations* Relations(const Instance& owner) {
    auto& game = *owner.game;
    if (const auto* state = game.player_lifecycle.diplomacy) return &state->contacts.relations;
    if (game.components) {
        if (const auto* relations = GameCore::Game::DiplomaticRelations::Get(*game.components)) return relations;
    }
    const auto* envoys = game.GetSignals().envoys;
    return envoys ? &envoys->relations : nullptr;
}

inline bool AtWar(const Instance& owner, int other, const GameCore::Game::DiplomaticRelations* relations) {
    if (!owner.game->turn_state(other).IsAlive()) return false;
    if (relations) return relations->valid(other) && relations->IsAtWar(owner.GetID(), other);
    const auto* diplomacy = owner.GetDiplomacy();
    return diplomacy && diplomacy->at_war.at(other);
}

inline const Influence::EnvoyOrders* Envoys(const Instance& player) {
    const auto* orders = player.game->GetSignals().envoys;
    return orders && orders->players.contains(player.GetID()) ? orders : nullptr;
}

inline DiplomaticPreference Preference(const Diplomatic& diplo, const Instance& other, DiplomaticActions action) {
    const auto preference = diplo.GetActionDesirability(action);
    return preference == DiplomaticPreference::NEUTRAL
        ? diplo.GetPartnerActionPreference(GameCore::PlayerTypes{other.GetID()}, action) : preference;
}

inline FixedPoint Discount(const Instance& owner) {
    return owner.grand_strategic_ai ? owner.GetGrandStrategicAI().GetPlayerDiscount()
                                   : GlobalAi::Get().GetDefaultAiDiscount();
}

inline FixedPoint InfluenceWorth(const Instance& owner, const Instance& other, int tokens, int startTurn) {
    const auto discount = Discount(owner);
    const auto& ai = GlobalAi::Get();
    const bool hasHorizon = ai.m_valueHorizons.size() > static_cast<unsigned>(ValueHorizon::STANDARD);
    const int endTurn = hasHorizon ? ai.GetHorizon(ValueHorizon::STANDARD) : 0;
    const auto* mods = other.m_pkDiplomaticAi ? &other.GetDiplomaticAI().GetInfluenceModifiers() : nullptr;
    if (!hasHorizon && mods && !mods->empty())
        throw std::logic_error("influence modifier valuation requires the standard AI horizon");
    return ValueManager::InfluenceValue(tokens, discount, startTurn, endTurn, owner, other, mods);
}

inline FixedPoint Difference(FixedPoint a, FixedPoint b) {
    return FixedPoint::FromRaw(static_cast<int>(static_cast<unsigned>(a.raw) - b.raw));
}
} // namespace Simulation::WarEvaluation
