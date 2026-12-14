#pragma once

#include <cstdint>
#include <vector>

namespace c6::found_city {

// City::Instance::BuildingYields shares the simulation's owned Q8 rows.
// Linux XP2 RVA 0x2718770 0x271bc90 0x271bcb0 0x28b8980
struct BuildingYieldRow {
    std::int32_t building;
    std::vector<std::int32_t> amounts_q8;
};

} // namespace c6::found_city
