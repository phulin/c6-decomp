#include "c6/combat.hpp"
#include "c6/random.hpp"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
extern "C" float c6_glibc_expf(float) noexcept;
__asm__(".symver c6_glibc_expf, expf@GLIBC_2.2.5");
#endif

namespace c6 {
namespace {

constexpr std::uint16_t extra_damage_bound = 12;
constexpr std::uint32_t garrison_defense_hash = 0x5e97d629;

std::int32_t low_i32(std::int64_t value)
{
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(value));
}

std::int32_t q8(std::int32_t value)
{
    return low_i32(static_cast<std::int64_t>(value) * 256);
}

std::int32_t q8_multiply(std::int32_t left, std::int32_t right)
{
    return low_i32((static_cast<std::int64_t>(left) * right) >> 8);
}

float expf_compat(float exponent)
{
#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
    return c6_glibc_expf(exponent);
#else
    return std::exp(exponent);
#endif
}

std::int32_t truncate_to_i32(float value)
{
    if (!(value >= -0x1p31f && value < 0x1p31f)) {
        return std::numeric_limits<std::int32_t>::min();
    }
    return static_cast<std::int32_t>(value);
}

template <typename Integer>
Integer read_decimal(std::istream& input, const char* field)
{
    std::string token;
    if (input >> token) {
        std::string_view digits(token);
        if (digits.front() == '+') {
            digits.remove_prefix(1);
            if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
                throw std::invalid_argument(field);
            }
        }
        Integer value = 0;
        const auto end = digits.data() + digits.size();
        const auto [position, error] = std::from_chars(digits.data(), end, value, 10);
        if (error == std::errc{} && position == end) {
            return value;
        }
    }
    throw std::invalid_argument(field);
}

} // namespace

// Linux XP2 RVA 0x2bd8980
std::int32_t CalculateDamage(const DamageParameters& inputs, Random* random)
{
    const std::int32_t extra = inputs.average_damage || !random
        ? extra_damage_bound / 2 : random->Get(extra_damage_bound);
    if (inputs.defender_strength_q8 == 0) {
        return inputs.defender_max_hp;
    }
    if (inputs.attacker_strength_q8 == 0) {
        return inputs.min_damage;
    }

    const std::int32_t difference = low_i32(static_cast<std::int64_t>(inputs.attacker_strength_q8)
                                            - inputs.defender_strength_q8);
    const std::int32_t power = q8_multiply(difference, inputs.power_scaling_q8);
    const float exponent = static_cast<float>(power >> 8)
        + static_cast<float>(static_cast<std::uint32_t>(power) & 255) * (1.0f / 256.0f);
    const float adjusted_base = static_cast<float>(low_i32(static_cast<std::int64_t>(inputs.base_damage) + extra));
    // Store the product at float precision before adding the rounding offset.
    const volatile float product = expf_compat(exponent) * adjusted_base;
    std::int32_t damage = truncate_to_i32(std::floor(product + 0.5f));

    if (inputs.defense_hash == garrison_defense_hash && !inputs.bypass_outer_defenses) {
        const std::int32_t outer_max_q8 = q8(inputs.outer_max_hp);
        const std::int32_t remaining = low_i32(static_cast<std::int64_t>(outer_max_q8) - q8(inputs.outer_damage));
        if (remaining > 0 && inputs.outer_max_hp > 0) {
            if (outer_max_q8 == 0) {
                throw std::invalid_argument("outer max HP wraps to zero in Q8 with positive outer defense remaining");
            }
            const std::int32_t fraction = low_i32((static_cast<std::int64_t>(remaining) * 256) / outer_max_q8);
            const std::int32_t reduction = q8_multiply(q8(damage), fraction) >> 8;
            damage = low_i32(static_cast<std::int64_t>(damage) - reduction);
        }
    }

    if (damage < inputs.min_damage) {
        return inputs.min_damage;
    }
    return damage > inputs.defender_max_hp ? inputs.defender_max_hp : damage;
}

namespace combat {
namespace {

constexpr std::int32_t max_hit_points = 100;

std::int32_t add(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) + right);
}

std::int32_t subtract(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) - right);
}

std::int32_t multiply(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) * right);
}

std::int32_t float_q8(float value)
{
    const float whole = std::floor(value);
    const auto fraction = truncate_to_i32((value - whole) * 256.0f) & 255;
    return q8(truncate_to_i32(whole)) | fraction;
}

void change_healing(HealingModifiers& modifiers, Territory territory, std::int32_t delta)
{
    if (territory == Territory::all || territory == Territory::enemy) {
        modifiers.enemy = add(modifiers.enemy, delta);
    }
    if (territory == Territory::all || territory == Territory::neutral) {
        modifiers.neutral = add(modifiers.neutral, delta);
    }
    if (territory == Territory::all || territory == Territory::friendly) {
        modifiers.friendly = add(modifiers.friendly, delta);
    }
}

std::int32_t healing_rate(const MeleeUnit& unit, const HealingContext& context)
{
    const auto territory = context.territory;
    if (unit.naval_domain) {
        switch (territory) {
        case Territory::friendly: return add(20, unit.healing.friendly);
        case Territory::neutral: return unit.healing.neutral;
        case Territory::enemy: return unit.healing.enemy;
        default: return 0;
        }
    }

    if (unit.religious_strength > 0) {
        const auto improvement = context.owned_plot && !context.improvement_pillaged
            ? std::max(0, context.improvement_religious_rate) : 0;
        auto rate = std::max(context.district_religious_rate, improvement);
        switch (territory) {
        case Territory::friendly: rate = add(rate, unit.religious_healing.friendly); break;
        case Territory::neutral: rate = add(rate, unit.religious_healing.neutral); break;
        case Territory::enemy: rate = add(rate, unit.religious_healing.enemy); break;
        default: break;
        }
        return context.owned_plot ? add(rate, context.city_extra_religious_heal) : rate;
    }

    std::int32_t rate = 0;
    if (territory == Territory::friendly) {
        rate = add(context.city ? 20 : 15, unit.healing.friendly);
    } else if (!unit.embarked) {
        if (territory == Territory::enemy) {
            rate = add(5, unit.healing.enemy);
        } else if (territory == Territory::neutral) {
            rate = add(10, unit.healing.neutral);
        }
    }
    return context.owned_plot ? add(rate, context.governor_extra_heal) : rate;
}

std::int32_t health_and_fuel(const MeleeUnit& unit)
{
    std::int32_t modifier = 0;
    if (!unit.no_reduction_for_damage) {
        const auto percent = multiply(unit.damage, 100) / max_hit_points;
        modifier = subtract(0, GetStrengthReductionForDamage(percent, unit.reduction_percent));
    }
    if (unit.major && unit.fuel_reduction > 0) {
        modifier = subtract(modifier, q8(unit.fuel_reduction));
    }
    return modifier;
}

std::int32_t adjacency_bonus(const MeleeUnit& unit, const MeleeContext& context, bool flanking)
{
    if (!unit.combat_adjacency) {
        return 0;
    }
    std::int32_t count = 0;
    for (const auto& neighbor : context.adjacent_to_defender) {
        if (neighbor.owner != unit.owner || neighbor.id == unit.id || !neighbor.combat) {
            continue;
        }
        if (flanking && (neighbor.air || neighbor.embarked)) {
            continue;
        }
        count = add(count, 1);
    }
    if (count <= 0) {
        return 0;
    }
    const auto base = q8(multiply(count, 2));
    const auto percent = flanking ? unit.flanking_percent : unit.support_percent;
    // Q8 division by Q8(100) truncates toward zero, unlike the wounded percentage.
    return add(base, q8_multiply(base, q8(percent) / 100));
}

} // namespace

std::int32_t Strength::RoundedModifier() const
{
    return (modifier_q8 >> 8) + ((modifier_q8 >> 7) & 1);
}

// Linux XP2 RVA 0x2bd8b80
std::int32_t CalculateUnitVsUnitDamage(Strength defender, Strength attacker, Random* random)
{
    if (defender.base_q8 <= 0) {
        return truncate_to_i32((65.0f * 0.01f) * max_hit_points);
    }

    DamageParameters inputs{};
    inputs.attacker_strength_q8 = add(attacker.base_q8, attacker.modifier_q8);
    inputs.defender_strength_q8 = add(defender.base_q8, defender.modifier_q8);
    inputs.defender_max_hp = max_hit_points;
    inputs.average_damage = random == nullptr;
    inputs.power_scaling_q8 = float_q8(0.04f);
    inputs.min_damage = 1;
    inputs.base_damage = 24;
    inputs.power_dampener = 5;
    return CalculateDamage(inputs, random);
}

// Linux XP2 RVA 0x2bda490
std::int32_t GetStrengthReductionForDamage(std::int32_t damage_percent, std::int32_t reduction_percent,
                                           std::int32_t multiplier)
{
    const auto base = q8(multiplier < 0 ? 10 : multiplier);
    const auto reduction = float_q8(static_cast<float>(reduction_percent) * 0.01f);
    const auto adjusted = subtract(base, q8_multiply(base, reduction));
    return q8_multiply(float_q8(static_cast<float>(damage_percent) * 0.01f), adjusted);
}

std::int32_t GetMaxDamage(std::optional<std::int32_t> override_value)
{
    return override_value.value_or(max_hit_points);
}

// Linux XP2 RVA 0x20a8dc0
bool MeleeUnit::IsDead() const
{
    return damage >= max_damage;
}

// Linux XP2 RVA 0x2c27520
void MeleeUnit::SetDamage(std::int32_t value, HealthEffects& effects)
{
    const auto previous = damage;
    // The storage cap is global even when the death threshold is overridden.
    damage = std::clamp(value, 0, max_hit_points);
    if (damage != previous) {
        effects.DamageChanged(*this, damage, previous, max_damage);
    }
    if (damage <= 0 && effects.HealOperationAtFront(*this)) {
        effects.ClearOperations(*this);
    }
}

// Linux XP2 RVA 0x2c27630
void MeleeUnit::ChangeDamage(std::int32_t delta, HealthEffects& effects)
{
    SetDamage(add(damage, delta), effects);
}

// Linux XP2 RVA 0x26af2c0
void ChangeDamage(MeleeUnit& unit, std::int32_t delta, std::int32_t player, HealthEffects& effects)
{
    unit.ChangeDamage(delta, effects);
    if (unit.IsDead()) {
        effects.Kill(unit, true, player);
    }
}

// Linux XP2 RVA 0x26af300
bool DoDelayedDeath(MeleeUnit& unit, DeathEffects& effects)
{
    if (!unit.delayed_death) {
        return false;
    }
    effects.Kill(unit, false, -1);
    return true;
}

void MeleeUnit::ChangeTerritoryHealing(Territory territory, std::int32_t delta)
{
    change_healing(healing, territory, delta);
}

void MeleeUnit::ChangeTerritoryHealingReligion(Territory territory, std::int32_t delta)
{
    change_healing(religious_healing, territory, delta);
}

bool CanAccessResourceForUnitHealing(const HealingResource& resource)
{
    return resource.ignores_requirement || add(resource.owned, resource.imported) >= 1;
}

void HealUnit(MeleeUnit* unit, const HealingContext& context, HealthEffects& effects)
{
    if (!unit || !unit->eligible_to_heal || unit->delayed_death || !context.has_plot) {
        return;
    }
    if (context.strategic_resource) {
        const auto& resource = *context.strategic_resource;
        if (!CanAccessResourceForUnitHealing(resource) && resource.owned <= 0) {
            return;
        }
    }
    if ((context.territory == Territory::enemy && context.no_foreign_heal)
        || (context.territory == Territory::neutral && context.no_neutral_heal)) {
        return;
    }
    const auto rate = healing_rate(*unit, context);
    if (rate > 0) {
        const auto previous = unit->damage;
        unit->ChangeDamage(-rate, effects);
        effects.UnitHealed(*unit, rate, subtract(previous, unit->damage));
    }
}

std::int32_t MeleeUnit::GetEraStrengthModifier() const
{
    return era ? multiply(strength_per_era, era->chronology_index) : 0;
}

std::int32_t MeleeUnit::GetCombat(bool ignore_embarkation) const
{
    auto base = combat;
    if (max_melee_trained && *max_melee_trained > base) {
        base = *max_melee_trained;
    }
    if (!ignore_embarkation && embarked && !can_fight_embarked && !hero && era
        && formation_class != FormationClass::support && formation_class != FormationClass::civilian) {
        base = era->embarked_strength;
    }
    // The signed branches use the flags of the additions themselves.
    auto strength = static_cast<std::int64_t>(base) + (combat_modifier > 0 ? combat_modifier : 0);
    if (strength > 0 && formation != MilitaryFormation::standard) {
        const auto bonus = formation == MilitaryFormation::corps ? 10 : 17;
        strength = static_cast<std::int64_t>(low_i32(strength)) + add(bonus, formation_adjustment);
    }
    return strength > 0 ? add(low_i32(strength), GetEraStrengthModifier()) : low_i32(strength);
}

std::int32_t GetBonusesVsOpponent(const MeleeUnit& unit, bool opponent_is_barbarian)
{
    return opponent_is_barbarian ? q8(unit.versus_barbarian) : 0;
}

std::int32_t GetFortificationBonus(const MeleeUnit& defender)
{
    return defender.fortify_turns > 0 ? q8(multiply(defender.fortify_turns, 3)) : 0;
}

std::int32_t GetTerrainBonus(const MeleeUnit& attacker, const MeleeContext& context)
{
    auto bonus = context.plot_defense;
    if (context.improvement_defense) {
        if (!context.improvement_pillaged && *context.improvement_defense > 0) {
            bonus = add(bonus, *context.improvement_defense);
        }
    } else {
        for (const auto defense : context.building_defenses) {
            if (defense > 0) {
                bonus = add(bonus, defense);
            }
        }
    }
    if (context.river_crossing && !attacker.ignore_rivers) {
        bonus = add(bonus, 5);
    }
    return q8(bonus);
}

std::int32_t GetFlankingBonus(const MeleeUnit& attacker, const MeleeContext& context)
{
    return adjacency_bonus(attacker, context, true);
}

std::int32_t GetSupportBonus(const MeleeUnit& defender, const MeleeContext& context)
{
    return adjacency_bonus(defender, context, false);
}

std::int32_t GetMiscellaneousAttackBonus(const MeleeUnit& attacker)
{
    return attacker.attack_per_luxury > 0 ? q8(multiply(attacker.owned_luxuries, attacker.attack_per_luxury)) : 0;
}

std::int32_t GetAmphibiousAttackPenalty(const MeleeUnit& attacker, const MeleeContext& context)
{
    return attacker.embarked && !attacker.can_fight_embarked && !attacker.ignore_shores && context.coastal_land
        ? q8(-10) : 0;
}

std::int32_t GetUnusedMovementCombatBonus(const MeleeUnit& unit)
{
    return unit.per_unused_move > 0 ? q8_multiply(unit.remaining_moves_q8, q8(unit.per_unused_move)) : 0;
}

std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const MeleeUnit& defender,
                                       const MeleeContext& context)
{
    if (attacker.delayed_death || defender.delayed_death) {
        return 0;
    }
    const auto penalties = add(health_and_fuel(attacker), GetAmphibiousAttackPenalty(attacker, context));
    auto bonuses = GetBonusesVsOpponent(attacker, defender.barbarian);
    bonuses = add(bonuses, GetFlankingBonus(attacker, context));
    bonuses = add(bonuses, GetMiscellaneousAttackBonus(attacker));
    bonuses = add(bonuses, GetUnusedMovementCombatBonus(attacker));
    return add(add(bonuses, context.other_attack_q8), penalties);
}

std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const MeleeUnit& attacker,
                                        const MeleeContext& context)
{
    if (defender.formation_class == FormationClass::support && defender.GetCombat() == 0
        && defender.anti_air_combat == 0) {
        return 0;
    }
    const auto penalties = health_and_fuel(defender);
    if (defender.embarked && !defender.can_fight_embarked && context.pass_results_to_modifiers) {
        return penalties;
    }
    auto bonuses = GetBonusesVsOpponent(defender, attacker.barbarian);
    bonuses = add(bonuses, GetTerrainBonus(attacker, context));
    bonuses = add(bonuses, GetFortificationBonus(defender));
    bonuses = add(bonuses, GetSupportBonus(defender, context));
    bonuses = add(bonuses, GetUnusedMovementCombatBonus(defender));
    return add(add(bonuses, context.other_defense_q8), penalties);
}

// Partial, damage fields shared with the full unit operation.
// Linux XP2 RVA 0x28cf960
MeleeDamage GenerateMeleeDamage(const MeleeUnit& attacker, const MeleeUnit& defender,
                                const MeleeContext& context, Random* random)
{
    MeleeDamage result{};
    auto& a = result.attacker;
    auto& d = result.defender;
    a.strength.base_q8 = q8(attacker.GetCombat(attacker.embarked && context.coastal_land));
    d.strength.base_q8 = q8(defender.GetCombat());
    if (defender.formation_class == FormationClass::civilian) {
        return result;
    }
    a.strength.modifier_q8 = GetAttackStrengthModifier(attacker, defender, context);
    d.strength.modifier_q8 = GetDefenseStrengthModifier(defender, attacker, context);
    d.damage_to = CalculateUnitVsUnitDamage(d.strength, a.strength, random);
    if (!defender.embarked || defender.can_fight_embarked) {
        a.damage_to = CalculateUnitVsUnitDamage(a.strength, d.strength, random);
    }
    if (defender.formation_class == FormationClass::support) {
        d.damage_to = max_hit_points;
    }
    d.final_damage_to = add(defender.damage, d.damage_to);
    a.final_damage_to = add(attacker.damage, a.damage_to);
    if (d.final_damage_to >= defender.max_damage && a.final_damage_to >= attacker.max_damage) {
        // Preserve one HP on the side with less excess damage. Ties favor the attacker.
        const bool save_defender = subtract(a.final_damage_to, attacker.max_damage)
            > subtract(d.final_damage_to, defender.max_damage);
        auto& survivor = save_defender ? d : a;
        const auto& unit = save_defender ? defender : attacker;
        survivor.final_damage_to = subtract(unit.max_damage, 1);
        survivor.damage_to = subtract(survivor.final_damage_to, unit.damage);
    }
    return result;
}

} // namespace combat

DamageParameters read_combat_inputs(std::istream& input)
{
    DamageParameters inputs{};
    inputs.attacker_strength_q8 = read_decimal<std::int32_t>(input, "invalid attacker strength");
    inputs.defender_strength_q8 = read_decimal<std::int32_t>(input, "invalid defender strength");
    inputs.defender_max_hp = read_decimal<std::int32_t>(input, "invalid defender max HP");
    inputs.outer_damage = read_decimal<std::int32_t>(input, "invalid outer damage");
    inputs.outer_max_hp = read_decimal<std::int32_t>(input, "invalid outer max HP");
    inputs.defense_hash = read_decimal<std::uint32_t>(input, "invalid defense hash");
    inputs.power_scaling_q8 = read_decimal<std::int32_t>(input, "invalid power scaling");
    inputs.min_damage = read_decimal<std::int32_t>(input, "invalid minimum damage");
    inputs.base_damage = read_decimal<std::int32_t>(input, "invalid base damage");
    inputs.power_dampener = read_decimal<std::int32_t>(input, "invalid power dampener");
    inputs.max_extra_damage = read_decimal<std::int32_t>(input, "invalid maximum extra damage");
    const auto bypass = read_decimal<std::int32_t>(input, "invalid outer defense bypass");
    if (bypass != 0 && bypass != 1) {
        throw std::invalid_argument("outer defense bypass must be 0 or 1");
    }
    inputs.bypass_outer_defenses = bypass == 1;
    return inputs;
}

void combat_command(std::istream& input, std::ostream& output)
{
    const auto inputs = read_combat_inputs(input);
    if ((input >> std::ws).eof()) {
        output << CalculateDamage(inputs) << '\n';
        return;
    }

    Random random;
    random.seed = read_decimal<std::uint32_t>(input, "invalid random seed");
    random.calls = read_decimal<std::uint32_t>(input, "invalid random call count");
    if (!(input >> std::ws).eof()) {
        throw std::invalid_argument("unexpected trailing combat argument");
    }
    const auto damage = CalculateDamage(inputs, &random);
    output << damage << ' ' << random.seed << ' ' << random.calls << '\n';
}

} // namespace c6
