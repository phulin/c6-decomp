#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <optional>
#include <string>
#include <vector>

namespace Simulation::Initialization {

struct UnitType {
    Hash hash = none, formation_class = none;
    Id domain = 2, layer = 0;
    Id base_moves = 0, combat = 0, ranged = 0, bombard = 0;
    Id sight = 0, range = 0, build_charges = 0, park_charges = 0;
    Id disaster_charges = 0, action_charges = 0, initial_level = 1;
    bool trader = false, spy = false, archaeologist = false;
    bool zoc = false, capture = false, attack = false;
    Id tech = -1, civic = -1;
    std::vector<Id> upgrades{};
    Id religious_strength = 0, spread_charges = 0, religious_heal_charges = 0, religion_evict_percent = 0;
    bool class_all_eras = false;
    std::string promotion_class{};
    bool religious_all = false; // CLASS_RELIGIOUS_ALL tag
    bool team_visibility = false;
    std::optional<Id> base_lifespan{}; // unscaled property 0xb16c65f9
    std::vector<Id> replaced_by{}; // resolved direct replacement references
    bool wmd_capable = false;
    [[nodiscard]] bool IsMakeTradeRoute() const;
};

struct UnitParameters {
    Hash id = none, formation = none;
    bool do_not_name = false, starts_levied = false;
};

} // namespace Simulation::Initialization
