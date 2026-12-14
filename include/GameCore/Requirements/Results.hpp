#pragma once

#include <array>
#include <cstdint>

namespace GameCore::Requirements {

struct Results {
    // Linux XP2 RVA 0x1fe2a10
    Results() = default;
    bool meets_requirements = false, blocked = false, resumed = false;
    std::array<std::int32_t, 3> prerequisites{-1, -1, -1};
    std::int32_t missing_building_type = -1, civic = -1, district = -1, adjacent_district = -1;
    std::int32_t population = 0, technology = -1;
    bool already_built = false, occupied = false, pillaged = false, contaminated = false;
    bool district_occupied = false, needs_great_work_building = false;
    bool needs_relic_slot = false, needs_pantheon = false;
    std::int32_t gold_q8 = 0;
    bool needs_own_tile = false, needs_different_owner_tile = false, needs_unowned_tile = false;
    bool needs_adjacent_owned_tile = false, needs_visible_luxury = false;
    bool needs_no_military_unit = false, needs_military_unit = false;
    std::int32_t domain = -1;
    bool needs_adjacent_barbarian = false;
    std::int32_t formation = -1;
    bool needs_incomplete_space_project = false, needs_adjacent_mountain = false;
    bool needs_on_or_adjacent_natural_wonder = false;
    std::int32_t on_or_adjacent_feature = -1, city_great_work_object = -1;
    bool needs_incomplete_wonder = false, shortage = false, needs_location = false;
    bool needs_not_played = false, needs_unit_name = false;
    std::int32_t military_unit_range = -1;
    bool needs_nearby_valid_unit = false, needs_enemy_territory = false;
    bool needs_city_state_territory = false, needs_non_hostile_territory = false;
    bool needs_suzerain_territory = false, needs_experience_eligible_unit = false;
};

} // namespace GameCore::Requirements
