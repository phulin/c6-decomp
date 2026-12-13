#pragma once

#include "c6/geometry.hpp"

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

class HealthEffects;

enum class Territory : std::int32_t { none = -1, all, friendly, neutral, enemy };

struct HealingModifiers {
    std::int32_t enemy = 0;
    std::int32_t neutral = 0;
    std::int32_t friendly = 0;

    bool operator==(const HealingModifiers&) const = default;
    void ChangeUniversalHealing(std::int32_t delta);
    void ChangeFriendlyTerritoryHeal(std::int32_t delta);
    void ChangeNeutralTerritoryHeal(std::int32_t delta);
    void ChangeEnemyTerritoryHeal(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraFriendlyHeal() const;
    [[nodiscard]] std::int32_t GetExtraNeutralHeal() const;
    [[nodiscard]] std::int32_t GetExtraEnemyHeal() const;
};

struct HealthReligionModifiers {
    std::int32_t enemy = 0, neutral = 0, friendly = 0;

    bool operator==(const HealthReligionModifiers&) const = default;
    void ChangeUniversalHealingReligion(std::int32_t delta);
    void ChangeFriendlyTerritoryHealReligion(std::int32_t delta);
    void ChangeNeutralTerritoryHealReligion(std::int32_t delta);
    void ChangeEnemyTerritoryHealReligion(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraFriendlyHealReligion() const;
    [[nodiscard]] std::int32_t GetExtraNeutralHealReligion() const;
    [[nodiscard]] std::int32_t GetExtraEnemyHealReligion() const;
};

// Supply the converted dynamic property if present.
std::int32_t GetMaxDamage(std::optional<std::int32_t> override_value);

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
    std::optional<std::int32_t> max_melee_trained{}; // Present for units using this stat.
    std::int32_t combat_modifier = 0;
    std::optional<Era> era{};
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

    bool eligible_to_heal = false;
    bool naval_domain = false;
    std::int32_t religious_strength = 0;
    HealingModifiers healing{};
    HealthReligionModifiers religious_healing{};

    [[nodiscard]] const HealingModifiers& GetHealthModifiers() const;
    [[nodiscard]] const HealthReligionModifiers& GetHealthReligionModifiers() const;

    [[nodiscard]] bool IsDead() const;
    void SetDamage(std::int32_t value, HealthEffects& effects);
    void ChangeDamage(std::int32_t delta, HealthEffects& effects);
    void ChangeTerritoryHealing(Territory territory, std::int32_t delta);
    void ChangeTerritoryHealingReligion(Territory territory, std::int32_t delta);

    [[nodiscard]] std::int32_t GetEraStrengthModifier() const;
    [[nodiscard]] std::int32_t GetCombat(bool ignore_embarkation = false) const;
};

// The caller owns the operation queue and unit lifetime. Kill is a manager request.
class DeathEffects {
public:
    virtual ~DeathEffects() = default;
    virtual void Kill(MeleeUnit& unit, bool delay, std::int32_t player) = 0;
};

class HealthEffects : public DeathEffects {
public:
    virtual ~HealthEffects() = default;
    virtual void DamageChanged(const MeleeUnit& unit, std::int32_t current, std::int32_t previous,
                               std::int32_t maximum) = 0;
    virtual bool HealOperationAtFront(const MeleeUnit& unit) = 0;
    virtual void ClearOperations(MeleeUnit& unit) = 0;
    virtual void UnitHealed(const MeleeUnit& unit, std::int32_t requested, std::int32_t actual) = 0;
};

// Manager entry points. Only the manager checks for death after damage.
void ChangeDamage(MeleeUnit& unit, std::int32_t delta, std::int32_t player, HealthEffects& effects);
bool DoDelayedDeath(MeleeUnit& unit, DeathEffects& effects);

struct HealingResource {
    bool ignores_requirement = false;
    std::int32_t owned = 0;
    std::int32_t imported = 0;
};

struct PlayerHealing {
    bool no_foreign_heal = false;
    bool no_neutral_heal = false;
    void SetNoForeignHeal(bool value);
    void SetNoNeutralHeal(bool value);
    [[nodiscard]] bool IsNoForeignHeal() const;
    [[nodiscard]] bool IsNoNeutralHeal() const;
};

struct HealingWorld;

struct HealingContext : PlayerHealing {
    bool has_plot = false;
    Territory territory = Territory::none;
    std::optional<HealingResource> strategic_resource;
    bool city = false;
    bool owned_plot = false;
    std::int32_t district_religious_rate = 0;
    std::int32_t improvement_religious_rate = 0;
    bool improvement_pillaged = false;
    // Bind the player for shared restrictions and the world for live plot and city queries.
    const PlayerHealing* player = nullptr;
    const HealingWorld* world = nullptr;
    PlotCoord location = PlotCoord::Default();
    [[nodiscard]] const PlayerHealing& restrictions() const { return player ? *player : *this; }
    [[nodiscard]] std::int32_t religious_rate(const MeleeUnit&, Territory current) const;
};

bool CanAccessResourceForUnitHealing(const HealingResource& resource);
void HealUnit(MeleeUnit* unit, const HealingContext& context, HealthEffects& effects);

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
