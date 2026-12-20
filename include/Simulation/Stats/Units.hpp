#pragma once

#include "Simulation/Stats/Types.hpp"

#include <functional>
#include <optional>

namespace GameCore::Game { struct Culture; struct Techs; }
namespace Simulation::Combat { struct MeleeUnit; }

namespace Simulation::Stats {

struct UnitDefinition {
    Int domain = 2;
    Int promotion_class = -1;
    bool exclude_from_strength = false; // property 0x36c125c9
    std::optional<bool> can_form{}; // nullopt for a missing XP2 row
    Int combat = 0, ranged = 0, tech = -1, civic = -1;
    bool must_purchase = false;
};

// Borrow the live melee, damage and formation state. The other base strengths
// come from the definition, with zero for a missing row.
struct Unit {
    const Combat::MeleeUnit& melee;
    Int type, domain;
    Int ranged = 0, bombard = 0, ranged_modifier = 0, bombard_modifier = 0;
    bool levied = false, no_formation = false; // native -1 vs standard 0
    Int spread_charges = 0, heal_charges = 0;

    [[nodiscard]] Int GetDamage() const;
    [[nodiscard]] Int GetRangedCombat() const;
    [[nodiscard]] Int GetBombardCombat() const;
};

struct Training {
    const GameCore::Game::Techs& techs;
    const GameCore::Game::Culture& culture;
    std::function<bool(Int type)> can_ever_train;
};

} // namespace Simulation::Stats
