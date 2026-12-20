#pragma once

#include "Simulation/PlotYield/Change.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace Simulation::PlotYield { struct DistrictState; }

namespace Simulation {

struct DistrictCopy {
    std::int32_t old_yield, new_yield;
};

struct BuildingYields {
    std::vector<PlotYield::Change> changes{}, powered{}, per_era{};
    bool valid = true, wonder = false;
    std::vector<std::int32_t> replaces{};
    std::vector<std::optional<DistrictCopy>> copies{};
    // Resolved GetDistrict(GetBuildDistrict(prerequisite), false).
    const PlotYield::DistrictState* prerequisite = nullptr;
    std::int32_t regional_range = 0, cost = 0;
    std::vector<std::int32_t> mutually_exclusive{};
};

} // namespace Simulation
