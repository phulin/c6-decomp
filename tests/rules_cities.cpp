#include "c6/rules_cities.hpp"
#include "c6/district_placement.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <iostream>

namespace {
using namespace c6;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    std::array<ZoningDefinition, 2> types{};
    PlayerDistrictProduction player{types, {1, 20}};
    DistrictProduction districts{player, yields, {}, yields.cities.front().center};
    district_placement::World sites{world, types};
    district_placement::Construction build{sites, city};
    rules::cities::Instance instance{sites};
    plot_yield::DistrictState center{0, true};

    Fixture() {
        types[1].canal = true;
        world.shallow_terrains.insert(1);
        world.definitions[0].canal = true;
        build.Bind(districts);
    }
    void land(int d) {
        other(d).terrain = 0;
        other(d).owner = 0;
        other(d).city_id = 42;
    }
    const Map::Plot* beyond(int d, int turn = 0) const {
        return map.GetAdjacentPlot(neighbor(d)->location, (d + turn + 6) % 6);
    }
    void axis(int d) {
        land(d);
        yields.plots.at(beyond(d)->index).terrain = 1;
        other(d + 3).terrain = 1;
    }
    int direction() const { return instance.GetCanalWonderDirection(*p); }
};

void directions() {
    for (int d = 0; d < 3; ++d) {
        Fixture f;
        f.axis(d);
        check(f.direction() == d, "land then shallow water");
        check(f.world.CanHaveWonder(f.p, 0, 0, {}, &f.city), "wonder uses bound district sites");
        f.other(d).owner = 1;
        check(f.direction() == -1, "foreign land endpoint");
        f.other(d).terrain = 1;
        check(f.direction() == -1, "two water endpoints");
        f.land(d + 3);
        f.yields.plots.at(f.beyond(d + 3)->index).terrain = 1;
        check(f.direction() == d, "foreign shallow water then land");
        f.other(d).terrain = 2;
        check(f.direction() == -1, "deep water does not qualify");
    }
    Fixture f;
    f.axis(0);
    f.axis(1);
    check(f.direction() == 0, "first valid axis wins");
    f.other(0).owner = -1;
    check(f.direction() == 1, "skip rejected axis");
}

void precreation() {
    Fixture f;
    f.types[1].cost = 20;
    f.queue.zoning_plots.assign(2, -1);
    f.queue.districts_q8.assign(2, 0);
    f.queue.district_multipliers_q8.assign(2, 256);
    wonders::Construction construction{f.world, f.city};
    BuildingProduction production{{}};
    production.wonders = &construction;
    f.queue.effects.buildings = &production;
    for (int d : {2, 5}) {
        f.land(d);
        f.yields.plots.at(f.beyond(d)->index).terrain = 1;
    }
    check(f.direction() == 2 && construction.OnPreCreateWonder(0, *f.p), "create both canal ends");
    check(f.districts.districts.size() == 2 &&
          f.districts.districts[0]->plot == f.neighbor(2)->index &&
          f.districts.districts[1]->plot == f.neighbor(5)->index, "create chosen end before opposite end");
    check(f.direction() == -1 && !f.gameplay.GetCallCount(), "new canal blocks repeated site without RNG");
}

void rejection() {
    Fixture f;
    f.axis(0);
    f.plot.owner = -1;
    check(f.direction() == -1, "unclaimed site");
    f.plot.owner = 0;
    f.types[1].canal = false;
    check(f.direction() == -1, "no canal definition");
    f.types[1].canal = true;
    f.plot.terrain = 1;
    check(f.direction() == -1, "water site");
    f.plot.terrain = 0;
    f.sites.hill_terrains.insert(0);
    check(f.direction() == -1, "hill site");
    f.sites.hill_terrains.clear();
    plot_yield::DistrictState canal{1, false};
    f.land(2);
    f.other(2).district = &canal;
    check(f.direction() == 0, "district type without city instance");
    DistrictWork work{canal, f.neighbor(2)->index};
    f.districts.districts.push_back(&work);
    check(f.direction() == -1, "adjacent unfinished canal in city roster");
    f.other(2).city_id = 99;
    check(f.direction() == 0, "missing owning city");
    f.other(2).city_id = 42;
    canal.type = 2;
    check(f.direction() == 0, "adjacent non-canal district");
}

void flanks() {
    for (int side : {1, 4}) {
        Fixture f;
        f.axis(2);
        const int a = (2 + side) % 6;
        const int b = (a + 1) % 6;
        f.other(a).terrain = 1;
        check(f.direction() == 2, "one shallow flank");
        f.other(b).district = &f.center;
        check(f.direction() == -1, "city and shallow water block the flank");
        f.other(b).district = nullptr;
        f.other(b).terrain = 1;
        check(f.direction() == -1, "two shallow flank plots");
    }
}

void outlets() {
    for (int d = 0; d < 6; ++d) {
        for (int turn : {-1, 0, 1}) {
            Fixture f;
            f.land(d);
            const int opposite = (d + 3) % 6;
            f.land(opposite);
            f.other(opposite).district = &f.center;
            const auto index = f.beyond(d, turn)->index;
            f.yields.plots.at(index).district = &f.center;
            check(f.direction() == -1, "inland cities cannot supply an outlet");
            f.cities.plots.at(index).valid_domains = 2;
            check(f.direction() == -1, "wrong domain mask");
            f.cities.plots.at(index).valid_domains = 3;
            check(f.direction() == d % 3, "outer navigable city");
            f.cities.plots.at(index).valid_domains = 0;
            f.cities.plots.at(f.neighbor(opposite)->index).valid_domains = 1;
            check(f.direction() == d % 3, "navigable city endpoint");
            f.other(opposite).owner = 1;
            check(f.direction() == -1, "foreign city endpoint");
        }
    }
    Fixture f;
    f.land(0);
    f.land(3);
    f.yields.plots.at(f.beyond(0)->index).terrain = 1;
    f.yields.plots.at(f.beyond(3)->index).terrain = 1;
    check(f.direction() == 0, "two district connections with outer water");
    f.other(3).district = &f.center;
    f.other(0).district = &f.center;
    check(f.direction() == -1, "two city endpoints");
}
} // namespace

int main() try {
    directions();
    precreation();
    rejection();
    flanks();
    outlets();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Instance
// XP2 test 0x2bd7be0
void test_0x2bd7be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd7be0";
}
// XP2 test 0x2bd7c10
void test_0x2bd7c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd7c10";
}
// XP2 test 0x2bd4110
void test_0x2bd4110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4110";
}
// XP2 test 0x2bd40e0
void test_0x2bd40e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd40e0";
}
// XP2 test 0x2bd4100
void test_0x2bd4100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4100";
}
// XP2 test 0x2bd7c30
void test_0x2bd7c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd7c30";
}
// XP2 test 0x2bd41a0
void test_0x2bd41a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd41a0";
}
// XP2 test 0x2bd4320
void test_0x2bd4320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4320";
}
// XP2 test 0x2bd4330
void test_0x2bd4330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4330";
}
// XP2 test 0x2bd68e0
void test_0x2bd68e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd68e0";
}
// XP2 test 0x2bd4180
void test_0x2bd4180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4180";
}
// XP2 test 0x2bd4190
void test_0x2bd4190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4190";
}
// XP2 test 0x2bd41b0
void test_0x2bd41b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd41b0";
}
// XP2 test 0x2bd4360
void test_0x2bd4360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd4360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Shared::Instance
// XP2 test 0x26ac210
void test_0x26ac210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ac210";
}
// XP2 test 0x26ac590
void test_0x26ac590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ac590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
// XP2 test 0x2bd40d0
void test_0x2bd40d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd40d0";
}
#endif // XP2 scaffold
