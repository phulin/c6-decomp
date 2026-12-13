#include "c6/combat.hpp"
#include "c6/diplomacy.hpp"
#include "c6/combat_strength.hpp"
#include "c6/starting_grants.hpp"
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

void check_landing()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    unit.embarked = true;
    MeleeContext context{};
    context.coastal_land = true;
    unit.domain = 1;
    check(GetAmphibiousAttackPenalty(unit, context) == 0, "air units ignore landing penalty");
    unit.domain = 2;
    context.has_defender_plot = false;
    check(GetAmphibiousAttackPenalty(unit, context) == 0, "missing defender plot");
    context.has_defender_plot = true;
    context.type = CombatType::ranged;
    check(GetAmphibiousAttackPenalty(unit, context) == 0, "landing penalty is melee only");
    context.type = CombatType::melee;
    unit.can_fight_embarked = true;
    check(GetAmphibiousAttackPenalty(unit, context) == 0, "fights while embarked");
}

void check_terrain()
{
    using namespace c6::combat;
    MeleeContext context{};
    context.plot_defense = -3;
    context.improvement_defense = 4;
    context.river_crossing = true;
    context.religious_terrain = -6;
    context.type = CombatType::religious;
    check(GetTerrainBonus({}, context) == -1536, "signed religious terrain replaces physical bonuses");
    context.has_target_plot = false;
    check(GetTerrainBonus({}, context) == 0, "missing target before religious terrain");
    context.type = static_cast<CombatType>(0x61c414a2); // COMBAT_ICBM
    context.has_target_plot = true;
    check(GetTerrainBonus({}, context) == 256, "ICBM uses physical terrain without the river");
    context.has_target_plot = false;
    context.type = CombatType::bombard;
    check(GetTerrainBonus({}, context) == 0, "missing target before physical terrain");
    context.has_target_plot = true;
    check(GetTerrainBonus({}, context) == 256, "no river in bombard combat");
    context.type = CombatType::melee;
    context.has_attacker_plot = false;
    check(GetTerrainBonus({}, context) == 256, "no crossing from absent plot");
}

void check_live_support()
{
    using namespace c6::combat;
    c6::Map map{4, 3, true, false};
    c6::initialization::UnitContainer occupants;
    c6::research::GameTechs techs;
    c6::civics::GameCulture culture;
    c6::policies::Rules policies;
    c6::initialization::GrantPlayer owner{c6::Treasury{1}, c6::religion::PlayerReligion{1},
        c6::research::PlayerTechs{techs}, c6::civics::PlayerCulture{culture},
        c6::policies::PlayerPolicies{policies}, c6::research::ResearchEffects{}};
    const c6::PlotCoord center{0, 0}, across_seam{3, 0};
    CombatMap world{map, occupants, [&](int id) { return id == 1 ? &owner : nullptr; },
                    {1, 0}, center, {2, 2}};
    MeleeContext context{};
    context.world = &world;
    MeleeUnit unit{.owner = 1, .id = 4, .combat_adjacency = true};
    for (auto id : {4u, 5u, 6u, 7u}) {
        owner.units.emplace(id, c6::initialization::StartingUnit{1, 0, id});
        auto& mover = owner.movement.units[id];
        mover.ranged_combat = 13;
        mover.domain = id == 6 ? 1 : 2;
        mover.embarked = id == 7;
        occupants.AddUnit({1, id}, across_seam, 8, map);
    }
    // Repeated slot through a stale serial on a separate layer still counts.
    occupants.AddUnit({1, 0x10005}, across_seam, 11, map);
    occupants.AddUnit({1, 8}, across_seam, 11, map);
    occupants.AddUnit({-1, 5}, across_seam, 11, map);
    occupants.AddUnit({1, UINT32_MAX}, across_seam, 11, map);
    occupants.AddUnit({9, 5}, across_seam, 11, map);
    check(GetSupportBonus(unit, context) == 8 * 256, "all layers, stale serial, air and embarked");
    owner.units.at(6).health.anti_air_combat = 4;
    owner.units.at(6).health.damage = 50;
    owner.movement.units.at(6).activity = c6::skip_turn::intercept;
    check(!GetAirSupportBonus(unit, context), "interception uses the target neighborhood");
    occupants.AddUnit({1, 6}, {2, 1}, 9, map);
    check(GetAirSupportBonus(unit, context) == 640 && GetAntiAirSupportBonus(unit, context) == 640,
          "separate target, live activity and roster health");
    owner.units.at(5).levied = true;
    unit.per_adjacent_levy = 1;
    check(GetAdjacentLevyBonus(unit, context, false) == 512 &&
          GetAdjacentLevyBonus(unit, context, true) == 0, "live levy around defender only");
    context.type = CombatType::bombard;
    check(GetSupportBonus(unit, context) == 0, "no physical support outside melee");
    check(GetFlankingBonus(unit, context) == 0, "no flanking outside melee");
    context.type = CombatType::melee;
    check(GetFlankingBonus(unit, context) == 4 * 256, "flankers exclude air and embarked");
    owner.movement.units.at(5).ranged_combat = 0;
    check(GetFlankingBonus(unit, context) == 0, "live combat eligibility");
    owner.movement.units.at(5).combat = 10;
    unit.domain = 1;
    check(GetFlankingBonus(unit, context) == 0, "no air attacker flanking");
    unit.domain = 2;
    context.has_defender_plot = false;
    check(GetFlankingBonus(unit, context) == 0, "missing target excludes flanking");
}

void check_flanking_promotion()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    unit.ChangeFlankingBonusModifier(i32_min);
    unit.ChangeFlankingBonusModifier(-1);
    check(unit.flanking_percent == i32_max, "Flanking percentage wraps");
    unit.flanking_percent = 0;
    AdjustUnitFlankingBonusModifier effect;
    check(effect.Initialize(-257) && effect.amount == -2, "Flanking signed Percent");
    check(effect.Apply(unit) && unit.flanking_percent == -2, "Flanking promotion applies");
    check(effect.Remove(unit) && unit.flanking_percent == -2, "Flanking nonzero removal adds zero");
    check(effect.Initialize({}) && effect.Remove(unit) && unit.flanking_percent == -1,
          "Flanking absent amount defaults to zero, removal adds one");
}

void check_support_promotion()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    unit.ChangeSupportBonusModifier(i32_min);
    unit.ChangeSupportBonusModifier(-1);
    check(unit.support_percent == i32_max, "Support percentage wraps");
    unit.support_percent = 0;
    AdjustUnitSupportBonusModifier effect;
    check(effect.Initialize(-257) && effect.amount == -2, "Support signed Percent");
    check(effect.Apply(unit) && unit.support_percent == -2, "Support promotion applies");
    check(effect.Remove(unit) && unit.support_percent == -2, "Support nonzero removal adds zero");
    check(effect.Initialize({}) && effect.Remove(unit) && unit.support_percent == -1,
          "Support absent amount defaults to zero, removal adds one");
}

void check_proposal()
{
    using namespace c6::combat;
    MeleeUnit attacker{.owner = 3}, defender{.owner = 5};
    c6::Map::Plot plot{4, {1, 1}};
    StrengthProposal p{attacker, defender, &plot, CombatType::air};
    check(p.attacker == &attacker && p.defender == &defender && p.plot == &plot &&
          p.type == CombatType::air && !p.attacking_district_owner && !p.attack && !p.defense,
          "proposal starts with participants and zero adjustments");
    p.AdjustPlayerStrengthModifier(3, i32_max);
    p.AdjustPlayerStrengthModifier(3, 1);
    p.AdjustPlayerStrengthModifier(5, 3);
    p.AdjustPlayerStrengthModifier(4, -4);
    check(p.attack == i32_min && p.defense == -1, "all non-attacking players adjust defense");
}

void check_proposal_lifetime()
{
    using namespace c6::combat;
    MeleeUnit unit{};
    StrengthProposal input{unit, unit, nullptr, CombatType::melee};
    CombatProposals proposals;
    std::string events;
    proposals.proposed = [&](auto id, StrengthProposal& p) {
        check(proposals.GetCombatInfo(id) == &p, "insert before dispatch");
        events += 'P';
        if (id == 1) {
            check(proposals.ProposeCombat(input) == 2, "nested proposal");
            p.AdjustPlayerStrengthModifier(0, 7);
        }
    };
    proposals.destroyed = [&](auto id, StrengthProposal& p) {
        check(!proposals.GetCombatInfo(id) && p.attack == (id == 1 ? 7 : 0),
              "unlinked but alive during destruction");
        events += 'D';
    };
    check(proposals.ProposeCombat(input) == 1 && proposals.GetCombatInfo(1)->attack == 7 &&
          !input.attack, "proposal owns a copy");
    proposals.ForgetCombat(1);
    proposals.ForgetCombat(1);
    check(events == "PPD" && proposals.GetCombatInfo(2), "missing id is a no-op");
    proposals.ForgetCombat(2);
    check(events == "PPDD" && !proposals.GetCombatInfo(2), "remaining object removed");
}

void check_air_support()
{
    using namespace c6::combat;
    MeleeUnit defender{.owner = 2, .id = 3};
    MeleeContext context{};
    context.adjacent_to_defender = {
        {2, 3, true, true, false, true}, {4, 6, true, true, false, true},
        {2, 7, false, true, false, true}, {2, 8, true, true, false, false},
        {2, 9, true, false, false, true}, {2, 10, true, true, false, true, 10},
        {2, 11, true, true, false, true, 50},
    };
    check(GetAirSupportBonus(defender, context) == (231 + 128) * 5, "other owned interceptors by health");
    context.has_target_plot = false;
    check(GetAirSupportBonus(defender, context) == 0, "missing air target");
}

void check_anti_air_support()
{
    using namespace c6::combat;
    MeleeUnit defender{.owner = 2, .id = 3};
    MeleeContext context{};
    context.adjacent_to_defender = {
        {2, 3, true, false, false, false, 0, 5}, {1, 3, false, false, false, false, 0, 5},
        {2, 4, true, true, false, true, 0, -4}, {2, 5, false, false, true, false, 25, 1},
        {2, 6, true, false, false, false, 110, 2},
    };
    check(GetAntiAirSupportBonus(defender, context) == (192 - 25) * 5,
          "anti-air checks strength only, no health clamp");
    context.has_target_plot = false;
    check(GetAntiAirSupportBonus(defender, context) == 0, "missing anti-air target");
}

void check_anti_air_city()
{
    using namespace c6::combat;
    MeleeUnit defender{.owner = 2};
    MeleeContext context{};
    context.target_city_owner = 2;
    context.city_anti_air = -4;
    check(GetAntiAirDefenseBonus(defender, context) == 0, "requires positive anti-air");
    defender.anti_air_combat = 1;
    check(GetAntiAirDefenseBonus(defender, context) == -1024, "signed city modifier");
    context.target_city_owner = 1;
    check(GetAntiAirDefenseBonus(defender, context) == 0, "foreign city");
    context.target_city_owner.reset();
    check(GetAntiAirDefenseBonus(defender, context) == 0, "no owning city");
}

void check_levy()
{
    using namespace c6::combat;
    MeleeUnit unit{.owner = 2, .id = 3};
    unit.per_adjacent_levy = -2;
    MeleeContext context{};
    context.adjacent_to_attacker = {
        {.owner = 2, .id = 3, .combat = true, .air = false, .embarked = false, .levied = true},
        {.owner = 2, .id = 4, .combat = false, .air = false, .embarked = false, .levied = true},
        {.owner = 2, .id = 5, .combat = true, .air = false, .embarked = false, .levied = false},
        {.owner = 1, .id = 6, .combat = true, .air = false, .embarked = false, .levied = true},
        {.owner = 2, .id = 7, .combat = true, .air = true, .embarked = true, .levied = true},
    };
    check(GetAdjacentLevyBonus(unit, context, true) == -512 &&
          GetAdjacentLevyBonus(unit, context, false) == 0, "levies counted around own plot");
}

void check_allies()
{
    using namespace c6::combat;
    MeleeUnit unit{.owner = -1};
    unit.alliances = 2;
    unit.per_ally = -4;
    check(GetNumberAlliesCombatBonus(unit) == 0, "no player");
    unit.owner = 2;
    check(GetNumberAlliesCombatBonus(unit) == -2048, "signed alliance bonus");
    unit.alliances = -1;
    check(GetNumberAlliesCombatBonus(unit) == 0, "nonpositive alliance count");
}

void check_attack_types()
{
    using namespace c6::combat;
    MeleeUnit a{.owner = 1}, d{.owner = 2};
    MeleeContext context{};
    context.type = CombatType::bombard;
    check(!GetAttackStrengthModifier(&a, nullptr, context) &&
          !GetAttackStrengthModifier(nullptr, &d, context) &&
          GetAttackStrengthModifier(&a, &d, context) == -17 * 256, "nullable attack lookup");
    check(GetAttackStrengthModifier(a, d, context) == -17 * 256, "bombard against land");
    d.naval_domain = true;
    check(GetAttackStrengthModifier(a, d, context) == 0, "bombard against sea");
    context.type = CombatType::ranged;
    check(GetAttackStrengthModifier(a, d, context) == -17 * 256, "land ranged against sea");
    a.domain = 3;
    check(GetAttackStrengthModifier(a, d, context) == 0, "non-land ranged against sea");
    context.type = CombatType::religious;
    a.embarked = context.coastal_land = true;
    a.alliances = 2;
    a.per_ally = 1;
    CombatProposals proposals;
    context.proposals = &proposals;
    StrengthProposal p{a, d, nullptr, context.type};
    p.attack = -3;
    p.defense = 7;
    context.proposal_id = proposals.ProposeCombat(p);
    std::vector<Bonus> calls;
    context.bonus = [&](Bonus kind, const auto& unit, const auto& opponent, CombatType type, bool attacking) {
        check(&unit == &a && &opponent == &d && type == CombatType::religious && attacking,
              "attack bonus arguments");
        calls.push_back(kind);
        return 1;
    };
    check(GetAttackStrengthModifier(a, d, context) == -246, "fractional effects and attack proposal");
    check(calls == std::vector{Bonus::territory, Bonus::religious_flanking, Bonus::holy_cities,
          Bonus::neighbor, Bonus::military_policies, Bonus::diplomatic, Bonus::espionage,
          Bonus::city, Bonus::friendly_city, Bonus::player_religion}, "attack callee order");
    proposals.ForgetCombat(context.proposal_id);
    check(GetAttackStrengthModifier(a, d, context) == 522, "forgotten proposal contributes zero");
    calls.clear();
    d.delayed_death = true;
    check(!GetAttackStrengthModifier(a, d, context) && calls.empty(), "reject before bonus calls");
}

void check_defense_types()
{
    using namespace c6::combat;
    MeleeUnit a{.owner = 1, .barbarian = true}, d{.owner = 2, .id = 3};
    d.versus_barbarian = 2;
    d.fortify_turns = 1;
    d.anti_air_combat = 4;
    d.domain = a.domain = 1;
    MeleeContext context{};
    context.type = CombatType::air;
    context.target_city_owner = 2;
    context.city_anti_air = 6;
    context.plot_defense = 8;
    context.adjacent_to_defender = {{2, 1, true, true, false, true, 25, 0},
                                    {2, 2, false, false, false, false, 50, 7}};
    CombatProposals proposals;
    context.proposals = &proposals;
    StrengthProposal p{a, d, nullptr, context.type};
    p.attack = -4;
    p.defense = 1;
    context.proposal_id = proposals.ProposeCombat(p);
    std::vector<Bonus> calls;
    context.bonus = [&](Bonus kind, const auto& unit, const auto& opponent, CombatType, bool attacking) {
        check(&unit == &d && &opponent == &a && !attacking, "defense bonus arguments");
        calls.push_back(kind);
        return -1;
    };
    check(GetDefenseStrengthModifier(d, a, context) == 3 * 256 + 960 && calls.empty(),
          "air support precedes anti-air, keeps opponent and proposal");
    d.domain = 2;
    check(GetDefenseStrengthModifier(d, a, context) == 9 * 256 + 640 && calls.empty(),
          "anti-air support and owning city replace ordinary defense");
    d.anti_air_combat = 0;
    check(GetDefenseStrengthModifier(d, a, context) == 14 * 256 - 9, "ordinary defender against air");
    calls.clear();
    context.type = CombatType::religious;
    context.religious_terrain = 5;
    check(GetDefenseStrengthModifier(d, a, context) == 11 * 256 - 10, "religious defense and support");
    check(calls == std::vector{Bonus::territory, Bonus::religious_support, Bonus::holy_cities,
          Bonus::neighbor, Bonus::military_policies, Bonus::diplomatic, Bonus::espionage,
          Bonus::city, Bonus::friendly_city, Bonus::player_religion}, "defense callee order");
    calls.clear();
    d.embarked = true;
    check(!GetDefenseStrengthModifier(d, a, context) && calls.empty(), "embarked before proposal");
    context.pass_results_to_modifiers = false;
    d.formation_class = FormationClass::support;
    check(!GetDefenseStrengthModifier(d, a, context) && calls.empty(), "support gate before proposal");
}

void check_melee_proposals()
{
    using namespace c6::combat;
    MeleeUnit a{.owner = 0, .combat = 20}, d{.owner = 1, .combat = 20};
    d.max_damage = 160;
    d.damage = 90;
    c6::Random random;
    random.Initialize(123456);
    CombatProposals proposals;
    c6::Map map{4, 3, false, false};
    c6::initialization::UnitContainer occupants;
    CombatMap world{map, occupants, {}, {0, 0}, {1, 0}, {1, 0}};
    MeleeContext context{};
    context.world = &world;
    context.type = CombatType::ranged;
    context.proposals = &proposals;
    context.other_attack_q8 = 128;
    std::string events;
    proposals.proposed = [&](auto, StrengthProposal& p) {
        check(!random.calls && p.type == CombatType::melee && p.plot == map.GetPlot(1, 0),
              "melee proposal before rolls at combat location");
        p.AdjustPlayerStrengthModifier(0, 3);
        p.AdjustPlayerStrengthModifier(1, 2);
        events += 'P';
    };
    proposals.destroyed = [&](auto, StrengthProposal&) {
        check(random.calls == 2, "forget follows both damage rolls");
        events += 'F';
    };
    context.experience = [&](bool attacking, bool kill) {
        check(!proposals.GetCombatInfo(1) && kill == (d.formation_class != FormationClass::civilian),
              "both awards use defender damage against global cap");
        events += attacking ? 'A' : 'D';
        return attacking ? 5 : 3;
    };
    context.defender_count = [&] { events += 'C'; return 2; };
    auto result = GenerateMeleeDamage(a, d, context, &random);
    check(events == "PFDAC" && result.attacker.strength.modifier_q8 == 4 * 256 &&
          result.defender.strength.modifier_q8 == -7 * 256 && result.defender.final_damage_to < 160,
          "proposal read by both sides, rounded storage, ordered callbacks");
    check(!result.advances && result.retaliates && result.attacker_max == 100 &&
          result.defender_max == 160 && result.attacker_xp == 5 && result.defender_xp == 3,
          "melee result fields");
    d.formation_class = FormationClass::civilian;
    events.clear();
    context.defender_count = [&] { events += 'C'; return 1; };
    result = GenerateMeleeDamage(a, d, context, &random);
    check(events == "DAC" && random.calls == 2 && result.advances && result.retaliates &&
          !result.defender.final_damage_to, "civilian skips proposals and rolls, keeps result tail");
}

void check_proposal_effects()
{
    using namespace c6::combat;
    MeleeUnit attacker{.owner = 1}, defender{.owner = 2};
    StrengthProposal p{attacker, defender, nullptr, CombatType::melee};
    check(!p.CanCaptureCombatUnits() && p.GetCaptureUnitType() == -1 &&
          p.GetPostCombatYields(1).empty() && p.GetPostCombatYields(2).empty(), "empty capture and yields");
    p.SetCaptureUnitType(5);
    p.SetCaptureCombatUnits(true);
    check(p.CanCaptureCombatUnits() && p.GetCaptureUnitType() == 5, "independent capture fields");
    const PostCombatYield row{3, -4, 5, 6};
    check(row.yield == 3 && row.percent_defeated_strength == -4 && row.earlier_era_only == 5 &&
          row.religious == 6, "post-combat row retains integer fields");
    p.AddPostCombatYield(1, 5, -3, true, false);
    p.AddPostCombatYield(1, 5, 6, false, true);
    p.AddPostCombatYield(-1, 8, 1, true, true);
    const auto& attack = p.GetPostCombatYields(1);
    const auto& defense = p.GetPostCombatYields(2);
    check(attack.size() == 2 && attack[0].percent_defeated_strength == -3 && attack[0].earlier_era_only &&
          attack[1].religious && defense.size() == 1 && defense[0].yield == 8,
          "append in order and route all non-attacking players to defense");
}

void check_round()
{
    using namespace c6::combat;
    check(Strength{0, 128}.RoundedModifier() == 1 && Strength{0, -128}.RoundedModifier() == 0 &&
          Strength{0, -129}.RoundedModifier() == -1 && Strength{0, i32_max}.RoundedModifier() == 8388608,
          "Q8 ties round upward after the arithmetic shift");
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
    check(unit.religious_healing == HealthReligionModifiers{3, -8, 8}, "religious modifiers stored separately");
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
    expect(Territory::friendly, 24, "friendly garrison");
    unit.religious_strength = 1;
    unit.religious_healing = {1, 2, 3};
    context.district_religious_rate = 9;
    context.improvement_religious_rate = 12;
    expect(Territory::friendly, 15, "higher improvement replaces district plus religious territory");
    context.improvement_pillaged = true;
    expect(Territory::friendly, 12, "pillaged improvement");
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

void check_strength_rules()
{
    using namespace c6::combat;
    c6::components::RuleManager manager;
    manager.Register("COMBAT", {});
    check(!StrengthRules::Get(manager), "no combat rules before creation");
    manager.Initialize();
    auto* instance = StrengthRules::Get(manager);
    check(instance && instance == manager.GetRules(c6::initialization::MakeHash("COMBAT")),
          "combat rule manager owns the live instance");
    auto& rules = *instance;
    rules.state = 55;
    rules.turn = 12;
    rules.Initialize();
    check(!rules.state && rules.turn == 12, "initialize resets only the rules word");
    c6::diplomacy::PlayerDiplomacy first, second;
    for (int source = 0; source <= 9; ++source)
        first.AddDiplomaticCombatModifier(source, 2, source, false);
    first.AddDiplomaticCombatModifier(2, 1, -3, true);
    first.AddDiplomaticCombatModifier(3, 1, 5, false);
    first.source_turn.fill(10);
    check(first.combat_modifiers.size() == 12 && first.combat_modifiers.back().amount == 5 &&
        first.GetCurrentDiplomaticCombatModifier(false, 12) == 29 &&
        first.GetCurrentDiplomaticCombatModifier(true, 11) == -3 &&
        first.GetCurrentDiplomaticCombatModifier(true, 12) == 0, "source filter and inclusive expiry");
    first.source_turn[1] = 0;
    first.source_turn[2] = 11;
    check(first.GetCurrentDiplomaticCombatModifier(false, 12) == 28, "zero event excluded");
    rules.players[1] = {&first, true};
    rules.players[2] = {&second, true};
    MeleeUnit a{.owner = 1}, d{.owner = 2};
    check(rules.GetDiplomaticCombatBonus(&a, CombatType::melee) == 28 * 256 &&
        rules.GetDiplomaticCombatBonus(&a, CombatType::religious) == -3 * 256 &&
        !rules.GetDiplomaticCombatBonus(nullptr, CombatType::melee), "diplomacy reason and unit gate");
    first.visibility[2] = 4;
    second.visibility[1] = 1;
    a.ChangeEachDiploVizCombatModifier(1);
    a.ChangeHigherDiploVizCombatModifier(3);
    check(rules.GetEspionageCombatBonus(&a, 2) == 13 * 256 &&
        !rules.GetEspionageCombatBonus(&a, -1) && !rules.GetEspionageCombatBonus(nullptr, 1),
        "visibility advantage and absolute term");
    first.visibility[2] = 1;
    second.visibility[1] = 3;
    check(rules.GetEspionageCombatBonus(&a, 2) == 256, "negative advantage ignored");
    rules.players[2].major = false;
    check(!rules.GetEspionageCombatBonus(&a, 2), "major opponent required");
    a.ChangeCombatBonusAgainstDistrict(5);
    check(GetGovernorAgainstDistrictCombatBonus(&a) == 5 * 256, "district attack bonus");
    a.religious_strength = 1;
    check(!GetGovernorAgainstDistrictCombatBonus(&a), "religious unit excluded");
    a.religious_strength = 0;
    a.ChangeCombatBonusAgainstDistrict(-7);
    check(!GetGovernorAgainstDistrictCombatBonus(&a), "nonpositive district bonus");
    CombatProposals proposals;
    MeleeContext context;
    context.rules = &rules;
    context.proposals = &proposals;
    c6::Map map{5, 5, false, false};
    const auto* target = map.GetPlot(1, 1);
    std::string order;
    proposals.proposed = [&](auto, auto& info) {
        check(info.plot == target && info.type == CombatType::melee, "standalone target");
        order += 'P';
        info.attack = 2;
        info.defense = -4;
    };
    proposals.destroyed = [&](auto, auto&) { order += 'F'; };
    check(GetAttackStrengthModifier(a, d, target, context) == 30 * 256 &&
        GetDefenseStrengthModifier(d, a, target, context) == -4 * 256 &&
        order == "PFPF" && proposals.GetCollection().empty(), "independent attack and defense proposals");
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
        check_landing();
        check_terrain();
        check_live_support();
        check_flanking_promotion();
        check_support_promotion();
        check_proposal();
        check_proposal_lifetime();
        check_air_support();
        check_anti_air_support();
        check_anti_air_city();
        check_levy();
        check_allies();
        check_attack_types();
        check_defense_types();
        check_melee_proposals();
        check_proposal_effects();
        check_round();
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
        check_strength_rules();
        check_command();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Rules::Combat::Instance
// XP2 test 0x2be25b0
void test_0x2be25b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be25b0";
}
// XP2 test 0x2bd88e0
void test_0x2bd88e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd88e0";
}
// XP2 test 0x2bd88b0
void test_0x2bd88b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd88b0";
}
// XP2 test 0x2bd88d0
void test_0x2bd88d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd88d0";
}
// XP2 test 0x2be25d0
void test_0x2be25d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be25d0";
}
// XP2 test 0x2bd8940
void test_0x2bd8940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd8940";
}
// XP2 test 0x2bd8950
void test_0x2bd8950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd8950";
}
// XP2 test 0x2bd8910
void test_0x2bd8910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd8910";
}
// XP2 test 0x2bd8920
void test_0x2bd8920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd8920";
}
// XP2 test 0x2bde1a0
void test_0x2bde1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bde1a0";
}
// XP2 test 0x2be0030
void test_0x2be0030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0030";
}
// XP2 test 0x2be0630
void test_0x2be0630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0630";
}
// XP2 test 0x2be05b0
void test_0x2be05b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be05b0";
}
// XP2 test 0x2be0900
void test_0x2be0900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0900";
}
// XP2 test 0x2be0cb0
void test_0x2be0cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0cb0";
}
// XP2 test 0x2be0dd0
void test_0x2be0dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0dd0";
}
// XP2 test 0x2be0d80
void test_0x2be0d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0d80";
}
// XP2 test 0x2be0e60
void test_0x2be0e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0e60";
}
// XP2 test 0x2be1310
void test_0x2be1310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be1310";
}
// XP2 test 0x2be15f0
void test_0x2be15f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be15f0";
}
// XP2 test 0x2be0e50
void test_0x2be0e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be0e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Combat::Shared::Instance
// XP2 test 0x26ac700
void test_0x26ac700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ac700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::HealthModifiers
// XP2 test 0x2c2ca00
void test_0x2c2ca00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2ca00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::HealthReligionModifiers
// XP2 test 0x2c2ca60
void test_0x2c2ca60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2ca60";
}
#endif // XP2 scaffold
