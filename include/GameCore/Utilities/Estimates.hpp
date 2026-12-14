#pragma once

#include <cstdint>

namespace GameCore::Utilities {

// Costs are whole units of production, science or culture. Progress and rate are raw signed Q8 values.
[[nodiscard]] std::int32_t ComputeTurnsLeft(
    std::int32_t cost, std::int32_t progress_q8, std::int32_t rate_q8) noexcept;
[[nodiscard]] std::int32_t ComputePercentComplete(std::int32_t cost, std::int32_t progress_q8);

}  // namespace GameCore::Utilities
