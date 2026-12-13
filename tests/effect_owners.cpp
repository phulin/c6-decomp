#include "c6/effect_owners.hpp"
#include "terrain_fixture.hpp"

namespace {
namespace ev = modifiers::events;

struct OwnerFixture : Fixture {
    religion::PlayerReligion religion{0};
    const WorkerCityID key{0, 0x10000};
    found_city::Record& city = cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    py::DistrictState state{5};
    DistrictWork district{state, p.index};
    init::StartingUnit& unit = grants.State(0).units.try_emplace(42, 0, 3, 42).first->second;
    ev::Objects objects{cities, yields, [this](NotificationTarget target) {
        return target == district.GetComponentID(yields) ? &district : nullptr;
    }};

    OwnerFixture() {
        processor.players[0].valid = true;
        game.players[0].id = 0;
        tile.owner = 0;
        district.id = 77;
        district.city_id = key.id;
        cities.plots[p.index].purchased = key;
        cities.plots[p.index].improvement_owner = 3;
    }
};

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
    check(city_owner.GetCity() == &f.city && city_owner.GetPrimaryObject() == city &&
          city == f.city.GetModifierObject() && o.MakeObject(&f.city, 0, 0) == city &&
          !o.MakeObject(&f.city, 1, 3) && city_owner.GetTypeId().bytes[0] == 0x84, "city identity");
    o.rules[{ev::Source::building, 10}] = {333, {}};
    auto building = o.MakeBuilding(&f.district, 10);
    auto& district = dynamic_cast<ev::DistrictObject&>(*building);
    auto parent = o.MakeObject(&f.district);
    check(district.GetCity() == &f.city && district.GetDistrict() == &f.district &&
          district.GetPrimaryObject() == parent && district.GetTypeId().bytes[0] == 0x11 &&
          o.MakeObject(&f.district, 1, 333) == building && parent != building, "district and building");
    auto unit = o.MakeObject(&f.unit);
    o.rules[{ev::Source::ability, 8}] = {11, {}};
    o.rules[{ev::Source::promotion, 3}] = {11, {}};
    auto ability = o.MakeAbility(&f.unit, 8);
    auto& owner = dynamic_cast<ev::UnitObject&>(*ability);
    check(ability == o.MakePromotion(&f.unit, 3) && owner.GetPlayerId() == 0 &&
          owner.GetUnit() == &f.unit && owner.GetPrimaryObject() == unit &&
          unit == o.MakeObject(&f.unit, 0, 0) && owner.GetTypeId().bytes[0] == 0xa3,
          "unit promotion and ability share a subtype");
    f.grants.State(0).units.clear();
    f.district.id = 78;
    check(!owner.GetUnit() && !owner.GetPrimaryObject() && !district.GetCity(), "removed components");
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
    check(a.Equal(b) && !a.Equal(c) && a.GetTypeId().bytes[0] == 0x3a, "improvement identity");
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
