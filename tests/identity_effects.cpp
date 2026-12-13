#include "c6/identity_effects.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::identity;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    c6::Map map{44, 26, true, false};
    c6::City home{3, 0}, away{4, 0};
    CulturalIdentity a{home, 0, {20, 12}, 0}, b{away, 1, {25, 12}, 1};
    Player players[3]{{{}, 0}, {{}, 1}, {{}, 62}};
    Fixture() {
        players[0].met = {1};
        players[1].met = {0};
        players[2].major = false;
        players[2].free_cities = true;
    }
    const CulturalIdentity* cities[2]{&a, &b};
    Context w{.map = &map, .alive = players, .cities = cities};
};

void TestOrigin() {
    Fixture f;
    auto& p = f.players[0];
    AdjustPlayerCulturalIdentityPressureRadiusFromCapital radius;
    check(radius.Initialize(-257) && radius.Apply(p) && p.GetCapitalPressureRadius(f.w.rules) == 8 &&
          radius.Remove(p) && p.extra_capital_radius == 0, "signed whole capital radius");
    AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin trade;
    f.a.outgoing_destinations = {0, 1, 0};
    check(trade.Initialize(-129) && trade.Apply(p) && trade.Apply(p) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -516 && trade.Remove(p) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -258, "fractional trade stacks per route");
    check(trade.Initialize() && trade.amount_q8 == 0, "missing Amount overwrites previous value");
    AdjustPlayerLoyaltyMartialLawModifier law;
    f.a.occupied = true;
    f.a.districts = {{true, true}};
    check(law.Initialize(511) && law.Apply(p) && f.a.GetIdentityPerTurnFromMartialLaw(f.w) == 9 * 256 &&
          law.Remove(p) && !p.GetMartialLawModifier(), "garrison reads integer martial law modifier");
}

void TestRewards() {
    Player p;
    AdjustPlayerPostCombatLoyalty local, foreign;
    check(local.Initialize(511) && local.Apply(p) &&
          foreign.Initialize(-257, false, 769) && foreign.Apply(p) &&
          p.combat_local == 1 && p.combat_foreign == -2 && p.combat_golden == 3,
          "default local, independent foreign, shared golden bonus");
    check(local.Initialize(0, true, -1) && local.Apply(p) && p.combat_golden == 2 &&
          foreign.Remove(p) && p.combat_foreign == 0 && p.combat_golden == -1 &&
          local.Remove(p) && p.combat_golden == 0 && p.combat_local == 1,
          "golden amount also changes with zero base");
    AdjustPlayerPostPillageLoyalty pillage;
    check(pillage.Initialize(511) && pillage.Apply(p) && p.pillage_local == 1 &&
          pillage.Remove(p) && p.pillage_local == 0 && pillage.Initialize(-1, false) &&
          pillage.Apply(p) && p.pillage_foreign == -1 && pillage.Remove(p) &&
          p.pillage_foreign == 0 && p.combat_local == 1, "pillage local and foreign deltas");
}

void TestTransferFlags() {
    Fixture f;
    auto& p = f.players[1];
    AdjustPlayerSkipFreeCityStepModifier disable, enable;
    check(disable.Initialize() && disable.Apply(p) && p.skip_free_city == -1 &&
          f.a.GetPotentialTransferPlayer(f.w) == 62, "missing Skip subtracts one");
    check(enable.Initialize(true) && enable.Apply(p) && !p.GetSkipFreeCityStep() &&
          disable.Remove(p) && f.a.GetPotentialTransferPlayer(f.w) == 1 &&
          enable.Remove(p) && !p.GetSkipFreeCityStep(), "counter must be strictly positive");
    AdjustPlayerAlwaysLoyalCoastalHomeContinent coast;
    p.home_continent = f.b.continent = 3;
    f.b.coastal = true;
    check(coast.Initialize() && coast.Apply(p) && coast.Apply(p) && coast.Remove(p) &&
          f.b.IsAlwaysFullyLoyal(f.w), "coastal effects stack");
    f.b.continent = 4;
    check(!f.b.IsAlwaysFullyLoyal(f.w) && coast.Remove(p) && !p.IsAlwaysLoyalCoastalHomeContinent(),
          "continent restriction and final removal");
}

void TestCollections() {
    Fixture f;
    auto& p = f.players[1];
    f.b.great_works = 3;
    f.b.wonders = 2;
    AdjustIdentityPerTurnFromNearbyGreatWorks works;
    check(works.Initialize(37) && !works.Apply(p) && !p.foreign_work_q8 && !p.domestic_work_q8,
          "neither work destination enabled by default");
    check(works.Initialize(37, true, true) && !works.Apply(p) && p.domestic_work_q8 == 37 &&
          f.a.GetIdentityPerTurnFromNearbyGreatWorks(f.w, 1) == 111 &&
          !works.Remove(p) && !p.foreign_work_q8 && !p.domestic_work_q8,
          "work apply and inverse both mutate and return false");
    check(works.Initialize(-128, false, true) && !works.Apply(p) &&
          p.foreign_work_q8 == -128 && !p.domestic_work_q8, "foreign works only");
    AdjustIdentityPerTurnFromNearbyWonders wonders;
    check(wonders.Initialize(129, true) && !wonders.Apply(p) && !p.foreign_wonder_q8 &&
          p.domestic_wonder_q8 == 129 && !wonders.Remove(p) && !p.domestic_wonder_q8,
          "domestic wonders only");
    check(wonders.Initialize(129, true, true) && !wonders.Apply(p) &&
          f.a.GetIdentityPerTurnFromNearbyWonders(f.w, 1) == 258 &&
          f.a.CalculateLoyaltyPerTurn(f.w) == 1280 + 384 - 258 && !wonders.Remove(p) &&
          !p.domestic_wonder_q8 && !p.foreign_wonder_q8, "wonder and work rates remain independent");
    AdjustLoyaltyFromGreatWorksCitizenModifier citizens;
    check(citizens.Initialize(513) && citizens.Apply(f.b) &&
          f.b.GetIdentityPressureFromPopulation(f.w, f.b.location) == 10 * 256 &&
          citizens.Remove(f.b) && !f.b.citizens_per_work, "two additional citizens per work");
}

void TestCityModifiers() {
    Fixture f;
    auto& city = f.a;
    AdjustCityIdentityPerCitizen citizen;
    f.players[0].capital = &city;
    check(citizen.Initialize(129) && citizen.Apply(city) &&
          city.GetIdentityPerTurnPerCitizen(f.w) == 385 && citizen.Remove(city) &&
          !city.extra_citizen_q8, "fractional per citizen");
    AdjustCityIdentityPressure modifier;
    AdjustCityIdentityPressureFromAges age;
    check(modifier.Initialize(-1) && modifier.Apply(city) && age.Initialize(513) && age.Apply(city) &&
          city.GetIdentityPressureFromModifiers(1) == -256 && city.GetIdentityPressureFromAges(1) == 512 &&
          modifier.Remove(city) && age.Remove(city) && !city.pressure_modifier_q8 && !city.age_q8,
          "whole numbers converted back to Q8 before changing pressure");
    std::vector<Int> changes;
    f.w.event = [&](const auto& c, std::uint32_t id, auto trend) {
        check(id == 0x312df0f6 && trend == 0, "modifier event carries current trend");
        changes.push_back(c.per_turn_q8);
    };
    AdjustCityIdentityPerTurn rate;
    check(rate.SupportsRemove() && rate.Initialize(-257) && rate.Apply(city, f.w) &&
          rate.Remove(city, f.w) && changes == std::vector<Int>{-512, 0}, "event sees each signed change");
}

void TestLoyalty() {
    Fixture f;
    auto& city = f.a;
    city.loyalty_q8 = 50 * 256;
    ChangeCountAlwaysLoyalFlags(city, f.w, 0);
    check(city.trend == Trend::rising && city.turns == 10, "zero flag delta still updates forecast");
    AdjustCityAlwaysLoyal flag;
    check(flag.Initialize(true) && flag.Apply(city, f.w) && city.trend == Trend::steady &&
          city.turns == -1 && city.loyalty_q8 == 50 * 256 && flag.Remove(city, f.w) &&
          city.trend == Trend::rising, "flag changes trend immediately without refilling");
    city.trend = Trend::steady;
    check(flag.Initialize() && flag.Apply(city, f.w) && city.trend == Trend::rising &&
          flag.Remove(city, f.w) && !city.always_loyal, "false flag recomputes without changing count");
    GrantCityLoyalty grant;
    Int signals = 0;
    f.w.signal = [&](const auto&) { ++signals; };
    check(grant.Initialize(129) && !grant.Apply(city, f.w) && city.GetLoyalty() == 50 * 256 + 129 &&
          city.GetLastLoyaltyChnage() == 129 && !grant.SupportsRemove() && !grant.Remove(city) &&
          city.GetLoyalty() == 50 * 256 + 129 && signals == 1, "one-shot fractional loyalty grant");
    check(grant.Initialize() && !grant.Apply(city, f.w) && signals == 1, "zero grant leaves state alone");
    check(grant.Initialize(-51 * 256) && !grant.Apply(city, f.w) && signals == 2 &&
          city.GetLoyalty() == 0 && city.GetTransferPlayer() == 62, "negative grant queues transfer");
}
}  // namespace

int main() {
    try {
        TestOrigin();
        TestRewards();
        TestTransferFlags();
        TestCollections();
        TestCityModifiers();
        TestLoyalty();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAlwaysLoyal
// XP2 test 0x24359f0
void test_0x24359f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24359f0";
}
// XP2 test 0x2577cb0
void test_0x2577cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2577cb0";
}
// XP2 test 0x23a28e0
void test_0x23a28e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a28e0";
}
// XP2 test 0x23a28f0
void test_0x23a28f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a28f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerCitizen
// XP2 test 0x2435af0
void test_0x2435af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435af0";
}
// XP2 test 0x257a7e0
void test_0x257a7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257a7e0";
}
// XP2 test 0x23a2ff0
void test_0x23a2ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2ff0";
}
// XP2 test 0x23a3000
void test_0x23a3000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerTurn
// XP2 test 0x2435b10
void test_0x2435b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435b10";
}
// XP2 test 0x257ad50
void test_0x257ad50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257ad50";
}
// XP2 test 0x23a3120
void test_0x23a3120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3120";
}
// XP2 test 0x23a3130
void test_0x23a3130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressure
// XP2 test 0x2435b30
void test_0x2435b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435b30";
}
// XP2 test 0x257b2b0
void test_0x257b2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257b2b0";
}
// XP2 test 0x23a3250
void test_0x23a3250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3250";
}
// XP2 test 0x23a3260
void test_0x23a3260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressureFromAges
// XP2 test 0x2435b50
void test_0x2435b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435b50";
}
// XP2 test 0x257b810
void test_0x257b810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257b810";
}
// XP2 test 0x23a3370
void test_0x23a3370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3370";
}
// XP2 test 0x23a3380
void test_0x23a3380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks
// XP2 test 0x2437ac0
void test_0x2437ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437ac0";
}
// XP2 test 0x25f68c0
void test_0x25f68c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f68c0";
}
// XP2 test 0x23d16f0
void test_0x23d16f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d16f0";
}
// XP2 test 0x23d1700
void test_0x23d1700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders
// XP2 test 0x2437ae0
void test_0x2437ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437ae0";
}
// XP2 test 0x25f6e60
void test_0x25f6e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f6e60";
}
// XP2 test 0x23d18f0
void test_0x23d18f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d18f0";
}
// XP2 test 0x23d1900
void test_0x23d1900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier
// XP2 test 0x2437b40
void test_0x2437b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437b40";
}
// XP2 test 0x25f7e90
void test_0x25f7e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f7e90";
}
// XP2 test 0x23d1ce0
void test_0x23d1ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1ce0";
}
// XP2 test 0x23d1cf0
void test_0x23d1cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent
// XP2 test 0x2437c40
void test_0x2437c40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437c40";
}
// XP2 test 0x25fa970
void test_0x25fa970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25fa970";
}
// XP2 test 0x23d26b0
void test_0x23d26b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d26b0";
}
// XP2 test 0x23d26c0
void test_0x23d26c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d26c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital
// XP2 test 0x2435fb0
void test_0x2435fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435fb0";
}
// XP2 test 0x2586570
void test_0x2586570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2586570";
}
// XP2 test 0x23a5ba0
void test_0x23a5ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5ba0";
}
// XP2 test 0x23a5bb0
void test_0x23a5bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin
// XP2 test 0x24362b0
void test_0x24362b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24362b0";
}
// XP2 test 0x258e6a0
void test_0x258e6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258e6a0";
}
// XP2 test 0x23a77a0
void test_0x23a77a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a77a0";
}
// XP2 test 0x23a77b0
void test_0x23a77b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a77b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier
// XP2 test 0x24362f0
void test_0x24362f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24362f0";
}
// XP2 test 0x258f170
void test_0x258f170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258f170";
}
// XP2 test 0x23a79b0
void test_0x23a79b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a79b0";
}
// XP2 test 0x23a79c0
void test_0x23a79c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a79c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostCombatLoyalty
// XP2 test 0x2436310
void test_0x2436310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436310";
}
// XP2 test 0x258f6d0
void test_0x258f6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258f6d0";
}
// XP2 test 0x23a7a90
void test_0x23a7a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7a90";
}
// XP2 test 0x23a7aa0
void test_0x23a7aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostPillageLoyalty
// XP2 test 0x2436330
void test_0x2436330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436330";
}
// XP2 test 0x258fc30
void test_0x258fc30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258fc30";
}
// XP2 test 0x23a7d20
void test_0x23a7d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7d20";
}
// XP2 test 0x23a7d30
void test_0x23a7d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier
// XP2 test 0x2438040
void test_0x2438040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438040";
}
// XP2 test 0x26051a0
void test_0x26051a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26051a0";
}
// XP2 test 0x23d5030
void test_0x23d5030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5030";
}
// XP2 test 0x23d5040
void test_0x23d5040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityLoyalty
// XP2 test 0x2436d30
void test_0x2436d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436d30";
}
// XP2 test 0x25a0f40
void test_0x25a0f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a0f40";
}
// XP2 test 0x23ae0e0
void test_0x23ae0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ae0e0";
}
// XP2 test 0x23ae0f0
void test_0x23ae0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ae0f0";
}
#endif // XP2 scaffold
