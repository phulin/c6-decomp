#include "effect_owner_fixture.hpp"

namespace {
void player_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    const auto* player = &f.game.players[0];
    auto primary = o.MakeObject(player);
    check(primary == player->GetModifierObject() && primary == o.MakeObject(player), "player cache");
    for (auto source : {ev::Source::civic, ev::Source::policy, ev::Source::government, ev::Source::technology})
        o.rules[{source, 9}] = {0x80000001, {}};
    auto civic = o.MakeCivic(player, 9);
    auto government = o.MakeGovernment(player, 9);
    auto policy = o.MakePolicy(player, 9);
    auto tech = o.MakeTechnology(player, 9);
    check(civic && government && policy && tech && civic != government && government != policy &&
          policy != tech && !o.MakeCivic(player, -1), "distinct subtypes and invalid lookup");
    auto& owner = dynamic_cast<ev::PlayerObject&>(*civic);
    check(owner.GetPlayer() == player && owner.GetPlayerId() == 0 && owner.subtype == 1 &&
          owner.hash == 0x80000001 && owner.GetTypeId().bytes[0] == 0x36 &&
          civic->GetPrimaryObject() == primary && o.MakeObject(player, 1, owner.hash) == civic,
          "player identity and primary object");
    f.processor.players[0].valid = false;
    check(!owner.GetPlayer() && !owner.GetPrimaryObject() &&
          !o.MakeObject(static_cast<const ev::Player*>(nullptr)), "invalid player");
}

void component_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    auto city = o.MakeObject(&f.city);
    auto& city_owner = dynamic_cast<ev::CityObject&>(*city);
    check(city_owner.GetCityComponentId() == f.city.GetComponentID() &&
          city_owner.GetCity() == &f.city && city_owner.GetPrimaryObject() == city &&
          city == f.city.GetModifierObject() && o.MakeObject(&f.city, 0, 0) == city &&
          !o.MakeObject(&f.city, 1, 3) && city_owner.GetTypeId().bytes[0] == 0x84, "city identity");
    o.rules[{ev::Source::building, 10}] = {333, {}};
    auto building = o.MakeBuilding(&f.district, 10);
    auto& district = dynamic_cast<ev::DistrictObject&>(*building);
    auto parent = o.MakeObject(&f.district);
    check(district.GetCityComponentId() == f.city.GetComponentID() &&
          district.GetCity() == &f.city && district.GetDistrict() == &f.district &&
          district.GetPrimaryObject() == parent && district.GetTypeId().bytes[0] == 0x11 &&
          o.MakeObject(&f.district, 1, 333) == building && parent != building, "district and building");
    auto unit = o.MakeObject(&f.unit);
    o.rules[{ev::Source::ability, 8}] = {11, {}};
    o.rules[{ev::Source::promotion, 3}] = {11, {}};
    auto ability = o.MakeAbility(&f.unit, 8);
    auto& owner = dynamic_cast<ev::UnitObject&>(*ability);
    check(ability == o.MakePromotion(&f.unit, 3) && owner.GetPlayerId() == 0 &&
          owner.GetUnitComponentId() == unit_lifetime::GetComponentID(f.unit) &&
          owner.GetUnit() == &f.unit && owner.GetPrimaryObject() == unit &&
          unit == o.MakeObject(&f.unit, 0, 0) && owner.GetTypeId().bytes[0] == 0xa3,
          "unit promotion and ability share a subtype");
    check(f.unit.GetModifierObject() == unit, "cached on unit");
    f.unit.SetModifierObject({});
    check(!f.unit.GetModifierObject() && o.MakeObject(&f.unit) == unit, "clear and reshare");
    f.grants.State(0).units.clear();
    f.district.id = 78;
    check(!owner.GetUnit() && !owner.GetPrimaryObject() && !district.GetCity() &&
          district.GetCityComponentId().IsInvalid(), "removed components");
}

void other_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    ev::ImprovementReference empty;
    ev::ImprovementReference live(f.cities, &f.p, 4), previous(f.cities, &f.p, 4, 9);
    check(empty.plot == -1 && empty.owner == -1 && empty.type == -1 && empty.city.IsInvalid() &&
          live.city == f.city.GetComponentID() && live.plot == f.p.index && live.owner == 3 &&
          previous.owner == 9 && !(live == previous), "improvement snapshot and explicit owner");
    ev::ImprovementObject a(live), b(live), c(previous);
    check(a.GetCityComponentId() == live.city && a.Equal(b) && !a.Equal(c) && a.GetTypeId().bytes[0] == 0x3a, "improvement identity");
    auto belief = o.MakeObject(4, 3, 2);
    check(belief == o.MakeObject(4, 3, 2) && belief != o.MakeObject(4, 3, 1) &&
          belief->GetTypeId().bytes[0] == 0x4e && !a.Equal(*belief), "belief identity");
    ev::TeamObject team(9), same(9), different(8);
    check(team.GetTeam() == 9 && !team.IsTemporary() && team.GetTypeId().bytes[0] == 0x69 &&
          team.Equal(same) && !team.Equal(different) && !team.Equal(a), "team identity");
}
} // namespace

int main() {
    player_owners();
    component_owners();
    other_owners();
}

#if 0 // XP2 scaffold
// GameEffects::ImprovementReference
// XP2 test 0x242fe30
void test_0x242fe30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242fe30";
}
// XP2 test 0x23ddf40
void test_0x23ddf40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ddf40";
}
// XP2 test 0x23de010
void test_0x23de010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de010";
}
// XP2 test 0x242ea20
void test_0x242ea20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242ea20";
}
// XP2 test 0x23de0a0
void test_0x23de0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Belief
// XP2 test 0x23e8620
void test_0x23e8620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8620";
}
// XP2 test 0x23e86b0
void test_0x23e86b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e86b0";
}
// XP2 test 0x23e87b0
void test_0x23e87b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e87b0";
}
// XP2 test 0x23e88a0
void test_0x23e88a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e88a0";
}
// XP2 test 0x23e8a30
void test_0x23e8a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8a30";
}
// XP2 test 0x23e86f0
void test_0x23e86f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e86f0";
}
// XP2 test 0x23e8730
void test_0x23e8730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8730";
}
// XP2 test 0x23e8a40
void test_0x23e8a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8a40";
}
// XP2 test 0x23e8b80
void test_0x23e8b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8b80";
}
// XP2 test 0x23e8ba0
void test_0x23e8ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8ba0";
}
// XP2 test 0x23e8bc0
void test_0x23e8bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8bc0";
}
// XP2 test 0x23e8be0
void test_0x23e8be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::City
// XP2 test 0x23e8ea0
void test_0x23e8ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8ea0";
}
// XP2 test 0x23e8ff0
void test_0x23e8ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8ff0";
}
// XP2 test 0x23e9140
void test_0x23e9140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9140";
}
// XP2 test 0x23e9460
void test_0x23e9460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9460";
}
// XP2 test 0x23e8f50
void test_0x23e8f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8f50";
}
// XP2 test 0x23e8f90
void test_0x23e8f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8f90";
}
// XP2 test 0x23e9310
void test_0x23e9310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9310";
}
// XP2 test 0x23e9470
void test_0x23e9470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9470";
}
// XP2 test 0x23e9480
void test_0x23e9480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9480";
}
// XP2 test 0x23e9490
void test_0x23e9490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9490";
}
// XP2 test 0x23e9720
void test_0x23e9720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9720";
}
// XP2 test 0x23e9740
void test_0x23e9740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9740";
}
// XP2 test 0x23e96b0
void test_0x23e96b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e96b0";
}
// XP2 test 0x23e96e0
void test_0x23e96e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e96e0";
}
// XP2 test 0x23e9570
void test_0x23e9570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9570";
}
// XP2 test 0x23e94e0
void test_0x23e94e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e94e0";
}
// XP2 test 0x23e95c0
void test_0x23e95c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e95c0";
}
// XP2 test 0x23e95e0
void test_0x23e95e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e95e0";
}
// XP2 test 0x23e9610
void test_0x23e9610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9610";
}
// XP2 test 0x23e9640
void test_0x23e9640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9640";
}
// XP2 test 0x23e9690
void test_0x23e9690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::District
// XP2 test 0x23e9f80
void test_0x23e9f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9f80";
}
// XP2 test 0x23ea0d0
void test_0x23ea0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea0d0";
}
// XP2 test 0x23ea250
void test_0x23ea250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea250";
}
// XP2 test 0x23ea5b0
void test_0x23ea5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea5b0";
}
// XP2 test 0x23ea030
void test_0x23ea030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea030";
}
// XP2 test 0x23ea070
void test_0x23ea070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea070";
}
// XP2 test 0x23ea460
void test_0x23ea460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea460";
}
// XP2 test 0x23ea5c0
void test_0x23ea5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea5c0";
}
// XP2 test 0x23ea5d0
void test_0x23ea5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea5d0";
}
// XP2 test 0x23ea5e0
void test_0x23ea5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea5e0";
}
// XP2 test 0x23ea680
void test_0x23ea680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea680";
}
// XP2 test 0x23ea6c0
void test_0x23ea6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea6c0";
}
// XP2 test 0x23ea940
void test_0x23ea940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea940";
}
// XP2 test 0x23ea960
void test_0x23ea960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea960";
}
// XP2 test 0x23ea8d0
void test_0x23ea8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea8d0";
}
// XP2 test 0x23ea900
void test_0x23ea900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea900";
}
// XP2 test 0x23ea790
void test_0x23ea790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea790";
}
// XP2 test 0x23ea630
void test_0x23ea630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea630";
}
// XP2 test 0x23ea7e0
void test_0x23ea7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea7e0";
}
// XP2 test 0x23ea800
void test_0x23ea800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea800";
}
// XP2 test 0x23ea830
void test_0x23ea830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea830";
}
// XP2 test 0x23ea860
void test_0x23ea860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea860";
}
// XP2 test 0x23ea8b0
void test_0x23ea8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ea8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Improvement
// XP2 test 0x23ec890
void test_0x23ec890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ec890";
}
// XP2 test 0x23ec980
void test_0x23ec980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ec980";
}
// XP2 test 0x23eca80
void test_0x23eca80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eca80";
}
// XP2 test 0x23ecc60
void test_0x23ecc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecc60";
}
// XP2 test 0x23ecdf0
void test_0x23ecdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecdf0";
}
// XP2 test 0x23ec9c0
void test_0x23ec9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ec9c0";
}
// XP2 test 0x23eca00
void test_0x23eca00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eca00";
}
// XP2 test 0x23ece00
void test_0x23ece00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ece00";
}
// XP2 test 0x23ecf00
void test_0x23ecf00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecf00";
}
// XP2 test 0x23ecf20
void test_0x23ecf20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecf20";
}
// XP2 test 0x23ecc10
void test_0x23ecc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecc10";
}
// XP2 test 0x23ed1b0
void test_0x23ed1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed1b0";
}
// XP2 test 0x23ed1d0
void test_0x23ed1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed1d0";
}
// XP2 test 0x23ed0d0
void test_0x23ed0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed0d0";
}
// XP2 test 0x23ecf90
void test_0x23ecf90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ecf90";
}
// XP2 test 0x23ed100
void test_0x23ed100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed100";
}
// XP2 test 0x23ed140
void test_0x23ed140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed140";
}
// XP2 test 0x23ed170
void test_0x23ed170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed170";
}
// XP2 test 0x23ed000
void test_0x23ed000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed000";
}
// XP2 test 0x23ed040
void test_0x23ed040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed040";
}
// XP2 test 0x23ed060
void test_0x23ed060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed060";
}
// XP2 test 0x23ed0b0
void test_0x23ed0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Player
// XP2 test 0x23ed590
void test_0x23ed590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed590";
}
// XP2 test 0x23ed690
void test_0x23ed690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed690";
}
// XP2 test 0x23ed8c0
void test_0x23ed8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed8c0";
}
// XP2 test 0x23eda10
void test_0x23eda10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eda10";
}
// XP2 test 0x23ed5f0
void test_0x23ed5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed5f0";
}
// XP2 test 0x23ed630
void test_0x23ed630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed630";
}
// XP2 test 0x23ed780
void test_0x23ed780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ed780";
}
// XP2 test 0x23eda20
void test_0x23eda20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eda20";
}
// XP2 test 0x23eda30
void test_0x23eda30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eda30";
}
// XP2 test 0x23edb30
void test_0x23edb30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23edb30";
}
// XP2 test 0x23edb50
void test_0x23edb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23edb50";
}
// XP2 test 0x23edac0
void test_0x23edac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23edac0";
}
// XP2 test 0x23edaf0
void test_0x23edaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23edaf0";
}
// XP2 test 0x23eda40
void test_0x23eda40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eda40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Team
// XP2 test 0x23ef780
void test_0x23ef780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ef780";
}
// XP2 test 0x23ef800
void test_0x23ef800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ef800";
}
// XP2 test 0x23ef910
void test_0x23ef910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ef910";
}
// XP2 test 0x23efaf0
void test_0x23efaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efaf0";
}
// XP2 test 0x23ef840
void test_0x23ef840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ef840";
}
// XP2 test 0x23ef880
void test_0x23ef880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ef880";
}
// XP2 test 0x23efa00
void test_0x23efa00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efa00";
}
// XP2 test 0x23efd60
void test_0x23efd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efd60";
}
// XP2 test 0x23efd80
void test_0x23efd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efd80";
}
// XP2 test 0x23efc50
void test_0x23efc50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efc50";
}
// XP2 test 0x23efc90
void test_0x23efc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efc90";
}
// XP2 test 0x23efcd0
void test_0x23efcd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efcd0";
}
// XP2 test 0x23efdc0
void test_0x23efdc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23efdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Unit
// XP2 test 0x23f0cc0
void test_0x23f0cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0cc0";
}
// XP2 test 0x23f0dd0
void test_0x23f0dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0dd0";
}
// XP2 test 0x23f0f20
void test_0x23f0f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0f20";
}
// XP2 test 0x23f12b0
void test_0x23f12b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f12b0";
}
// XP2 test 0x23f0d30
void test_0x23f0d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0d30";
}
// XP2 test 0x23f0d70
void test_0x23f0d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0d70";
}
// XP2 test 0x23f1160
void test_0x23f1160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1160";
}
// XP2 test 0x23f12c0
void test_0x23f12c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f12c0";
}
// XP2 test 0x23f12d0
void test_0x23f12d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f12d0";
}
// XP2 test 0x23f1530
void test_0x23f1530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1530";
}
// XP2 test 0x23f1550
void test_0x23f1550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1550";
}
// XP2 test 0x23f14c0
void test_0x23f14c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f14c0";
}
// XP2 test 0x23f14f0
void test_0x23f14f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f14f0";
}
// XP2 test 0x23f1350
void test_0x23f1350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1350";
}
// XP2 test 0x23f1390
void test_0x23f1390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1390";
}
// XP2 test 0x23f13f0
void test_0x23f13f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f13f0";
}
// XP2 test 0x23f1420
void test_0x23f1420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1420";
}
// XP2 test 0x23f1450
void test_0x23f1450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1450";
}
// XP2 test 0x23f14a0
void test_0x23f14a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f14a0";
}
// XP2 test 0x23f12e0
void test_0x23f12e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f12e0";
}
#endif // XP2 scaffold
