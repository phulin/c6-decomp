#pragma once

#include <cstdint>

namespace Simulation {

struct ImprovementHousingRule {
    std::int32_t housing;
    std::int32_t tiles_required;
    [[nodiscard]] std::int32_t GetHousing() const noexcept;
    [[nodiscard]] std::int32_t GetTilesRequired() const noexcept;
};

} // namespace Simulation
