#pragma once

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/quests/upkeep.hpp"

namespace c6 {

inline const research::GameTechs* DistrictTechRules(const initialization::Player& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->tech_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.techs;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->techs;
        if (player.game->graphs) return &player.game->graphs->techs;
    }
    return nullptr;
}

inline const civics::GameCulture* DistrictCivicRules(const initialization::Player& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->civic_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.civics;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->civics;
        if (player.game->graphs) return &player.game->graphs->culture;
    }
    return nullptr;
}

} // namespace c6
