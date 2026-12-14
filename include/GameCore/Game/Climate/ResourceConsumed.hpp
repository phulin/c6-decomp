#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <cstdint>

namespace GameCore::Game::Climate {

struct ResourceConsumed {
    std::int32_t owner, resource;
    // The weighted pair includes CLIMATE_CO2_PERCENT_FROM_UNITS.
    std::int32_t weighted_q8, turn_weighted_q8, amount_q8, turn_amount_q8;

    // Linux XP2 RVA 0x273a1a0
    ResourceConsumed() : weighted_q8(0), turn_weighted_q8(0), amount_q8(0), turn_amount_q8(0) {}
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

public:
    // XP2 declaration 0x2730940
    GameCore::Game::Climate::ResourceConsumed & Assign(const GameCore::Game::Climate::ResourceConsumed &);
    // XP2 declaration 0x273a300
    GameCore::Game::Climate::ResourceConsumed & Assign(GameCore::Game::Climate::ResourceConsumed &&);
    // XP2 declaration 0x2974fe0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate
