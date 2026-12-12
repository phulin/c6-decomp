#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>

namespace c6 {

// Arithmetic of a tracked Q8 value. The localized breakdown is presentation.
struct TrackedValue {
    std::int32_t total_q8 = 0;
    std::optional<std::int32_t> minimum_q8{};
    std::optional<std::int32_t> maximum_q8{};

    // Linux XP2 RVA 0x1fe7290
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

    // Linux XP2 RVA 0x1fe53a0
    [[nodiscard]] std::int32_t Value() const noexcept {
        const auto amount = base.Value();
        const auto change = std::int64_t{amount} * modifier.Value() / (100 * 256);
        return static_cast<std::int32_t>(amount + change);
    }
};

} // namespace c6
