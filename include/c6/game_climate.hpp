#pragma once

#include <cstdint>

namespace c6 {

struct ResourceConsumed {
    std::int32_t owner, resource;
    // The weighted pair includes CLIMATE_CO2_PERCENT_FROM_UNITS.
    std::int32_t weighted_q8, turn_weighted_q8, amount_q8, turn_amount_q8;

    ResourceConsumed(std::int32_t player, std::int32_t type, std::int32_t weighted = 0,
                     std::int32_t turn_weighted = 0, std::int32_t raw = 0, std::int32_t turn_raw = 0)
        : owner(player), resource(type), weighted_q8(weighted), turn_weighted_q8(turn_weighted),
          amount_q8(raw), turn_amount_q8(turn_raw) {}
    // Linux XP2 RVA 0x273a130
    ResourceConsumed(ResourceConsumed&&) noexcept = default;
    // Linux XP2 RVA 0x273ac00
    ResourceConsumed(const ResourceConsumed&) = default;
    ResourceConsumed& operator=(const ResourceConsumed&) = default;
    ResourceConsumed& operator=(ResourceConsumed&&) noexcept = default;
    bool operator==(const ResourceConsumed&) const = default;
};

} // namespace c6
