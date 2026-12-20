#pragma once

#include <cstdint>

namespace Simulation::CityTransfer {

using Int = std::int32_t;
using Hash = std::uint32_t;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

struct Rules {
    Int start = 100, by_culture = 100, liberated = 100;
    Int conquered = 50, original = 50, before_occupation = 50;
    bool occupied_forever = false, raze_any_city = false;
    Int captured_damage_percent = 50, center_hit_points = 200;
    float conquest_population_loss = 0.25f;
    Hash plot_unit_limit = 1;
};

} // namespace Simulation::CityTransfer
