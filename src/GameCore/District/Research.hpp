#pragma once

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace Simulation {

inline const GameCore::Game::Techs* DistrictTechRules(const GameCore::Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->tech_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.techs;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->techs;
        if (player.game->graphs) return &player.game->graphs->techs;
    }
    return nullptr;
}

inline const GameCore::Game::Culture* DistrictCivicRules(const GameCore::Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->civic_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.civics;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->civics;
        if (player.game->graphs) return &player.game->graphs->culture;
    }
    return nullptr;
}

} // namespace Simulation
