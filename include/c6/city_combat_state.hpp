#pragma once

#include "c6/city_turn.hpp"
#include "c6/combat.hpp"

namespace c6::city_transfer { struct CityRules; }
namespace c6::found_city { struct Player; struct World; }
namespace c6::city_range_attack { struct District; }

namespace c6::combat {

// Both unit strength queries use the working city on the defender's plot.
// The anti-air query uses the owning city at the target instead.
struct CityCombatPlots {
    const found_city::World& world;
    PlotCoord defender, target;
    std::function<std::int32_t(std::int32_t)> suzerain;
    std::function<bool(std::int32_t, std::int32_t)> teams_friendly;
    [[nodiscard]] const found_city::Record* WorkingCity() const;
    [[nodiscard]] const found_city::Record* OwningCity() const;
};

std::int32_t GetCityCombatBonus(const MeleeUnit&, const MeleeContext&);
std::int32_t GetCityFriendlyCombatBonus(const MeleeUnit&, const MeleeContext&);

} // namespace c6::combat

namespace c6::city_combat {
using Int = std::int32_t;
using found_city::Record;

struct AdjustCitiesUrbanDefenses {
    Int defense_value = 0;
    bool Initialize(std::optional<Int> defense_value_q8 = {});
    bool Apply(city_transfer::CityRules&, const found_city::Player&) const;
    bool Remove(city_transfer::CityRules&, const found_city::Player&) const;

};

struct AdjustCityAttacksPerTurn {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(city_range_attack::District& center) const;
    bool Remove(city_range_attack::District& center) const;

};

struct AdjustCitySiegeProtection {
    bool protect = false;
    bool Initialize(std::optional<bool> protected_value = {});
    bool Apply(Record&, unit_lifetime::Manager&) const;
    bool Remove(Record&, unit_lifetime::Manager&) const;

};

struct AdjustCityPreventBypassOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityPreventMeleeAttackOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

// District::EditCity may fail. Its result is the input to the two effect methods.
struct AdjustDistrictAttackRange {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record* city) const;
    bool Remove(Record* city) const;

};

struct AdjustCityHitPoints {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityInnerDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityOuterDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityRangedStrike {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityAirDefenseBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityFriendlyCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

} // namespace c6::city_combat
