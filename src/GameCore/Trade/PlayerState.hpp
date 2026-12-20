#pragma once

#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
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

    const GameCore::Game::DiplomaticRelations* getRelations() const;

    bool major() const;
    bool human() const;

    const GameCore::Map::Player::Visibility::Instance* visibility() const;

    bool revealed(const GameCore::City::Trade& city) const;

    bool met(Int other) const;

    bool atWar(Int other) const;
};

} // namespace Simulation::Trade
