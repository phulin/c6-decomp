#include "c6/combat.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

constexpr c6::DamageParameters ordinary{256, 256, 100, 0, 0, 0, 256, 1, 24, 0, 0, false};
constexpr std::uint32_t garrison = 0x5e97d629;
constexpr auto i32_min = std::numeric_limits<std::int32_t>::min();
constexpr auto i32_max = std::numeric_limits<std::int32_t>::max();

void check(bool condition, std::string_view failure)
{
    if (!condition) {
        throw std::runtime_error(std::string(failure));
    }
}

void check_damage(c6::DamageParameters input, std::int32_t expected, std::string_view failure)
{
    const auto actual = c6::CalculateDamage(input);
    if (actual != expected) {
        std::ostringstream error;
        error << failure << " (expected " << expected << ", got " << actual << ')';
        throw std::runtime_error(error.str());
    }
}

void check_base_strength()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    unit.combat = 20;
    unit.combat_modifier = -3;
    unit.strength_per_era = 4;
    check(unit.GetEraStrengthModifier() == 0 && unit.GetCombat() == 20, "no era and negative base modifier");
    unit.era = Era{2, 15};
    unit.formation = MilitaryFormation::corps;
    unit.formation_adjustment = 2;
    unit.max_melee_trained = 30;
    unit.combat_modifier = 4;
    check(unit.GetEraStrengthModifier() == 8 && unit.GetCombat() == 54, "trained strength plus corps and era");
    unit.embarked = true;
    check(unit.GetCombat() == 39 && unit.GetCombat(true) == 54, "embarked era strength replaces trained strength");
    unit.hero = true;
    check(unit.GetCombat() == 54, "hero keeps ordinary combat");
    unit.hero = false;
    unit.can_fight_embarked = true;
    unit.formation = MilitaryFormation::army;
    unit.max_melee_trained = 1;
    check(unit.GetCombat() == 51, "army with lower trained strength");
    unit.formation_adjustment = -42;
    check(unit.GetCombat() == -1, "nonpositive formation subtotal skips era");
    unit = {};
    unit.formation = MilitaryFormation::army;
    unit.era = Era{3, 21};
    unit.strength_per_era = 4;
    check(unit.GetCombat() == 0, "zero strength cannot gain formation or era bonuses");
    unit.formation = MilitaryFormation::standard;
    unit.combat = i32_max;
    unit.combat_modifier = 1;
    check(unit.GetCombat() == i32_min + 12, "signed add flags gate the era bonus");
}

void check_wounds()
{
    using namespace c6::combat;
    check(GetStrengthReductionForDamage(0, 0) == 0, "no wounds");
    check(GetStrengthReductionForDamage(33, 0) == 840, "percent quantized before multiplication");
    check(GetStrengthReductionForDamage(90, 0, -9) == 2300, "negative multiplier selects stock ten");
    check(GetStrengthReductionForDamage(50, 25, 8) == 768, "custom multiplier and mitigation");
    check(GetStrengthReductionForDamage(33, 33) == 564, "separate percentage conversions");
    check(GetStrengthReductionForDamage(100, -1) == 2590, "negative percentage uses floor then fractional byte");
    check(GetStrengthReductionForDamage(50, 125) == -320, "over-mitigation is not clamped");
    check(GetStrengthReductionForDamage(100, 0, 0) == 0, "explicit zero multiplier");
    check(Strength{0, 128}.RoundedModifier() == 1 && Strength{0, -128}.RoundedModifier() == 0,
          "half ties towards positive infinity");
    check(Strength{0, -129}.RoundedModifier() == -1 && Strength{0, i32_max}.RoundedModifier() == 8388608,
          "round signed Q8 without overflow");

    MeleeUnit unit{};
    unit.damage = 5;
    unit.max_damage = 50;
    unit.fuel_reduction = 3;
    check(GetAttackStrengthModifier(unit, {}, {}) == -120, "global HP denominator and minor player fuel exemption");
    unit.major = true;
    check(GetDefenseStrengthModifier(unit, {}, {}) == -888, "defense includes both wounds and fuel");
    unit.no_reduction_for_damage = true;
    check(GetAttackStrengthModifier(unit, {}, {}) == -768, "damage exemption preserves fuel penalty");
    unit.fuel_reduction = -1;
    check(GetDefenseStrengthModifier(unit, {}, {}) == 0, "negative fuel penalty ignored");
}

void check_melee_bonuses()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    unit.owner = 3;
    unit.id = 4;
    unit.versus_barbarian = -2;
    unit.fortify_turns = 3;
    unit.owned_luxuries = 3;
    unit.attack_per_luxury = 2;
    unit.remaining_moves_q8 = 320;
    unit.per_unused_move = 3;
    check(GetBonusesVsOpponent(unit, false) == 0 && GetBonusesVsOpponent(unit, true) == -512,
          "signed barbarian modifier");
    check(GetFortificationBonus(unit) == 9 * 256, "no local cap on fortification turns");
    check(GetMiscellaneousAttackBonus(unit) == 6 * 256, "owned luxury count");
    check(GetUnusedMovementCombatBonus(unit) == 960, "fractional unused moves");
    unit.fortify_turns = -1;
    unit.attack_per_luxury = -1;
    unit.per_unused_move = -1;
    check(GetFortificationBonus(unit) == 0 && GetMiscellaneousAttackBonus(unit) == 0
              && GetUnusedMovementCombatBonus(unit) == 0, "nonpositive bonus gates");

    MeleeContext context{};
    context.plot_defense = -2;
    context.river_crossing = true;
    context.building_defenses = {3, -1, 4};
    check(GetTerrainBonus(unit, context) == 10 * 256, "river and positive building defenses");
    context.improvement_defense = 5;
    check(GetTerrainBonus(unit, context) == 8 * 256, "improvement displaces buildings");
    context.improvement_pillaged = true;
    unit.ignore_rivers = true;
    check(GetTerrainBonus(unit, context) == -512, "pillaged improvement still precludes building lookup");

    unit.embarked = true;
    context.coastal_land = true;
    check(GetAmphibiousAttackPenalty(unit, context) == -2560, "amphibious landing");
    unit.ignore_shores = true;
    check(GetAmphibiousAttackPenalty(unit, context) == 0, "ignore shores");

    context.adjacent_to_defender = {
        {3, 4, true, false, false}, {3, 5, true, false, false}, {3, 6, true, true, false},
        {3, 7, true, false, true}, {3, 8, false, false, false}, {1, 5, true, false, false},
    };
    check(GetFlankingBonus(unit, context) == 0 && GetSupportBonus(unit, context) == 0, "adjacency locked");
    unit.combat_adjacency = true;
    unit.flanking_percent = -1;
    unit.support_percent = 25;
    check(GetFlankingBonus(unit, context) == 508, "one flanker with signed Q8 division");
    check(GetSupportBonus(unit, context) == 1920, "support includes air and embarked combat units");

    unit.damage = 10;
    context.other_attack_q8 = 123;
    context.other_defense_q8 = 456;
    check(GetAttackStrengthModifier(unit, {}, context) == 381, "flanking plus other effects and wounds");
    check(GetDefenseStrengthModifier(unit, {}, context) == -250, "embarked result path returns penalties only");
    context.pass_results_to_modifiers = false;
    check(GetDefenseStrengthModifier(unit, {}, context) == 2894, "attacker still crosses river with null results");
    unit.delayed_death = true;
    check(GetAttackStrengthModifier(unit, {}, context) == 0 && GetAttackStrengthModifier({}, unit, context) == 0,
          "delayed death on either side cancels attack modifier");
}

void check_unit_damage()
{
    using namespace c6::combat;
    // Two original wrapper calls from the native 60916 observation.
    c6::Random random;
    random.Initialize(0x33fda7af);
    random.calls = 0xe1570;
    random.SetSynchronous(true);
    const Strength defender{130 * 256, 0};
    const Strength attacker{85 * 256, 5 * 256};
    check(CalculateUnitVsUnitDamage(defender, attacker, &random) == 6, "recorded unit damage");
    check(random.seed == 0x8c71e7bc && random.calls == 0xe1571, "recorded first draw");
    check(CalculateUnitVsUnitDamage(attacker, defender, &random) == 100, "recorded retaliation");
    check(random.seed == 0x78832345 && random.calls == 0xe1572, "recorded second draw");
    check(random.sync == 1 && random.locks == 0 && random.resets == 0, "other synchronous stream fields");

    check(CalculateUnitVsUnitDamage({0, 256}, attacker, &random) == 65
              && CalculateUnitVsUnitDamage({-1, 1000}, attacker, &random) == 65, "base gate precedes modifiers");
    check(random.calls == 0xe1572 && random.seed == 0x78832345, "base gate skips draw");
    check(CalculateUnitVsUnitDamage({256, -256}, attacker, &random) == 100 && random.calls == 0xe1573,
          "modified zero defense draws once");
    check(CalculateUnitVsUnitDamage({256, 0}, {i32_min, i32_min}) == 1, "wrapped zero attack");
}

void check_melee_damage()
{
    using namespace c6::combat;
    MeleeUnit attacker{};
    attacker.combat = 20;
    MeleeUnit defender = attacker;
    attacker.damage = 5;
    auto result = GenerateMeleeDamage(attacker, defender, {});
    check(result.attacker.strength.RoundedModifier() == 0 && result.defender.damage_to == 29,
          "unrounded negative fractional strength reaches damage");
    check(result.attacker.damage_to == 30 && result.attacker.final_damage_to == 35, "retaliation uses prior health");

    attacker.damage = defender.damage = 90;
    result = GenerateMeleeDamage(attacker, defender, {});
    check(result.attacker.damage_to == 9 && result.attacker.final_damage_to == 99
              && result.defender.final_damage_to == 120, "lethal tie preserves attacker and leaves overkill");
    attacker.max_damage = 99;
    result = GenerateMeleeDamage(attacker, defender, {});
    check(result.defender.damage_to == 9 && result.defender.final_damage_to == 99
              && result.attacker.final_damage_to == 120, "higher attacker overkill preserves defender");

    attacker.damage = defender.damage = 0;
    attacker.max_damage = 100;
    c6::Random random;
    random.Initialize(123456);
    result = GenerateMeleeDamage(attacker, defender, {}, &random);
    check(result.defender.damage_to == 33 && result.attacker.damage_to == 31, "defender takes first draw");
    check(random.calls == 2 && random.seed == 2738643646u, "two ordered draws");
    defender.embarked = true;
    result = GenerateMeleeDamage(attacker, defender, {}, &random);
    check(result.attacker.damage_to == 0 && random.calls == 3, "embarked defender cannot retaliate");
    defender.embarked = false;
    defender.formation_class = FormationClass::support;
    defender.combat = 0;
    defender.fortify_turns = 1;
    result = GenerateMeleeDamage(attacker, defender, {}, &random);
    check(result.defender.strength.modifier_q8 == 0 && result.defender.damage_to == 100
              && result.attacker.damage_to == 1 && random.calls == 4, "support override follows both calls");
    defender.formation_class = FormationClass::civilian;
    result = GenerateMeleeDamage(attacker, defender, {}, &random);
    check(result.defender.damage_to == 0 && result.attacker.damage_to == 0 && random.calls == 4,
          "civilian defender bypasses both calls");

    MeleeContext landing{};
    landing.coastal_land = true;
    landing.plot_defense = 3;
    defender.formation_class = FormationClass::land_combat;
    defender.combat = 20;
    defender.barbarian = true;
    attacker.versus_barbarian = 5;
    attacker.embarked = true;
    attacker.era = Era{1, 12};
    result = GenerateMeleeDamage(attacker, defender, landing);
    check(result.attacker.strength.base_q8 == 20 * 256 && result.attacker.strength.modifier_q8 == -5 * 256,
          "coastal assault uses land base, barbarian bonus and landing penalty");
    check(result.defender.strength.modifier_q8 == 6 * 256, "terrain and fortification stack on defense");
}

using c6::combat::MeleeUnit;

struct HealthLog final : c6::combat::HealthEffects {
    std::string calls;
    bool healing = false;
    std::int32_t requested = 0;
    std::int32_t actual = 0;
    std::int32_t previous = 0;
    std::int32_t killer = 0;

    void DamageChanged(const MeleeUnit& unit, std::int32_t current, std::int32_t old,
                       std::int32_t maximum) override
    {
        check(unit.damage == current && unit.max_damage == maximum && old != current, "damage event arguments");
        previous = old;
        calls += 'D';
    }

    bool HealOperationAtFront(const MeleeUnit& unit) override
    {
        check(unit.damage == 0, "only query operations at zero");
        calls += 'Q';
        return healing;
    }

    void ClearOperations(MeleeUnit&) override
    {
        check(healing, "only clear a leading heal operation");
        healing = false;
        calls += 'C';
    }

    void UnitHealed(const MeleeUnit&, std::int32_t amount, std::int32_t change) override
    {
        requested = amount;
        actual = change;
        calls += 'H';
    }

    void Kill(MeleeUnit& unit, bool delay, std::int32_t player) override
    {
        killer = player;
        calls += delay ? 'K' : 'X';
        // Stand in for the external unit owner.
        if (delay) {
            unit.delayed_death = true;
        }
    }
};

void check_apply_damage()
{
    using namespace c6::combat;
    HealthLog log;
    MeleeUnit unit;
    check(GetMaxDamage(std::nullopt) == 100 && GetMaxDamage(-2) == -2, "dynamic override is unbounded");
    unit.max_damage = GetMaxDamage(60);
    unit.SetDamage(59, log);
    check(unit.damage == 59 && !unit.IsDead() && log.previous == 0 && log.calls == "D", "one HP left");
    unit.ChangeDamage(1, log);
    check(unit.IsDead() && log.calls == "DD" && !unit.delayed_death, "instance setter leaves death to manager");
    check(!DoDelayedDeath(unit, log), "dead without delay flag");
    log.calls.clear();
    ChangeDamage(unit, 80, 4, log);
    check(unit.damage == 100 && log.calls == "DK" && log.previous == 60 && log.killer == 4,
          "manager reports globally capped damage before kill");
    ChangeDamage(unit, 1, 5, log);
    check(log.calls == "DKK" && log.killer == 5, "already dead still requests delayed kill");
    unit.ChangeDamage(i32_max, log);
    check(unit.damage == 0 && log.calls == "DKKDQ" && !unit.IsDead(), "wrapped addition precedes clamp");
    check(DoDelayedDeath(unit, log) && log.calls == "DKKDQX" && log.killer == -1,
          "delayed cleanup uses the flag alone and no killer");

    unit = {};
    log = {};
    unit.max_damage = 120;
    ChangeDamage(unit, 145, 2, log);
    check(!unit.IsDead() && unit.damage == 100 && log.calls == "D", "override above cap cannot be reached");
    log.healing = true;
    unit.SetDamage(-1, log);
    check(log.calls == "DDQC" && !log.healing && log.previous == 100, "direct healing clears without healed signal");
    log.healing = true;
    unit.max_damage = 0;
    ChangeDamage(unit, 0, 7, log);
    check(log.calls == "DDQCQCK", "unchanged zero still clears before manager death check");
}

void check_healing_modifiers()
{
    using namespace c6::combat;
    MeleeUnit unit;
    unit.ChangeTerritoryHealing(Territory::none, 9);
    unit.ChangeTerritoryHealing(Territory::all, 3);
    unit.ChangeTerritoryHealing(Territory::enemy, -5);
    unit.ChangeTerritoryHealing(Territory::neutral, 2);
    unit.ChangeTerritoryHealing(Territory::friendly, i32_max);
    unit.ChangeTerritoryHealingReligion(Territory::all, -1);
    unit.ChangeTerritoryHealingReligion(Territory::enemy, 4);
    unit.ChangeTerritoryHealingReligion(Territory::neutral, -7);
    unit.ChangeTerritoryHealingReligion(Territory::friendly, 9);
    unit.ChangeTerritoryHealingReligion(static_cast<Territory>(4), 123);
    check(unit.healing == HealingModifiers{-2, 5, i32_min + 2}, "ordinary healing uses wrapped territory changes");
    check(unit.religious_healing == HealingModifiers{3, -8, 8}, "religious modifiers stored separately");
}

void check_healing_gates()
{
    using namespace c6::combat;
    check(!CanAccessResourceForUnitHealing({}) && CanAccessResourceForUnitHealing({true, 0, 0})
              && CanAccessResourceForUnitHealing({false, 0, 1}), "resource exemption and imports");
    check(!CanAccessResourceForUnitHealing({false, i32_max, 1}), "resource sum wraps");
    MeleeUnit unit;
    unit.damage = 50;
    HealingContext context;
    context.territory = Territory::friendly;
    HealthLog log;
    unit.eligible_to_heal = true;
    HealUnit(&unit, context, log);
    context.has_plot = true;
    HealUnit(nullptr, context, log);
    unit.eligible_to_heal = false;
    HealUnit(&unit, context, log);
    unit.eligible_to_heal = true;
    unit.delayed_death = true;
    HealUnit(&unit, context, log);
    unit.delayed_death = false;
    context.strategic_resource = HealingResource{};
    HealUnit(&unit, context, log);
    context.strategic_resource = HealingResource{false, 1, -1};
    context.no_foreign_heal = context.no_neutral_heal = true;
    context.territory = Territory::neutral;
    HealUnit(&unit, context, log);
    context.territory = Territory::enemy;
    HealUnit(&unit, context, log);
    check(unit.damage == 50 && log.calls.empty(), "rejected heals leave damage and callbacks unchanged");
    context.territory = Territory::friendly;
    HealUnit(&unit, context, log);
    check(unit.damage == 35 && log.calls == "DH" && unit.eligible_to_heal, "owned resource fallback");
    unit.damage = 4;
    log.calls.clear();
    log.healing = true;
    HealUnit(&unit, context, log);
    check(unit.damage == 0 && log.calls == "DQCH" && log.requested == 15 && log.actual == 4,
          "report damage then clear then signal actual healing");
    HealUnit(&unit, context, log);
    check(log.calls == "DQCHQH" && log.requested == 15 && log.actual == 0, "full HP still sends heal signal");
}

void check_healing_rates()
{
    using namespace c6::combat;
    MeleeUnit unit;
    unit.eligible_to_heal = true;
    unit.healing = {2, 3, 4};
    HealingContext context;
    context.has_plot = true;
    context.governor_extra_heal = 6;
    auto expect = [&](Territory territory, std::int32_t rate, std::string_view message) {
        HealthLog log;
        context.territory = territory;
        unit.damage = 80;
        HealUnit(&unit, context, log);
        check(unit.damage == 80 - rate && log.requested == rate && log.actual == rate
                  && log.calls == (rate ? "DH" : ""), message);
    };
    expect(Territory::enemy, 7, "enemy land");
    expect(Territory::neutral, 13, "neutral land");
    unit.embarked = true;
    expect(Territory::enemy, 0, "no embarked enemy healing");
    expect(Territory::neutral, 0, "no embarked neutral healing");
    expect(Territory::friendly, 19, "embarked friendly healing");
    context.owned_plot = context.city = true;
    expect(Territory::friendly, 30, "garrison plus governor");
    unit.religious_strength = 1;
    unit.religious_healing = {1, 2, 3};
    context.district_religious_rate = 9;
    context.improvement_religious_rate = 12;
    context.city_extra_religious_heal = 4;
    expect(Territory::friendly, 19, "higher improvement replaces district plus religious bonuses");
    context.improvement_pillaged = true;
    expect(Territory::friendly, 16, "pillaged improvement");
    context.improvement_pillaged = context.owned_plot = false;
    expect(Territory::neutral, 11, "foreign plot excludes improvement and purchasing city");
    expect(Territory::enemy, 10, "religious enemy bonus survives embarkation");
    unit.naval_domain = true;
    context.owned_plot = true;
    expect(Territory::friendly, 24, "naval precedes religion and excludes governor");
    expect(Territory::neutral, 3, "neutral naval bonus alone");
    expect(Territory::enemy, 2, "enemy naval bonus alone");
    unit.healing.enemy = -1;
    expect(Territory::enemy, 0, "nonpositive rate suppressed");
}

void check_formula()
{
    check_damage(ordinary, 30, "equal strength uses average extra damage");

    auto input = ordinary;
    input.attacker_strength_q8 = 128;
    check_damage(input, 18, "negative fractional exponent");

    input.attacker_strength_q8 = 512;
    input.power_scaling_q8 = 64;
    check_damage(input, 39, "positive fractional exponent");

    input.power_dampener = i32_min;
    input.max_extra_damage = i32_max;
    check_damage(input, 39, "power dampener and maximum extra damage leave damage unchanged");

    input.attacker_strength_q8 = i32_max;
    input.defender_strength_q8 = i32_min;
    input.power_scaling_q8 = 65536;
    check_damage(input, 11, "strength difference wraps before scaling");

    input = ordinary;
    input.base_damage = i32_max;
    input.min_damage = i32_min;
    check_damage(input, i32_min, "adjusted base wraps before conversion to float");

    input = ordinary;
    input.attacker_strength_q8 = 65536;
    check_damage(input, 1, "overflow converts to the indefinite integer before applying the minimum");

    input = ordinary;
    input.defender_max_hp = 10;
    check_damage(input, 10, "damage caps at defender max HP");
    input.min_damage = 35;
    check_damage(input, 35, "the minimum wins when damage falls below it");
}

void check_defenses()
{
    auto input = ordinary;
    input.outer_max_hp = 3;
    input.outer_damage = 1;
    check_damage(input, 30, "unrelated defense hash");

    input.defense_hash = garrison;
    check_damage(input, 11, "Garrison reduction retains Q8 truncation");
    input.outer_damage = 0;
    check_damage(input, 1, "intact Garrison reduces damage to the minimum");
    input.outer_damage = 3;
    check_damage(input, 30, "depleted Garrison");

    input.outer_damage = 0;
    input.bypass_outer_defenses = true;
    check_damage(input, 30, "defense bypass");

    input.bypass_outer_defenses = false;
    input.outer_max_hp = 1 << 24;
    input.outer_damage = -1;
    try {
        c6::CalculateDamage(input);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("Garrison must reject a wrapped zero divisor");
}

void check_damage_parameters()
{
    constexpr c6::DamageParameters defaults;
    check(!defaults.attacker_strength_q8 && !defaults.defender_strength_q8 &&
          !defaults.defender_max_hp && !defaults.outer_damage && !defaults.outer_max_hp &&
          defaults.defense_hash == 0xffffffffu && defaults.power_scaling_q8 == 256 &&
          !defaults.min_damage && !defaults.base_damage && !defaults.power_dampener &&
          !defaults.max_extra_damage && !defaults.average_damage && !defaults.bypass_outer_defenses,
          "damage constructor defaults");
    auto p = ordinary;
    c6::Random gameplay;
    gameplay.Initialize(115);
    p.average_damage = true;
    check(c6::CalculateDamage(p, &gameplay) == 30 && gameplay.seed == 115 && !gameplay.calls,
          "average flag leaves bound stream alone");
    p.average_damage = false;
    p.bypass_outer_defenses = true;
    (void)c6::CalculateDamage(p, &gameplay);
    check(gameplay.calls == 1, "bypass flag independent of average mode");
}

void check_random()
{
    c6::Random actual;
    actual.seed = 115;
    actual.calls = 42;
    auto expected = actual;
    const auto extra = expected.Get(12);
    check(c6::CalculateDamage(ordinary, &actual) == ordinary.base_damage + extra, "randomized extra damage");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "ordinary damage advances the RNG once");

    auto input = ordinary;
    input.attacker_strength_q8 = 0;
    expected.Get(12);
    check(c6::CalculateDamage(input, &actual) == input.min_damage, "zero attacker strength returns the minimum");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "zero attacker strength still draws once");

    input.defender_strength_q8 = 0;
    expected.Get(12);
    check(c6::CalculateDamage(input, &actual) == input.defender_max_hp, "zero defender strength wins over zero attacker");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "zero defender strength still draws once");
}

std::string command(std::string_view line)
{
    std::istringstream input{std::string(line)};
    std::ostringstream output;
    c6::combat_command(input, output);
    return output.str();
}

void expect_invalid(std::string_view line)
{
    try {
        command(line);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("accepted malformed command: " + std::string(line));
}

void check_read_combat_inputs()
{
    std::istringstream input("128 -64 90 24 50 4294967295 32 2 18 -20 99 1 115 42");
    const auto parameters = c6::read_combat_inputs(input);
    check(parameters.attacker_strength_q8 == 128, "read attacker strength");
    check(parameters.defender_strength_q8 == -64, "read defender strength");
    check(parameters.defender_max_hp == 90, "read defender max HP");
    check(parameters.outer_damage == 24, "read outer damage");
    check(parameters.outer_max_hp == 50, "read outer max HP");
    check(parameters.defense_hash == std::numeric_limits<std::uint32_t>::max(), "read defense hash");
    check(parameters.power_scaling_q8 == 32, "read power scaling");
    check(parameters.min_damage == 2, "read minimum damage");
    check(parameters.base_damage == 18, "read base damage");
    check(parameters.power_dampener == -20, "read power dampener");
    check(parameters.max_extra_damage == 99, "read maximum extra damage");
    check(parameters.bypass_outer_defenses, "read outer defense bypass");

    std::uint32_t seed = 0;
    std::uint32_t calls = 0;
    check(static_cast<bool>(input >> seed >> calls) && seed == 115 && calls == 42, "leave random arguments available");
}

void check_command()
{
    const std::string valid = "256 256 100 0 0 4294967295 256 1 24 -2147483648 2147483647 +0";
    check(command(valid) == "30\n", "command average mode and ignored arguments");

    c6::Random expected;
    expected.seed = 115;
    expected.calls = std::numeric_limits<std::uint32_t>::max();
    const auto damage = 24 + expected.Get(12);
    std::ostringstream output;
    output << damage << ' ' << expected.seed << ' ' << expected.calls << '\n';
    check(command(valid + " 115 4294967295  ") == output.str(), "command random mode and unsigned RNG state");

    expect_invalid("256 256 100 0 0 0 256 1 24 0 0");
    expect_invalid("256 256 100 0 0 0 256 1 24 0 0 2");
    expect_invalid("256 256 100 0 0 -1 256 1 24 0 0 0");
    expect_invalid("2147483648 256 100 0 0 0 256 1 24 0 0 0");
    expect_invalid("256 256 100 0 0 0x1 256 1 24 0 0 0");
    expect_invalid(valid + " 0");
    expect_invalid(valid + " 4294967296 0");
    expect_invalid(valid + " 0 1 extra");
}

} // namespace

int main()
{
    try {
        check_base_strength();
        check_wounds();
        check_melee_bonuses();
        check_unit_damage();
        check_melee_damage();
        check_apply_damage();
        check_healing_modifiers();
        check_healing_gates();
        check_healing_rates();
        check_formula();
        check_defenses();
        check_damage_parameters();
        check_random();
        check_read_combat_inputs();
        check_command();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
