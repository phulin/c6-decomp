#include "c6/continent_requirements.hpp"
#include "c6/congress.hpp"
#include "c6/relations.hpp"
#include "construction_fixture.hpp"

#include <iostream>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    initialization::Player a, b, c;
    PlayerView context{a}, subject{b}, foreign{c};
    diplomacy::DiplomaticRelations relations{3};
    Int turn = 31;
    Int ids[3]{0, 1, 2};
    RelationQueries world_queries{relations, turn, ids, [](Int) { return true; }};
    ContinentQueries data{world_queries, cities, yields, ids};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(1),
                      std::make_shared<ModifierObject>(0)};
    PlayerQueries players{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->instance_id;
            return std::nullopt;
        },
        [this](Int id) -> const PlayerView* {
            if (id == 0) return &subject;
            if (id == 1) return &context;
            return id == 2 ? &foreign : nullptr;
        }};
    const Map::Plot& center = *map.GetPlot(city.identity.location);
    WorkerCityID own{0, 42}, other{1, 9}, outside{2, 21};

    Fixture() {
        a.id = 1;
        b.id = 0;
        c.id = 2;
        cities.players[0].home_continent = cities.players[1].home_continent = 4;
        cities.players[2].home_continent = 6;
        cities.plots[center.index].continent = 4;
    }
    void add_city() {
        auto& second = cities.players.at(0).cities.try_emplace(43, WorkerCityID{0, 43},
            grants.State(0).religion).first->second;
        second.identity.location = {12, 4};
    }
};

void home() {
    Fixture f;
    PlayerOnNonHomeContinent away(f.players, f.data);
    PlayerSharesHomeContinent share(f.players, f.data);
    check(away.Initialize(f.params) && share.Initialize(f.params) &&
          !away.IsMet() && share.IsMet(), "same home");
    f.cities.players.at(1).home_continent = 5;
    f.signals.built.Emit(&f.outside, false);
    check(!away.IsMet() && share.IsMet(), "ignore third player");
    f.signals.built.Emit(&f.other, true);
    check(away.IsMet() && !share.IsMet(), "compare subject's cities against context home");
    f.cities.players.at(1).home_continent = 4;
    f.signals.occupied.Emit(0, &f.outside);
    check(away.IsMet() && !share.IsMet(), "old owner ignored");
    f.signals.last_occupied.Emit(2, &f.own);
    check(!away.IsMet() && share.IsMet(), "last city occupation");
    f.add_city();
    f.cities.plots[f.map.GetPlotIndex(12, 4)].continent = 6;
    f.cities.players.at(0).home_continent = 6;
    f.signals.destroyed.Emit(&f.other);
    check(away.IsMet() && !share.IsMet(), "destroyed event and second city");
    f.cities.players.at(1).home_continent = f.cities.players.at(0).home_continent = -1;
    check(away.Test() == NotMet && share.Test() == NotMet, "unknown home");
    f.cities.players.at(0).home_continent = 4;
    f.params.context = f.params.subject;
    check(away.Initialize(f.params) && !away.IsMet() && share.Initialize(f.params) &&
          !share.IsMet(), "self comparison");
}

void terrain_counts() {
    Fixture f;
    const auto& near = *f.map.GetAdjacentPlot(f.center.location, 1);
    auto& coast = f.cities.plots[near.index];
    coast.water = true;
    coast.landmass = 4;
    f.cities.landmass_sizes[4] = 9;
    auto& mountain = f.yields.plots.at(near.index);
    PlayerMountainCities high(f.players, f.data, {256, 50 * 256, false, 256});
    PlayerCoastalCities port(f.players, f.data, {256, 50 * 256});
    check(high.Initialize(f.params) && port.Initialize(f.params) && !high.IsMet() && !port.IsMet(),
          "small water body");
    mountain.terrain = 5;
    check(!high.IsMountainWithinXTiles(f.center, -1) && !high.IsMountainWithinXTiles(f.center, 0) &&
          high.IsMountainWithinXTiles(f.center, 1), "mountain range boundaries");
    f.cities.landmass_sizes[4] = 10;
    f.signals.built.Emit(&f.outside, false);
    check(!high.IsMet() && !port.IsMet(), "unrelated city");
    f.signals.built.Emit(&f.own, false);
    check(high.IsMet() && port.IsMet(), "one of one");
    f.add_city();
    f.signals.occupied.Emit(2, &f.other);
    check(!high.IsMet() && !port.IsMet(), "exact threshold fails above");
    PlayerCoastalCities below(f.players, f.data, {256, 50 * 256 + 255, true});
    PlayerMountainCities minimum(f.players, f.data, {3 * 256, 0});
    check(below.Initialize(f.params) && !below.IsMet() &&
          minimum.Initialize(f.params) && !minimum.IsMet(), "exact threshold also fails below and too few cities");
    coast.impassable = true;
    mountain.terrain = 3;
    f.signals.last_occupied.Emit(0, &f.own);
    check(below.IsMet() && !high.IsMet() && !port.IsMet(), "impassable water and no mountain");
    f.cities.players.at(0).cities.erase(43);
    coast.impassable = false;
    f.yields.plots.at(f.center.index).terrain = 14;
    f.signals.destroyed.Emit(&f.other);
    check(port.IsMet() && high.IsMet() && !below.IsMet() &&
          high.IsMountainWithinXTiles(f.center, 0), "center included and destruction refresh");
    f.params.subject = f.params.context;
    check(port.Initialize(f.params) && !port.IsMet(), "empty roster");
}

void emergency_continent() {
    Fixture f;
    congress::Emergency event;
    f.world_queries.emergency = [&](const Object&) { return &event; };
    event.data_type = 0;
    event.data = {0, static_cast<std::uint32_t>(f.center.index)};
    PlayerHasCityOnEmergencyPlotContinent leaf(f.players, f.data);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "consult cached continents");
    auto& empire = f.cities.players.at(0);
    empire.continents = {3, 4};
    check(f.data.HasCityOnContinent(0, 4) && !f.data.HasCityOnContinent(0, 2), "continent list lookup");
    f.world_queries.started.Emit(&f.context);
    check(!leaf.IsMet(), "ignore context turn");
    f.world_queries.started.Emit(&f.subject);
    check(leaf.IsMet(), "second emergency plot");
    event.data_type = 1;
    check(leaf.Test() == NotMet, "player data is not plot data");
    event.data_type = 0;
    f.params.subject = f.params.context;
    f.cities.players.at(1).continents = {4};
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "stale continent without cities");
}

void declarations() {
    Fixture f;
    PlayerAttackedContinent attack(f.players, f.data);
    PlayerPeacefulOnContinent peace(f.players, f.data);
    check(attack.Initialize(f.params) && peace.Initialize(f.params) &&
          !attack.IsMet() && peace.IsMet(), "initial continent relations");
    const auto index = f.relations.index(0, 2);
    auto& pair = f.relations.pairs[index];
    pair.aggressor = 0;
    f.relations.war_types[index] = 1;
    check(attack.Test() == NotMet && peace.Test() == Met, "war on another continent");
    f.cities.players.at(2).home_continent = 4;
    f.world_queries.war.Emit(f.context, f.foreign, 1, false);
    check(!attack.IsMet(), "war unrelated to subject");
    f.world_queries.war.Emit(f.foreign, f.subject, 1, false);
    check(attack.IsMet() && peace.IsMet() && peace.Test() == NotMet, "separate signal subscriptions");
    f.relations.SetJointWarTarget(0, 1, 2, 31);
    check(attack.Test() == NotMet, "joint target excluded");
    f.relations.SetJointWarTarget(0, 1, -1, 31);
    for (auto hash : {0xfb189687u, 0x01f4de45u}) {
        f.relations.war_types[index] = static_cast<Int>(hash);
        check(attack.Test() == NotMet && peace.Test() == NotMet, "only attack excludes special types");
    }
    f.world_queries.peace.Emit(f.context, f.foreign);
    check(peace.IsMet(), "peace ignored without subject");
    f.world_queries.peace.Emit(f.subject, f.foreign);
    check(!peace.IsMet(), "peace handler reads current relations");
    pair.aggressor = -1;
    f.world_queries.peace.Emit(f.foreign, f.subject);
    check(peace.IsMet(), "hostilities cleared");
    f.cities.players.at(0).home_continent = -1;
    check(peace.Test() == NotMet, "unknown subject home");
    f.params.context = f.params.subject;
    check(attack.Initialize(f.params) && attack.Test() == NeverMet, "self attack");
}
} // namespace

int main() try {
    home();
    terrain_counts();
    emergency_continent();
    declarations();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAttackedContinent
// XP2 test 0x25bb390
void test_0x25bb390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bb390";
}
// XP2 test 0x23b7fe0
void test_0x23b7fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7fe0";
}
// XP2 test 0x23b8040
void test_0x23b8040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8040";
}
// XP2 test 0x23b7f10
void test_0x23b7f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7f10";
}
// XP2 test 0x23b7f20
void test_0x23b7f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCoastalCities
// XP2 test 0x25bc3e0
void test_0x25bc3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bc3e0";
}
// XP2 test 0x23b87f0
void test_0x23b87f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b87f0";
}
// XP2 test 0x23b88c0
void test_0x23b88c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b88c0";
}
// XP2 test 0x23b8490
void test_0x23b8490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8490";
}
// XP2 test 0x23b84a0
void test_0x23b84a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b84a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent
// XP2 test 0x25c27a0
void test_0x25c27a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c27a0";
}
// XP2 test 0x23bc8c0
void test_0x23bc8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc8c0";
}
// XP2 test 0x23bc920
void test_0x23bc920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc920";
}
// XP2 test 0x23bc7f0
void test_0x23bc7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc7f0";
}
// XP2 test 0x23bc800
void test_0x23bc800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMountainCities
// XP2 test 0x25cd7b0
void test_0x25cd7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25cd7b0";
}
// XP2 test 0x23c1220
void test_0x23c1220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1220";
}
// XP2 test 0x23c12f0
void test_0x23c12f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c12f0";
}
// XP2 test 0x23c0e60
void test_0x23c0e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0e60";
}
// XP2 test 0x23c0e70
void test_0x23c0e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOnNonHomeContinent
// XP2 test 0x25cf0b0
void test_0x25cf0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25cf0b0";
}
// XP2 test 0x23c20d0
void test_0x23c20d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c20d0";
}
// XP2 test 0x23c21a0
void test_0x23c21a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c21a0";
}
// XP2 test 0x23c1e70
void test_0x23c1e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1e70";
}
// XP2 test 0x23c1e80
void test_0x23c1e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPeacefulOnContinent
// XP2 test 0x25cf910
void test_0x25cf910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25cf910";
}
// XP2 test 0x23c25b0
void test_0x23c25b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c25b0";
}
// XP2 test 0x23c2610
void test_0x23c2610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2610";
}
// XP2 test 0x23c24e0
void test_0x23c24e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c24e0";
}
// XP2 test 0x23c24f0
void test_0x23c24f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c24f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerSharesHomeContinent
// XP2 test 0x25d1160
void test_0x25d1160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d1160";
}
// XP2 test 0x23c3130
void test_0x23c3130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c3130";
}
// XP2 test 0x23c3200
void test_0x23c3200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c3200";
}
// XP2 test 0x23c2ed0
void test_0x23c2ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2ed0";
}
// XP2 test 0x23c2ee0
void test_0x23c2ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2ee0";
}
#endif // XP2 scaffold
