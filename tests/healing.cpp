#include "c6/healing.hpp"

#include "c6/governors.hpp"
#include "c6/requirement_system.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::combat;
namespace req = c6::requirements;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Log final : HealthEffects {
    std::string calls;
    int requested = 0, actual = 0;
    void Kill(MeleeUnit&, bool, int) override { throw std::runtime_error("unexpected kill"); }
    void DamageChanged(const MeleeUnit&, int, int, int) override { calls += 'D'; }
    bool HealOperationAtFront(const MeleeUnit&) override { calls += 'Q'; return true; }
    void ClearOperations(MeleeUnit&) override { calls += 'C'; }
    void UnitHealed(const MeleeUnit&, int amount, int change) override {
        requested = amount;
        actual = change;
        calls += 'H';
    }
};

void counters() {
    MeleeUnit unit;
    auto& health = unit.healing;
    auto& faith = unit.religious_healing;
    check(&health == &unit.GetHealthModifiers() && &faith == &unit.GetHealthReligionModifiers(),
          "read access borrows the same modifier blocks");
    health = {INT32_MAX, 1, -1};
    health.ChangeUniversalHealing(1);
    check(health == HealingModifiers{INT32_MIN, 2, 0}, "all three ordinary additions");
    health.ChangeFriendlyTerritoryHeal(7);
    health.ChangeNeutralTerritoryHeal(-4);
    health.ChangeEnemyTerritoryHeal(-1);
    check(health.GetExtraFriendlyHeal() == 7 && health.GetExtraNeutralHeal() == -2 &&
          health.GetExtraEnemyHeal() == INT32_MAX, "ordinary counters and signed wrap");
    faith = {-1, INT32_MIN, 1};
    faith.ChangeUniversalHealingReligion(-1);
    check(faith == HealthReligionModifiers{-2, INT32_MAX, 0}, "all three religious additions");
    faith.ChangeFriendlyTerritoryHealReligion(5);
    faith.ChangeNeutralTerritoryHealReligion(1);
    faith.ChangeEnemyTerritoryHealReligion(-9);
    check(faith.GetExtraFriendlyHealReligion() == 5 && faith.GetExtraNeutralHealReligion() == INT32_MIN &&
          faith.GetExtraEnemyHealReligion() == -11 && health.friendly == 7, "religious counters independent");
}

void territory_effects() {
    MeleeUnit unit;
    AdjustUnitHealingModifiers ordinary;
    AdjustUnitHealingReligionModifiers faith;
    check(ordinary.Apply(nullptr) && ordinary.Remove(nullptr) && faith.Apply(nullptr) && faith.Remove(nullptr),
          "both effects accept missing subjects");
    for (auto type : {"ALL", "FRIENDLY", "NEUTRAL", "ENEMY"}) {
        check(ordinary.Initialize(3 * 256 + 255, type) && faith.Initialize(-257, type),
              "territory names accepted");
        check(ordinary.Apply(&unit) && faith.Apply(&unit), "effects applied");
        const std::string_view name = type;
        auto expected = [&](std::string_view territory, int amount) {
            return name == "ALL" || name == territory ? amount : 0;
        };
        check(unit.healing == HealingModifiers{expected("ENEMY", 3), expected("NEUTRAL", 3), expected("FRIENDLY", 3)}
              && unit.religious_healing == HealthReligionModifiers{expected("ENEMY", -2), expected("NEUTRAL", -2),
                                                                  expected("FRIENDLY", -2)},
              "integer amounts assigned to matching counters");
        check(ordinary.Remove(&unit) && faith.Remove(&unit) && unit.healing == HealingModifiers{} &&
              unit.religious_healing == HealthReligionModifiers{}, "remove reverses each counter");
    }
    check(!ordinary.Initialize({}, "enemy") && !faith.Initialize(9 * 256, "") &&
          ordinary.amount == 0 && faith.amount == 9 &&
          ordinary.territory == Territory::enemy && faith.territory == Territory::enemy,
          "amount stored before exact type validation");
}

void instant_and_action() {
    MeleeUnit unit;
    Log log;
    AdjustUnitHeal heal;
    check(heal.Initialize({}) && !heal.amount && heal.Initialize(5 * 256 + 1) && heal.amount == 5,
          "instant amount defaults and Q8");
    check(!heal.Apply(unit, log) && log.calls.empty(), "no SetDamage when already healthy");
    unit.damage = 4;
    check(!heal.Apply(unit, log) && unit.damage == 0 && log.calls == "DQC",
          "instant heal clears queue without UnitHealed, returns false");
    check(!heal.SupportsRemove() && !heal.Remove(unit) && unit.damage == 0, "instant heal is irreversible");
    unit.damage = 99;
    check(heal.Initialize(-1) && !heal.Apply(unit, log) && unit.damage == 100 && log.calls == "DQCD",
          "negative amount can damage without manager kill");
    heal.amount = INT32_MIN;
    check(!heal.Apply(unit, log) && !unit.damage && log.calls == "DQCDDQC", "wrapped subtraction before max");

    movement::Unit move{};
    GrantHealAfterAction grant;
    SetHealAfterAction(move, true);
    check(CanHealAfterAction(move) && !move.eligible_to_heal, "action permission is separate from eligibility");
    check(!grant.SupportsRemove() && grant.Remove(move) && !CanHealAfterAction(move) &&
          grant.Apply(move) && move.can_heal_after_action, "explicit remove clears even when unsupported");
}

void prohibitions() {
    PlayerHealing player;
    player.SetNoForeignHeal(false);
    player.SetNoNeutralHeal(true);
    check(!player.IsNoForeignHeal() && player.IsNoNeutralHeal(), "independent prohibitions");
    AdjustDisableHealing effect;
    check(effect.SupportsRemove() && effect.Initialize({}, {}) && effect.Apply(player) &&
          !player.IsNoNeutralHeal() && effect.Remove(player) && player.IsNoNeutralHeal(),
          "missing arguments enable neutral, removal stores the inverse");
    check(effect.Initialize(true, true) && effect.Apply(player) && player.IsNoForeignHeal() &&
          player.IsNoNeutralHeal(), "foreign leaves neutral alone");
    MeleeUnit unit{.damage = 15, .eligible_to_heal = true};
    HealingContext context;
    context.has_plot = true;
    context.player = &player;
    Log log;
    context.territory = Territory::enemy;
    HealUnit(&unit, context, log);
    context.territory = Territory::neutral;
    HealUnit(&unit, context, log);
    check(unit.damage == 15 && log.calls.empty(), "shared player vetoes both heals");
    check(effect.Remove(player) && !player.IsNoForeignHeal(), "remove foreign prohibition");
    context.territory = Territory::enemy;
    HealUnit(&unit, context, log);
    check(unit.damage == 10 && log.calls == "DH", "live change read by existing unit");
}

void city_healing() {
    test::ConstructionFixture f;
    identity::Player player{.id = 0};
    identity::Context identities{.map = &f.map};
    governors::Rules rules;
    rules.governors.resize(1);
    rules.promotions.resize(1);
    governors::Site sites[]{{f.city.key.id, f.city.identity}};
    governors::Governors manager{player, identities, rules, sites};
    const int rates[]{12, -1};
    HealingWorld world{f.yields, f.cities, {{0, &manager}}, {}, rates};
    HealingContext context;
    context.world = &world;
    context.has_plot = true;
    context.territory = Territory::friendly;
    MeleeUnit unit{.eligible_to_heal = true};
    auto expect = [&](int rate, const char* message) {
        Log log;
        unit.damage = 80;
        HealUnit(&unit, context, log);
        check(log.requested == rate && log.actual == rate && unit.damage == 80 - rate &&
              log.calls == (rate ? "DH" : ""), message);
    };
    const auto calls = f.gameplay.GetCallCount();
    check(!world.GetPurchasedByCity(context.location), "absent plot");
    expect(0, "missing live plot");
    context.location = f.p->location;
    check(world.GetPurchasedByCity(context.location) == &f.city, "purchasing city outside city center");
    context.has_plot = false;
    expect(0, "a stale location cannot heal a unit removed from the map");
    context.has_plot = true;
    expect(15, "no assigned governor");
    auto& governor = manager.instances[0];
    governor.SetAssignedCityID(f.city.key);
    governors::AdjustExtraHealGovernor bonus;
    check(bonus.Initialize({}) && !bonus.amount && bonus.Initialize(6 * 256 + 255) &&
          bonus.Apply(manager, governor) && governor.GetExtraHeal() == 6, "governor modifier applied");
    expect(15, "assigned governor still travelling");
    governor.established = true;
    expect(21, "established governor");
    plot_yield::DistrictState center{0, true};
    f.plot.district = &center;
    expect(26, "city garrison plus governor");
    governor.SetAssignedCityID({0, 43});
    expect(20, "governor reassigned");
    governor.SetAssignedCityID(f.city.key);
    f.plot.city_id = UINT32_MAX;
    check(!world.GetPurchasedByCity(context.location), "invalid city ID");
    expect(20, "owned plot without a purchasing city");
    f.plot.city_id = 44;
    check(!world.GetPurchasedByCity(context.location), "valid ID with vacant slot");
    f.plot.city_id = 0x10000 + 42;
    check(world.GetPurchasedByCity(context.location) == &f.city, "city manager looks up the low slot");
    expect(26, "governor uses the resolved city's full key");
    unit.owner = 1;
    expect(20, "friendly foreign city gets garrison only");
    unit.owner = 0;
    unit.embarked = true;
    context.territory = Territory::neutral;
    expect(6, "governor added after embarked base suppression");
    context.territory = Territory::none;
    expect(6, "unclassified land still checks governor");
    context.territory = Territory::friendly;
    governor.ChangeExtraHeal(-26);
    expect(0, "nonpositive sum suppresses reporting");
    governor.ChangeExtraHeal(26);

    AdjustCityReligiousHeal city;
    check(city.Initialize({}) && !city.amount && city.Initialize(4 * 256 + 3) &&
          city.Apply(f.city.faith) && f.city.faith.GetExtraReligiousHeal() == 4, "city religion adjustment");
    unit.religious_strength = 1;
    unit.religious_healing.friendly = 3;
    f.plot.improvement = 0;
    expect(19, "religious city and improvement exclude governor");
    f.plot.pillaged = true;
    expect(7, "live pillage");
    f.plot.pillaged = false;
    f.plot.improvement = 1;
    expect(7, "negative rate excluded");
    f.plot.improvement = 2;
    expect(7, "missing improvement definition");
    f.plot.improvement = 0;
    f.plot.city_id = 44;
    expect(15, "missing buyer removes only city religion");
    f.plot.city_id = 42;
    f.plot.owner = 1;
    expect(3, "foreign plot excludes both local bonuses");
    f.plot.owner = 0;
    unit.naval_domain = true;
    expect(20, "naval excludes governor and religion");
    check(city.Remove(f.city.faith) && !f.city.faith.GetExtraReligiousHeal() &&
          bonus.Remove(manager, governor) && !governor.GetExtraHeal(), "reversible live bonuses");
    rules.modifiers.push_back({0, bonus});
    governor.type = governor.owner = 0;
    governor.promotions = {1};
    governor.SetEstablished(manager, false);
    unit.religious_strength = 0;
    unit.naval_domain = false;
    governor.SetEstablished(manager, true);
    expect(26, "establishment attaches the promotion through the governor manager");
    manager.OnGovernorRemovedFromCity(governor, sites[0]);
    expect(20, "removal reverses the attached effect");
    f.city.faith.ChangeExtraReligiousHeal(INT32_MAX);
    f.city.faith.ChangeExtraReligiousHeal(1);
    governor.ChangeExtraHeal(INT32_MIN);
    governor.ChangeExtraHeal(-1);
    check(f.city.faith.GetExtraReligiousHeal() == INT32_MIN && governor.GetExtraHeal() == INT32_MAX,
          "city and governor counters wrap");
    check(f.gameplay.GetCallCount() == calls, "healing does not draw gameplay RNG");
}

void requirements_for_damage() {
    MeleeUnit attacker{.owner = 3, .damage = 90}, defender{.owner = 7};
    ProposedCombat combat{&attacker, 5, &defender};
    check(combat.PlayerIsAttacking(3) && combat.PlayerIsAttacking(5) && !combat.PlayerIsAttacking(7) &&
          !ProposedCombat{}.PlayerIsAttacking(-1), "unit first, then district owner");
    req::Parameters p{std::make_shared<req::Definition>(),
        std::make_shared<req::ModifierObject>(3), std::make_shared<req::ModifierObject>(1)};
    std::optional<int> minimum = 6 * 256 + 255;
    CombatQueries queries{
        [&](const auto& subject) { return subject ? &combat : nullptr; },
        [](const auto& context) -> std::optional<int> { if (context) return context->instance_id; return {}; },
        [&](const auto&) { return minimum; }};
    PlayerIsAttacking attacking(queries);
    check(attacking.GetTypeName() == "REQUIREMENT_PLAYER_IS_ATTACKING" &&
          attacking.Initialize(p) && attacking.GetState() == req::AlwaysMet, "attacking unit");
    auto absent = p;
    absent.context.reset();
    check(attacking.Initialize(absent) && !attacking.IsMet(), "absent player");
    absent = p;
    absent.subject.reset();
    check(attacking.Initialize(absent) && !attacking.IsMet(), "absent proposal");
    OpponentIsWounded wounded(queries);
    UnitDamageMinimum threshold(queries);
    check(wounded.OnInitialize(p) && wounded.Test() == req::NeverMet && threshold.OnInitialize(p) &&
          threshold.Test() == req::NeverMet, "only defender damage matters");
    defender.damage = 6;
    check(wounded.Test() == req::NeverMet && threshold.Test() == req::NeverMet, "constant snapshot");
    check(wounded.OnInitialize(p) && wounded.Test() == req::AlwaysMet && threshold.OnInitialize(p) &&
          threshold.Test() == req::AlwaysMet, "inclusive minimum after Q8 conversion");
    p.context = std::make_shared<req::ModifierObject>(7);
    check(wounded.OnInitialize(p) && wounded.Test() == req::NeverMet, "defending player excluded");
    p.context.reset();
    check(wounded.OnInitialize(p) && wounded.Test() == req::NeverMet && threshold.OnInitialize(p) &&
          threshold.Test() == req::AlwaysMet, "minimum does not require player context");
    p.subject.reset();
    check(!threshold.OnInitialize(p) && threshold.Test() == req::AlwaysMet &&
          wounded.OnInitialize(p) && wounded.Test() == req::NeverMet, "different absent-interface paths");
    p.subject = std::make_shared<req::ModifierObject>(1);
    p.context = std::make_shared<req::ModifierObject>(5);
    combat.attacker = nullptr;
    check(wounded.OnInitialize(p) && wounded.Test() == req::AlwaysMet, "district attacker");
    combat.defender = nullptr;
    check(threshold.OnInitialize(p) && threshold.Test() == req::NeverMet &&
          wounded.OnInitialize(p) && wounded.Test() == req::NeverMet, "non-unit target");
    modifiers::RequirementSystem system;
    check(OpponentIsWounded::GetTypeName() == "REQUIREMENT_OPPONENT_IS_WOUNDED" &&
          UnitDamageMinimum::GetTypeName() == "REQUIREMENT_UNIT_DAMAGE_MINIMUM" &&
          queries.Register(system, 1, OpponentIsWounded::GetTypeName()) &&
          queries.Register(system, 2, UnitDamageMinimum::GetTypeName()) &&
          !queries.Register(system, 3, "unknown"), "registered constant combat requirements");
    check(queries.Register(system, 4, PlayerIsAttacking::GetTypeName()), "registered attack condition");
    auto attack = system.leaf_types.at(4).create();
    check(attack->Initialize(p) && attack->IsMet() && !attack->IsActive(), "district attacker snapshot");
    p.context = std::make_shared<req::ModifierObject>(7);
    check(attack->Initialize(p) && !attack->IsMet(), "defender is not attacking");
    p.context = std::make_shared<req::ModifierObject>(5);
    combat.defender = &defender;
    minimum.reset();
    defender.damage = 0;
    const auto first = system.leaf_types.at(1).create(), second = system.leaf_types.at(2).create();
    check(first->Initialize(p) && !first->IsMet() && second->Initialize(p) && second->IsMet(),
          "default minimum zero, wounded strictly positive");
}

} // namespace

int main() {
    try {
        counters();
        territory_effects();
        instant_and_action();
        prohibitions();
        city_healing();
        requirements_for_damage();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousHeal
// XP2 test 0x2435c10
void test_0x2435c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435c10";
}
// XP2 test 0x257d850
void test_0x257d850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257d850";
}
// XP2 test 0x23a38c0
void test_0x23a38c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a38c0";
}
// XP2 test 0x23a38d0
void test_0x23a38d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a38d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableHealing
// XP2 test 0x2435d60
void test_0x2435d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435d60";
}
// XP2 test 0x2580910
void test_0x2580910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2580910";
}
// XP2 test 0x23a45e0
void test_0x23a45e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a45e0";
}
// XP2 test 0x23a45f0
void test_0x23a45f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a45f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHeal
// XP2 test 0x24330e0
void test_0x24330e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24330e0";
}
// XP2 test 0x24bc2d0
void test_0x24bc2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bc2d0";
}
// XP2 test 0x2358060
void test_0x2358060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358060";
}
// XP2 test 0x2358070
void test_0x2358070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingModifiers
// XP2 test 0x2433100
void test_0x2433100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433100";
}
// XP2 test 0x24bc830
void test_0x24bc830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bc830";
}
// XP2 test 0x2358160
void test_0x2358160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358160";
}
// XP2 test 0x2358170
void test_0x2358170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingReligionModifiers
// XP2 test 0x2433120
void test_0x2433120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433120";
}
// XP2 test 0x24bcd90
void test_0x24bcd90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bcd90";
}
// XP2 test 0x23583f0
void test_0x23583f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23583f0";
}
// XP2 test 0x2358400
void test_0x2358400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatHeal
// XP2 test 0x24334d0
void test_0x24334d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24334d0";
}
// XP2 test 0x24c5400
void test_0x24c5400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c5400";
}
// XP2 test 0x235a130
void test_0x235a130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a130";
}
// XP2 test 0x235a140
void test_0x235a140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantHealAfterAction
// XP2 test 0x2434630
void test_0x2434630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434630";
}
// XP2 test 0x24e8c50
void test_0x24e8c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e8c50";
}
// XP2 test 0x236b9a0
void test_0x236b9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236b9a0";
}
// XP2 test 0x236b9b0
void test_0x236b9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236b9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsWounded
// XP2 test 0x2435180
void test_0x2435180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435180";
}
// XP2 test 0x2514da0
void test_0x2514da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2514da0";
}
// XP2 test 0x237b8c0
void test_0x237b8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAttacking
// XP2 test 0x2435240
void test_0x2435240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435240";
}
// XP2 test 0x252c540
void test_0x252c540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252c540";
}
// XP2 test 0x2385e00
void test_0x2385e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDamageMinimum
// XP2 test 0x24355b0
void test_0x24355b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24355b0";
}
// XP2 test 0x2555ca0
void test_0x2555ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2555ca0";
}
// XP2 test 0x23961c0
void test_0x23961c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23961c0";
}
#endif // XP2 scaffold
