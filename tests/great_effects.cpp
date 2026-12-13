#include "c6/great_effects.hpp"
#include "c6/found_city.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::great_people;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

void player_effects() {
    GreatPeople game;
    game.classes.resize(2);
    Player owner{.id = 1, .alive = true, .can_earn_great_people = true};
    GreatPeoplePoints p{game, &owner};
    game.past.timeline = {{0, 1}, {1, 0}, {1, 1}};

    AdjustPlayerYieldModifierPerEarnedGreatPerson earned;
    check(earned.Initialize() && !earned.yield && !earned.amount, "yield defaults to zero");
    check(earned.Initialize(4, 767) && earned.amount == 2 && earned.Apply(p) &&
          p.GetYieldModifierFromEarnedGreatPeople(4) == 1024 &&
          earned.Remove(p) && !p.GetYieldModifierPerEarnedGreatPerson(4), "whole percent per recipient");
    check(earned.Initialize(4, -1) && earned.Apply(p) && p.GetYieldModifierPerEarnedGreatPerson(4) == -256 &&
          earned.Remove(p) && !p.GetYieldModifierPerEarnedGreatPerson(4), "negative fraction floors");
    check(earned.Initialize(0, INT32_MIN) && earned.Apply(p) && earned.Remove(p) &&
          !p.GetYieldModifierPerEarnedGreatPerson(0), "wrapped Q8 inverse");

    AdjustGreatPersonPatronageDiscountPercent discount;
    check(discount.Initialize() && discount.yield == none && !discount.amount &&
          discount.Initialize(3, 125 * 256 + 4) && !discount.Apply(p) &&
          p.GetPatronageDiscountPercent(3) == 100 && !discount.Remove(p) &&
          !p.GetPatronageDiscountPercent(3), "false return despite clamped patronage changes");
    AdjustGreatPersonPointPercent percent;
    check(percent.Initialize() && percent.person_class == none && percent.Initialize(1, 25 * 256 + 255) &&
          !percent.Apply(p) && p.GetBonusPointsPerTurnPercent(1) == 25, "local bonus percent");
    AdjustGreatPersonPoints each;
    check(each.Initialize() && each.person_class == none && each.Initialize(1, 1279) &&
          !each.Apply(p) && p.GetBonusPointsPerTurn(1) == 1024 &&
          p.CalculatePointsPerTurn(1) == 1280, "apply whole points before the percentage");
    AdjustNoGreatPersonPoints block;
    check(block.Initialize() && block.Apply(p) && !p.IsGreatPersonClassNoPoints(none) &&
          block.Initialize(1) && block.Apply(p) && block.Apply(p) && block.Remove(p) &&
          !p.CalculatePointsPerTurn(1) && block.Remove(p) && p.CalculatePointsPerTurn(1) == 1280,
          "only remove one matching class exclusion");
    check(!percent.Remove(p) && !p.GetBonusPointsPerTurnPercent(1) &&
          !each.Remove(p) && !p.GetBonusPointsPerTurn(1), "false removal results");
    AdjustGreatPersonPointsRefundPercent refund;
    check(refund.Initialize(33 * 256 + 7) && !refund.Apply(p) && p.GetPointsRefundPercent() == 33 &&
          !refund.Remove(p) && !p.GetPointsRefundPercent(), "refund percent");
    Int reports = 0;
    game.report_points = [&](Int player) { check(player == 1, "free points owner"); ++reports; };
    AdjustPlayerFreeGreatPersonPoints free;
    check(free.Initialize(-1) && free.Apply(p) && p.GetPointsTotal(0) == -256 && p.GetPointsTotal(1) == -256 &&
          free.Remove(p) && !p.GetFreeGreatPersonPoints() && reports == 2, "free points apply to all classes");
    AdjustGreatPersonGuarantee guarantee;
    check(guarantee.Initialize() && guarantee.Apply(game, owner) && game.guarantees.empty() &&
          guarantee.Initialize(1, 4) && guarantee.Apply(game, owner) && !guarantee.SupportsRemove() &&
          !guarantee.Remove() && game.guarantees.size() == 1 && game.guarantees[0].player == 1 &&
          game.guarantees[0].person_class == 1 && game.guarantees[0].era == 4, "permanent class guarantee");
}

void cities() {
    test::ConstructionFixture f;
    auto& record = f.city;
    record.yields.emplace(record.city, record.citizens, record.queue, f.yields, record.plot_state);
    auto& yields = *record.yields;
    plot_yield::DistrictState state{1, true};
    DistrictWork work{state, f.p->index};
    work.person_points_q8.resize(2);
    District district{.type = none, .instance = &work};
    CityView view{.districts = {&district, 1}, .happiness = Happiness::Happy, .record = &record};
    GreatPeople game;
    game.classes.resize(2);
    game.district_rules = {{1, 1, 4}};
    Player owner{.id = 0, .alive = true, .can_earn_great_people = true, .cities = {&view, 1}};
    GreatPeoplePoints p{game, &owner};

    AdjustCityGreatPersonPointsModifier percent;
    check(percent.Initialize(25 * 256 + 8) && percent.Apply(view) && record.great_person_bonus_percent == 25 &&
          p.CalculatePointsPerTurn(1) == 5 * 256, "live district and city percent");
    AdjustCityHappinessGreatPerson mood;
    check(mood.Initialize(Happiness::Happy, 1, 767) && mood.Apply(yields) &&
          p.CalculatePointsPerTurn(1) == 7 * 256 && !p.CalculatePointsPerTurn(0) &&
          mood.Remove(yields) && p.CalculatePointsPerTurn(1) == 7 * 256,
          "happiness follows the city percentage and a positive removal does nothing");
    check(mood.Initialize(Happiness::Happy, 1, -1) && mood.Apply(yields) &&
          yields.happiness_modifiers.size() == 1 && mood.Remove(yields) && yields.happiness_modifiers.empty() &&
          percent.Remove(view) && !record.great_person_bonus_percent, "negative removal reaches the city list");

    AdjustDistrictGreatPersonPoints effect;
    check(effect.Initialize(1, 129, true) && effect.Apply(district) && work.person_points_q8[1] == 129 &&
          p.CalculatePointsPerTurn(1) == 1153 && effect.Remove(district) && !work.person_points_q8[1],
          "class-specific fractional change takes priority");
    check(effect.Initialize(none, 25 * 256, true) && effect.Apply(district) && work.person_multiplier == 25 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect.Remove(district) && !work.person_multiplier,
          "classless multiplier");
    check(effect.Initialize(none, 511) && effect.Apply(district) && work.person_adjuster == 1 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect.Remove(district) && work.person_adjuster == -1,
          "adjuster floors each signed Q8 change separately");
    state.pillaged = true;
    check(!p.CalculatePointsPerTurn(1), "live pillage stops earnings");
}
} // namespace

int main() {
    try {
        player_effects();
        cities();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatPersonPointsModifier
// XP2 test 0x2435ab0
void test_0x2435ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435ab0";
}
// XP2 test 0x2579cf0
void test_0x2579cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2579cf0";
}
// XP2 test 0x23a2e30
void test_0x23a2e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2e30";
}
// XP2 test 0x23a2e40
void test_0x23a2e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessGreatPerson
// XP2 test 0x24312e0
void test_0x24312e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24312e0";
}
// XP2 test 0x2473d10
void test_0x2473d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2473d10";
}
// XP2 test 0x2346cd0
void test_0x2346cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346cd0";
}
// XP2 test 0x2346ce0
void test_0x2346ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictGreatPersonPoints
// XP2 test 0x2435de0
void test_0x2435de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435de0";
}
// XP2 test 0x2581ed0
void test_0x2581ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2581ed0";
}
// XP2 test 0x23a4a10
void test_0x23a4a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4a10";
}
// XP2 test 0x23a4a20
void test_0x23a4a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonGuarantee
// XP2 test 0x2431de0
void test_0x2431de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431de0";
}
// XP2 test 0x248e040
void test_0x248e040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248e040";
}
// XP2 test 0x234cf70
void test_0x234cf70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234cf70";
}
// XP2 test 0x234cf80
void test_0x234cf80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent
// XP2 test 0x2431e00
void test_0x2431e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431e00";
}
// XP2 test 0x248e5a0
void test_0x248e5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248e5a0";
}
// XP2 test 0x234d0a0
void test_0x234d0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d0a0";
}
// XP2 test 0x234d0b0
void test_0x234d0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointPercent
// XP2 test 0x2431e20
void test_0x2431e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431e20";
}
// XP2 test 0x248eb00
void test_0x248eb00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248eb00";
}
// XP2 test 0x234d1c0
void test_0x234d1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d1c0";
}
// XP2 test 0x234d1d0
void test_0x234d1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPoints
// XP2 test 0x2431e40
void test_0x2431e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431e40";
}
// XP2 test 0x248f090
void test_0x248f090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248f090";
}
// XP2 test 0x234d2e0
void test_0x234d2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d2e0";
}
// XP2 test 0x234d2f0
void test_0x234d2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointsRefundPercent
// XP2 test 0x2431e60
void test_0x2431e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431e60";
}
// XP2 test 0x248f600
void test_0x248f600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248f600";
}
// XP2 test 0x234d460
void test_0x234d460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d460";
}
// XP2 test 0x234d470
void test_0x234d470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoGreatPersonPoints
// XP2 test 0x2437bc0
void test_0x2437bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437bc0";
}
// XP2 test 0x25f9410
void test_0x25f9410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f9410";
}
// XP2 test 0x23d2290
void test_0x23d2290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2290";
}
// XP2 test 0x23d22a0
void test_0x23d22a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d22a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints
// XP2 test 0x2432080
void test_0x2432080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432080";
}
// XP2 test 0x24951a0
void test_0x24951a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24951a0";
}
// XP2 test 0x234e770
void test_0x234e770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e770";
}
// XP2 test 0x234e780
void test_0x234e780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson
// XP2 test 0x2432740
void test_0x2432740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432740";
}
// XP2 test 0x24a60d0
void test_0x24a60d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a60d0";
}
// XP2 test 0x2352af0
void test_0x2352af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352af0";
}
// XP2 test 0x2352b00
void test_0x2352b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill
// XP2 test 0x2433080
void test_0x2433080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433080";
}
// XP2 test 0x24bb2b0
void test_0x24bb2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bb2b0";
}
// XP2 test 0x2357cf0
void test_0x2357cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357cf0";
}
// XP2 test 0x2357d00
void test_0x2357d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength
// XP2 test 0x24330a0
void test_0x24330a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24330a0";
}
// XP2 test 0x24bb810
void test_0x24bb810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bb810";
}
// XP2 test 0x2357e60
void test_0x2357e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357e60";
}
// XP2 test 0x2357e70
void test_0x2357e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPersonCharges
// XP2 test 0x24330c0
void test_0x24330c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24330c0";
}
// XP2 test 0x24bbd70
void test_0x24bbd70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bbd70";
}
// XP2 test 0x2357f80
void test_0x2357f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357f80";
}
// XP2 test 0x2357f90
void test_0x2357f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeGreatPersonClassInCity
// XP2 test 0x24344d0
void test_0x24344d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24344d0";
}
// XP2 test 0x24e6030
void test_0x24e6030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e6030";
}
// XP2 test 0x236ab40
void test_0x236ab40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ab40";
}
// XP2 test 0x236ab50
void test_0x236ab50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ab50";
}
#endif // XP2 scaffold
