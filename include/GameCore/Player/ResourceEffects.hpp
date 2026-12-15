#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace Simulation {

enum class ResourceOwnership : std::int32_t { Owned, Imported, Exported };

struct LuxuryCity;

// Bound to the same player as the stockpile. Omit callbacks for isolated arithmetic.
struct ResourceEffects {
    std::function<void()> allocate_luxuries;
    std::function<void(std::int32_t, ResourceOwnership, std::int32_t)> amount_changed;
    std::function<void(std::int32_t)> report_change;  // 0x1153df52, player bound.
    std::function<void()> begin_change_block;
    std::function<void()> end_change_block;
    std::function<void(std::int32_t, std::int32_t)> consume_for_building;
    std::function<void()> compute_park_amenities;
    bool game_present = true;
    bool uninitializing = false;
    // A bound roster (even empty) runs the player's allocator instead of allocate_luxuries.
    std::optional<std::span<const LuxuryCity>> luxury_cities{};
    std::optional<std::int32_t> chronology{};
    std::function<void(std::int32_t player, std::int32_t resource)> advisor_negative_rate{};
    std::function<void()> report_luxuries{};  // 0x3f5e7f8d, player bound.
};

} // namespace Simulation
