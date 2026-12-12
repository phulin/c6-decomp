#pragma once

#include <cstdint>
#include <iosfwd>
#include <optional>
#include <vector>

namespace c6 {

class Random;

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
    bool bypass_outer_defenses;
};

// Passing no random stream uses average damage.
std::int32_t CalculateDamage(const DamageParameters& inputs, Random* random = nullptr);

namespace combat {

struct Strength {
    std::int32_t base_q8 = 0;
    std::int32_t modifier_q8 = 0;

    [[nodiscard]] std::int32_t RoundedModifier() const;
};

// Stock unit damage takes the defender first and tests its base before adding modifiers.
std::int32_t CalculateUnitVsUnitDamage(Strength defender, Strength attacker, Random* random = nullptr);

// Raw signed Q8. Negative multipliers select the stock wounded multiplier.
std::int32_t GetStrengthReductionForDamage(std::int32_t damage_percent, std::int32_t reduction_percent,
                                           std::int32_t multiplier = -1);

enum class MilitaryFormation { standard, corps, army };
enum class FormationClass { land_combat, support, civilian, naval };

struct Era {
    std::int32_t chronology_index;
    std::int32_t embarked_strength;
};

// Resolved unit and owner inputs for non-air melee combat.
struct MeleeUnit {
    std::int32_t owner = 0;
    std::uint32_t id = 0;
    bool major = false;
    bool barbarian = false;
    bool delayed_death = false;
    FormationClass formation_class = FormationClass::land_combat;
    MilitaryFormation formation = MilitaryFormation::standard;
    std::int32_t formation_adjustment = 0; // Owner bonus for this domain and formation.
    std::int32_t combat = 0;
    std::int32_t anti_air_combat = 0;
    std::optional<std::int32_t> max_melee_trained; // Present for units using this stat.
    std::int32_t combat_modifier = 0;
    std::optional<Era> era;
    std::int32_t strength_per_era = 0;
    bool embarked = false;
    bool can_fight_embarked = false;
    bool hero = false;
    bool ignore_shores = false;
    bool ignore_rivers = false;

    std::int32_t damage = 0;
    std::int32_t max_damage = 100;
    bool no_reduction_for_damage = false;
    std::int32_t reduction_percent = 0;
    std::int32_t fuel_reduction = 0;
    std::int32_t versus_barbarian = 0;
    std::int32_t fortify_turns = 0;
    bool combat_adjacency = false;
    std::int32_t flanking_percent = 0;
    std::int32_t support_percent = 0;
    std::int32_t owned_luxuries = 0;
    std::int32_t attack_per_luxury = 0;
    std::int32_t remaining_moves_q8 = 0;
    std::int32_t per_unused_move = 0;

    [[nodiscard]] std::int32_t GetEraStrengthModifier() const;
    [[nodiscard]] std::int32_t GetCombat(bool ignore_embarkation = false) const;
};

struct AdjacentUnit {
    std::int32_t owner;
    std::uint32_t id;
    bool combat;
    bool air;
    bool embarked;
};

struct MeleeContext {
    bool coastal_land = false;
    bool river_crossing = false;
    std::int32_t plot_defense = 0;
    std::optional<std::int32_t> improvement_defense;
    bool improvement_pillaged = false;
    std::vector<std::int32_t> building_defenses;
    std::vector<AdjacentUnit> adjacent_to_defender;

    // Already evaluated bonuses outside the implemented rules, including proposals.
    std::int32_t other_attack_q8 = 0;
    std::int32_t other_defense_q8 = 0;
    bool pass_results_to_modifiers = true;
};

// Bonus and penalty helpers return raw signed Q8.
std::int32_t GetBonusesVsOpponent(const MeleeUnit& unit, bool opponent_is_barbarian);
std::int32_t GetFortificationBonus(const MeleeUnit& defender);
std::int32_t GetTerrainBonus(const MeleeUnit& attacker, const MeleeContext& context);
std::int32_t GetFlankingBonus(const MeleeUnit& attacker, const MeleeContext& context);
std::int32_t GetSupportBonus(const MeleeUnit& defender, const MeleeContext& context);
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
};

// Damage fields only. Does not validate the attack or apply its results.
MeleeDamage GenerateMeleeDamage(const MeleeUnit& attacker, const MeleeUnit& defender,
                                const MeleeContext& context, Random* random = nullptr);

} // namespace combat

// Read the twelve required fields, leaving any remaining arguments in the stream.
DamageParameters read_combat_inputs(std::istream& input);

// Read the arguments of one combat command from its line stream.
void combat_command(std::istream& input, std::ostream& output);

} // namespace c6
