#pragma once

#include <cstdint>
#include <vector>

namespace Simulation {

struct YieldIndexList {
    std::vector<std::int32_t> values;
    std::int32_t fallback = 0;
    [[nodiscard]] std::int32_t& operator[](std::int32_t index);
    [[nodiscard]] const std::int32_t& operator[](std::int32_t index) const;
};

} // namespace Simulation
