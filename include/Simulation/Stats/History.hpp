#pragma once

#include "Simulation/Stats/Types.hpp"

#include <array>

namespace Simulation::Stats {

struct Damage {
    Int fertility = 0, population = 0, tiles = 0, units = 0;
    bool operator==(const Damage&) const = default;
};

struct Observations {
    using Slots = std::array<Int, 64>;
    Slots removed{}, parks{}, forests{}, known_wmd{}, camps{}, wars{}, revived{};
};

struct History {
    Int max_bombard = 0;
    Int military = 0, gold_strength = 0;
    std::array<Int, 3> strength{}; // sea, air, land
    Int barbarians = 0, camps = 0, revolted = 0, annexed = 0, city_hits = 0;
    Int lost_disloyalty = 0, gained_disloyalty = 0, alliances = 0, emergency_alliances = 0;
    Int levy_gold = 0, emergencies = 0, governors = 0, assignments = 0;
    Int previous_favor = 0, current_favor = 0, favor_gains = 0;
    Int science_q8 = 0, science_per_turn_q8 = 0;
    Observations observations{};
    Damage drought{}, flood{}, storm{}, volcano{};
};

} // namespace Simulation::Stats
