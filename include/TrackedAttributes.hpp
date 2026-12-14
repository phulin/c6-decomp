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

    [[nodiscard]] std::int32_t Value() const noexcept {
        auto value = total_q8;
        if (maximum_q8) value = std::min(value, *maximum_q8);
        if (minimum_q8) value = std::max(value, *minimum_q8);
        return value;
    }
};

struct GameAttribute {
    TrackedValue base{};
    TrackedValue modifier{};

    static std::int32_t ApplyModifier(std::int32_t amount, std::int32_t percent) noexcept {
        const auto change = std::int64_t{amount} * percent / (100 * 256);
        return static_cast<std::int32_t>(amount + change);
    }

    [[nodiscard]] std::int32_t Value() const noexcept {
        return ApplyModifier(base.Value(), modifier.Value());
    }
};

} // namespace Simulation
