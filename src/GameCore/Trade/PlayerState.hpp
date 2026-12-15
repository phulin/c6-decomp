#pragma once

#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Trade.hpp"

namespace Simulation::Trade {

// The same player supplies route authorization and path callbacks. Standalone
// trade managers may supply only the resolved fields in Player::Trade.
struct PlayerState {
    const GameCore::Trade::Manager& manager;
    Int owner;
    const GameCore::Player::Trade& trade = manager.players.at(owner);
    const Initialization::Initializer* game = manager.city_roster ? &manager.city_roster->grants.game : nullptr;
    const GameCore::Player::Instance* player = game ? game->GetPlayer(owner) : nullptr;
    const GameCore::Game::DiplomaticRelations* relations = getRelations();

    const GameCore::Game::DiplomaticRelations* getRelations() const {
        if (!player) return nullptr;
        if (const auto* state = game->player_lifecycle.diplomacy) return &state->contacts.relations;
        return game->components ? GameCore::Game::DiplomaticRelations::Get(*game->components) : nullptr;
    }

    bool major() const { return player ? game->IsMajor(owner) : trade.major; }
    bool human() const { return player ? game->IsHuman(owner) : trade.human; }

    const GameCore::Map::Player::Visibility::Instance* visibility() const {
        if (!game) return nullptr;
        if (const auto* world = game->GetMap()) return &world->GetPlayerVisibility(owner);
        if (game->visibility && game->visibility->IsValid(owner)) return &game->visibility->GetVisibility(owner);
        return nullptr;
    }

    bool revealed(const GameCore::City::Trade& city) const {
        const auto* sight = visibility();
        if (!sight) return trade.revealed.contains(city.plot);
        const auto& cities = manager.city_roster->players.at(city.key.owner).cities;
        return sight->IsRevealed(cities.at(city.key.id).GetLocation());
    }

    bool met(Int other) const {
        if (relations) return relations->valid(owner) && relations->valid(other) && relations->HasMet(owner, other);
        if (const auto* diplomacy = player ? player->GetDiplomacy() : nullptr) return diplomacy->met.at(other);
        return trade.met.contains(other);
    }

    bool atWar(Int other) const {
        if (owner == other) return false;
        const auto* diplomacy = player ? player->GetDiplomacy() : nullptr;
        if (!relations && !diplomacy) return trade.war.contains(other);
        if (!game->GetPlayer(other) || !game->turn_state(other).IsAlive()) return false;
        if (relations) return relations->valid(owner) && relations->valid(other) && relations->IsAtWar(owner, other);
        return diplomacy->at_war.at(other);
    }
};

} // namespace Simulation::Trade
