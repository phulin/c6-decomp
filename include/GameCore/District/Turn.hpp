#pragma once

#include <cstdint>

namespace Simulation {

struct CityEndEffects;

struct TurnDistrict {
    static constexpr std::uint32_t garrison = 0x5e97d629, outer = 0x6da56a3d;
    std::uint32_t id;
    // Live district damage storage shared with the combat manager.
    std::int32_t& garrison_damage;
    std::int32_t& outer_damage;
    bool besieged = false;
    bool city_center = false;
    bool contaminated = false;
    bool pillaged = false;
    std::int32_t garrison_max = 0, outer_max = 0;
    std::int32_t last_turn_damaged = -1;

    [[nodiscard]] std::int32_t GetDamage(std::uint32_t defense) const noexcept;
    void SetDamage(std::uint32_t defense, std::int32_t value, CityEndEffects& effects);
    void SetLastTurnDamaged(std::int32_t turn) noexcept;
    void ChangeDamage(std::uint32_t defense, std::int32_t delta, std::int32_t attacker,
                      std::int32_t turn, CityEndEffects& effects);
};

} // namespace Simulation
