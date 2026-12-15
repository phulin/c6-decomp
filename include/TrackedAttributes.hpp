#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>

namespace Simulation {

// Arithmetic of a tracked Q8 value. The localized breakdown is presentation.
struct TrackedValue {
    std::int32_t total_q8 = 0;
    std::optional<std::int32_t> minimum_q8{};
    std::optional<std::int32_t> maximum_q8{};

    [[nodiscard]] std::int32_t Value() const noexcept;
};

struct GameAttribute {
    TrackedValue base{};
    TrackedValue modifier{};

    static std::int32_t ApplyModifier(std::int32_t amount, std::int32_t percent) noexcept;

    [[nodiscard]] std::int32_t Value() const noexcept;
};

} // namespace Simulation
