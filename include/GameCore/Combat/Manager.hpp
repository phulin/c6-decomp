#pragma once

#include "Simulation/Combat/MeleeUnit.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <vector>

namespace GameCore::Map { class UnitContainer; }
namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore { class Random; }

namespace Simulation {

struct DamageParameters {
    std::int32_t attacker_strength_q8;
    std::int32_t defender_strength_q8;
    std::int32_t defender_max_hp;
    std::int32_t outer_damage;
    std::int32_t outer_max_hp;
    std::uint32_t defense_hash;
    std::int32_t power_scaling_q8;
    std::int32_t min_damage;
    std::int32_t base_damage;
    std::int32_t power_dampener;
    std::int32_t max_extra_damage;
    bool average_damage;
    bool bypass_outer_defenses;

    // Linux XP2 RVA 0x2be20e0
    constexpr DamageParameters() noexcept
        : attacker_strength_q8(0), defender_strength_q8(0), defender_max_hp(0), outer_damage(0),
          outer_max_hp(0), defense_hash(0xffffffffu), power_scaling_q8(256), min_damage(0),
          base_damage(0), power_dampener(0), max_extra_damage(0), average_damage(false),
          bypass_outer_defenses(false) {}

    // Keep the command driver's existing field order for explicit parameter lists.
    constexpr DamageParameters(std::int32_t attack, std::int32_t defense, std::int32_t hp,
                               std::int32_t outer, std::int32_t outer_hp, std::uint32_t kind,
                               std::int32_t scaling, std::int32_t minimum, std::int32_t base,
                               std::int32_t dampener, std::int32_t extra, bool bypass) noexcept
        : attacker_strength_q8(attack), defender_strength_q8(defense), defender_max_hp(hp),
          outer_damage(outer), outer_max_hp(outer_hp), defense_hash(kind), power_scaling_q8(scaling),
          min_damage(minimum), base_damage(base), power_dampener(dampener), max_extra_damage(extra),
          average_damage(false), bypass_outer_defenses(bypass) {}
};

// Passing no random stream uses average damage.
std::int32_t CalculateDamage(const DamageParameters& inputs, GameCore::Random* random = nullptr);

namespace Combat {

struct Strength {
    std::int32_t base_q8 = 0;
    std::int32_t modifier_q8 = 0;

    [[nodiscard]] std::int32_t RoundedModifier() const;
};

// Stock unit damage takes the defender first and tests its base before adding modifiers.
std::int32_t CalculateUnitVsUnitDamage(Strength defender, Strength attacker, GameCore::Random* random = nullptr);

// Raw signed Q8. Negative multipliers select the stock wounded multiplier.
std::int32_t GetStrengthReductionForDamage(std::int32_t damage_percent, std::int32_t reduction_percent,
                                           std::int32_t multiplier = -1);

// Supply the converted dynamic property if present.
std::int32_t GetMaxDamage(std::optional<std::int32_t> override_value);

enum class CombatType : std::uint32_t {
    none = UINT32_MAX, melee = 0x2ca3edd1, ranged = 0x2ec4ce4d,
    air = 0x46a0d8c5, bombard = 0x4fc9163d, religious = 0x5e2f7468
};

struct AdjacentUnit {
    std::int32_t owner;
    std::uint32_t id;
    bool combat;
    bool air;
    bool embarked;
    bool intercepting = false;
    std::int32_t damage = 0, anti_air = 0;
    bool levied = false;
};

// The target of an interception can differ from the defending unit's plot.
struct CombatMap {
    const GameCore::Map::IInstance& map;
    const GameCore::Map::UnitContainer& occupants;
    // Live roster used to resolve occupants found on adjacent plots.
    const Initialization::StartingGrants& grants;
    PlotCoord attacker, defender, target;
};

}
}

namespace GameEffects { struct CombatProposals; }

namespace Simulation {

namespace Combat {
struct StrengthRules;
struct CityCombatPlots;

// Callees whose player or map state is managed outside the strength rules.
enum class Bonus {
    territory, religious_flanking, religious_support, holy_cities, neighbor,
    military_policies, diplomatic, espionage, city, friendly_city, player_religion
};

struct MeleeContext {
    bool coastal_land = false;
    bool river_crossing = false;
    std::int32_t plot_defense = 0;
    std::optional<std::int32_t> improvement_defense;
    bool improvement_pillaged = false;
    std::vector<std::int32_t> building_defenses;
    std::vector<AdjacentUnit> adjacent_to_defender;

    // Additional signed Q8 effects for callers without individual bindings.
    std::int32_t other_attack_q8 = 0;
    std::int32_t other_defense_q8 = 0;
    bool pass_results_to_modifiers = true;
    const CombatMap* world = nullptr;
    CombatType type = CombatType::melee;
    bool has_target_plot = true, has_attacker_plot = true, has_defender_plot = true;
    std::int32_t religious_terrain = 0; // GetReligiousTerrainBonus in whole points.
    std::vector<AdjacentUnit> adjacent_to_attacker{};
    std::optional<std::int32_t> target_city_owner{};
    std::int32_t city_anti_air = 0;
    // Returns signed Q8. The boolean distinguishes attack from defense.
    std::function<std::int32_t(Bonus, const MeleeUnit&, const MeleeUnit&, CombatType, bool)> bonus{};
    GameEffects::CombatProposals* proposals = nullptr;
    std::uint32_t proposal_id = 0; // Already proposed for the two modifier entry points.
    const CityCombatPlots* cities = nullptr;
    const StrengthRules* rules = nullptr;
};

// Bonus and penalty helpers return raw signed Q8.
std::int32_t GetBonusesVsOpponent(const MeleeUnit& unit, bool opponent_is_barbarian);
std::int32_t GetFortificationBonus(const MeleeUnit& defender);
std::int32_t GetTerrainBonus(const MeleeUnit& attacker, const MeleeContext& context);
std::int32_t GetFlankingBonus(const MeleeUnit& attacker, const MeleeContext& context);
std::int32_t GetSupportBonus(const MeleeUnit& defender, const MeleeContext& context);
std::int32_t GetAirSupportBonus(const MeleeUnit& defender, const MeleeContext& context);
std::int32_t GetAntiAirSupportBonus(const MeleeUnit& defender, const MeleeContext& context);
std::int32_t GetAntiAirDefenseBonus(const MeleeUnit& defender, const MeleeContext& context);
std::int32_t GetAdjacentLevyBonus(const MeleeUnit& unit, const MeleeContext& context, bool attacking);
std::int32_t GetNumberAlliesCombatBonus(const MeleeUnit& unit);
std::int32_t GetMiscellaneousAttackBonus(const MeleeUnit& attacker);
std::int32_t GetAmphibiousAttackPenalty(const MeleeUnit& attacker, const MeleeContext& context);
std::int32_t GetUnusedMovementCombatBonus(const MeleeUnit& unit);
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const MeleeUnit& defender,
                                       const MeleeContext& context);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const MeleeUnit& attacker,
                                        const MeleeContext& context);

struct MemberDamage {
    Strength strength;
    std::int32_t damage_to = 0;
    std::int32_t final_damage_to = 0;
};

struct MeleeDamage {
    MemberDamage attacker;
    MemberDamage defender;
    std::int32_t attacker_max = 0, defender_max = 0;
    bool retaliates = false;
};

// Calculates the exchange. Does not validate the attack or apply its results.
MeleeDamage GenerateMeleeDamage(const MeleeUnit& attacker, const MeleeUnit& defender,
                                const MeleeContext& context, GameCore::Random* random = nullptr);

} // namespace Combat

// Read the twelve required fields, leaving any remaining arguments in the stream.
DamageParameters read_combat_inputs(std::istream& input);

// Read the arguments of one combat command from its line stream.
void combat_command(std::istream& input, std::ostream& output);

} // namespace Simulation
