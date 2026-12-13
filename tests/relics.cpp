#include "c6/relics.hpp"

#include "c6/governors.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::relics;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture {
    Map map{12, 8, true, false};
    Random rng;
    Rules rules{4, {-1, 2, 1}, {{5}, {4}, {4, 7, "name7"}, {4}}, {{8, 4}, {9, 5}}};
    Culture game{rng, rules, 23};
    City a{3, 0}, b{4, 0};
    identity::CulturalIdentity first{a, 6, {0, 1}}, second{b, 6, {9, 4}};
    CityBuildings one{{{}, {13}, {16}}}, two{{{}, {}, {23, -1, true}}};
    Buildings cities[2]{{first, one, {{1, {{9}}}, {2, {{8}}}}},
                        {second, two, {{2, {{9, 0}, {9}}}}}};
    religion::PlayerReligion owner{6};
    Player player{owner, map, game, cities};

    Fixture() {
        rng.Initialize(3);
        rules.buildings.resize(4);
        game.works.emplace_back(0, 4, "old", 8);
        second.great_works = 1;
    }
};

void slots() {
    Fixture f;
    auto& c = f.cities[0];
    c.works = {{1, {{7, 0}, {7}, {8}}}, {2, {{8}, {7}}}};
    check(c.GetNumGreatWorkSlots(1) == 3 && c.GetNumGreatWorkSlots(5) == 0, "slot count");
    check(c.GetGreatWorkInSlot(1, 0) == 0 && c.GetGreatWorkInSlot(1, -1) == -1
          && c.GetGreatWorkInSlot(1, 3) == -1 && c.GetGreatWorkInSlot(5, 0) == -1, "work lookup");
    check(c.GetGreatWorkSlotType(1, 2) == 8 && c.GetGreatWorkSlotType(1, 3) == -1
          && c.GetGreatWorkSlotType(5, 0) == -1 && c.GetGreatWorkSlotType(1, -2) == -1, "slot lookup");
    check(c.GetFreeSlot(1) == 1 && c.GetFreeSlot(3) == -1, "first empty");
    check(c.GetFreeSlotOfType(1, 8) == 2 && c.GetFreeSlotOfType(1, 9) == -1, "typed slot");
    check(c.GetNumFreeSlots(7) == 2 && c.GetNumFreeSlots(9) == 0, "free across buildings");
    f.game.works.emplace_back(-1, -1, "", -1);
    c.AddGreatWorkToSlot(1, 1, -3, f.game);
    c.AddGreatWorkToSlot(0, 1, -1, f.game);
    check(c.GetFreeSlot(1) == -1 && c.GetGreatWorkInSlot(1, 1) == 1, "negative selects first empty");
    check(c.GetNumGreatWorks(f.game) == 3 && c.GetNumGreatWorks(f.game, 5) == 2
          && c.GetNumGreatWorks(f.game, 4) == 0, "unfiltered counts missing types");
    c.AddGreatWorkToSlot(0, 1, -1, f.game);
    c.AddGreatWorkToSlot(0, 1, 3, f.game);
    c.AddGreatWorkToSlot(0, 5, 0, f.game);
    check(c.GetGreatWorkInSlot(1, 1) == 1 && f.first.great_works == 3, "unavailable slot");
    c.AddGreatWorkToSlot(0, 1, 1, f.game);
    check(c.GetGreatWorkInSlot(1, 1) == 0 && f.first.great_works == 3, "overwrite occupied slot");
}

void construction() {
    Fixture f;
    auto& c = f.cities[0];
    c.works.clear();
    auto& rules = f.rules;
    rules.buildings[1].rows = {{-1, 3}, {7, 2}, {8, -1}, {9, 1}};
    c.AddGreatWorkSlots(3, rules);
    c.AddGreatWorkSlots(5, rules);
    check(c.works.empty(), "absent or empty definition");
    c.ChangeExtraGreatWorkSlots(3, 9, 2, rules);
    check(c.works.empty() && c.GetExtraGreatWorkSlots(3, 9) == 2, "missing building retains extras");
    c.AddGreatWorkSlots(1, rules);
    c.AddGreatWorkSlots(3, rules);
    check(c.works[0].slots == std::vector<Slot>{{7}, {7}, {9}}
          && c.works[1].slots == std::vector<Slot>{{9}, {9}}, "definition and extra order");
    c.AddGreatWorkToSlot(0, 1, 0, f.game);
    c.ChangeExtraGreatWorkSlots(1, 8, 0, rules);
    check(c.extra.size() == 2 && c.GetGreatWorkInSlot(1, 0) == 0, "zero entry without rebuild");
    c.ChangeExtraGreatWorkSlots(1, 8, 1, rules);
    c.ChangeExtraGreatWorkSlots(1, 7, -1, rules);
    check(c.GetExtraGreatWorkSlots(1, 8) == 1 && c.GetExtraGreatWorkSlots(1, 1) == 0
          && c.GetExtraGreatWorkSlotsAnyType(1) == 0, "signed extras");
    check(c.works.front().building == 3 && c.works.back().slots == std::vector<Slot>{{7}, {7}, {9}, {8}}
          && f.first.great_works == 0 && f.game.HasGreatWorkBeenCreated(0), "rebuild drops local references");
    c.AddGreatWorkSlots(1, rules);
    c.RemoveGreatWorkSlots(1);
    check(c.works.size() == 1 && c.works[0].building == 3, "remove all matches");
}

void placement() {
    Fixture f;
    auto& c = f.cities[0];
    auto& g = f.game;
    g.works.emplace_back(3, 1, "prior", 4);
    g.works.emplace_back(-1, 2, "", 0);
    check(g.IsValidObjectForSlot(8, 4) && !g.IsValidObjectForSlot(9, 4), "resolved valid subtypes");
    Int building = 81;
    check(!c.CanAddGreatWork(2, g, &building) && building == 81, "missing type, output preserved");
    check(c.CanAddGreatWork(1, g, &building) && building == 2, "first valid building");
    c.AddGreatWork(1, g);
    check(c.GetGreatWorkInSlot(1, 0) == -1 && c.GetGreatWorkInSlot(2, 0) == 1
          && f.first.great_works == 1, "compatible slot");
    c.AddGreatWork(1, g);
    check(c.GetNumGreatWorks(g) == 1, "incompatible slot left free");
    f.cities[1].works[0].slots[1].type = 8;
    f.player.AddGreatWork(1);
    check(f.cities[1].GetGreatWorkInSlot(2, 1) == 1 && f.second.great_works == 2, "later city");
    f.player.AddGreatWork(1);
    check(f.second.great_works == 2 && g.works[1].player == 1, "no room, no owner change");
    f.cities[1].works[0].slots.push_back({9});
    f.player.AddGreatWork(0);
    check(c.GetGreatWorkInSlot(1, 0) == 0 && f.cities[1].GetFreeSlot(2) == 2
          && f.rng.calls == 0, "first city only, no draw");
}

void theming() {
    Fixture f;
    auto& c = f.cities[0];
    auto& g = f.game;
    auto& building = f.rules.buildings[2];
    auto& defs = f.rules.definitions;
    defs[1].person = "a";
    defs[3].person = "b";
    defs[1].era = defs[3].era = 5;
    g.works.emplace_back(1, 1, "", 1);
    g.works.emplace_back(3, 2, "", 1);
    c.works = {{2, {{8, 1}, {8, 2}}}};
    const auto themed = [&] { return c.IsBuildingThemedCorrectly(2, g); };
    check(!themed() && c.IsBuildingThemedCorrectly(8, g), "empty rows and missing building differ");
    building.rows = {{8, 2, 0, 1, true, true, true, true}};
    check(themed(), "single rule with yield");
    defs[3].person = "a";
    check(!themed(), "duplicate individual");
    defs[3].person.reset();
    g.works[2].player = 1;
    check(!themed(), "duplicate civ");
    g.works[2].player = -1;
    defs[3].object = 2;
    check(!themed(), "different object");
    defs[3].object = 4;
    defs[1].era = -1;
    check(!themed(), "missing era");
    defs[1].era = 5;
    check(themed(), "absent person ignored");
    building.rows[0].yield_multiplier = 0;
    check(!themed(), "no positive multiplier");
    building.rows[0].tourism_multiplier = 1;
    check(themed(), "tourism alone");
    building.rows.push_back({9, 1});
    check(!themed(), "multiple rules");
    AutoTheme automatic{-1, 4, 3};
    c.auto_theme = &automatic;
    check(!themed(), "below threshold");
    c.extra.push_back({2, 7, 1});
    check(themed(), "threshold with extra slots");
    c.extra.clear();
    building.wonder = true;
    check(themed(), "wonder threshold");
    building.wonder = false;
    automatic.building = 2;
    int signals = 0;
    g.themed = [&](const Buildings& from, Int type) {
        check(&from == &c && type == 2, "theme payload");
        ++signals;
    };
    c.CheckForThemedBuilding(2, g);
    c.works[0].slots[0].work = -1;
    c.CheckForThemedBuilding(2, g);
    check(signals == 1 && !themed(), "specific building still needs full slots");
}

void nearest() {
    Fixture f;
    Int building = 21, slot = 22;
    auto nearest = [&](PlotCoord origin) { return f.player.GetNearestRelicSlot(origin, building, slot); };
    check(nearest({-9999, 0}) == &f.cities[0] && building == 21 && slot == 22,
          "invalid origin returns first site without writing outputs");
    check(nearest({0, 1}) == &f.cities[1] && building == 2 && slot == 1,
          "building order breaks tie, accepts pillaged plot across seam and untyped free slot");
    f.one.SetBuildingLocation(2, 13);
    check(nearest({0, 1}) == &f.cities[0] && building == 2 && slot == 0, "city order breaks tie");
    f.one.SetBuildingLocation(2, -1);
    check(nearest({1, 1}) == &f.cities[0] && building == 1, "skip absent building despite slots");
    f.rules.relic_object = -1;
    check(!nearest({1, 1}) && building == 1 && slot == 0, "missing object definition");
    f.rules.relic_object = 4;
    f.rules.relic_buildings = {-1, 2};
    f.cities[1].works[0].slots[1].work = 0;
    check(!nearest({0, 1}) && building == 1 && slot == 0, "no room");
}

void selection() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.cities[0];
    check(g.works[0].type == 0 && g.works[0].player == 4 && g.works[0].name == "old"
          && g.works[0].turn == 8, "great work constructor");
    check(g.HasGreatWorkBeenCreated(0) && !g.HasGreatWorkBeenCreated(1), "global type scan");
    const Int ids[]{8, 10, 24};
    Random rng;
    rng.Initialize(3);
    check(ChooseAtRandom(ids, rng) == 24 && rng.calls == 1 && rng.seed == 0xc5531b80, "draw");
    check(ChooseAtRandom({ids, 1}, rng) == 8 && rng.calls == 2 && rng.seed == 0x1bc3e5b9,
          "single candidate consumes draw");
    identity::Player owner{.id = 6};
    identity::Context world;
    governors::Rules rules;
    governors::Governors governors{owner, world, rules};
    c.governors = &governors;
    check(g.AddRelic(c, 1, 0, governor) == -1 && g.works.size() == 1 && f.rng.calls == 0,
          "no required governor");
    governors.instances[1].type = 7;
    check(g.AddRelic(c, 1, 0, tribal_village) == 3 && g.works[1].name == "LOC_RELIC_TRIBAL_VILLAGE"
          && c.GetGreatWorkInSlot(1, 0) == 1, "ordinary pool and distinct list index");
    check(g.AddRelic(c, 1, 0, governor) == 2 && g.works[2].name == "name7"
          && c.GetGreatWorkInSlot(1, 0) == 2, "governor pool and name");
    check(g.AddRelic(c, 1, 0, governor) == -1 && f.rng.calls == 2, "unique even after overwrite");
    check(g.AddRelic(c, 2, 5, city_state) == 1 && g.works[3].name == "LOC_RELIC_CITY_STATE"
          && c.GetGreatWorkInSlot(2, 0) == -1, "global append survives invalid slot");
    check(g.AddRelic(c, 2, 0, city_state) == -1 && f.rng.seed == 0x287d5dfe && f.rng.calls == 3,
          "exhausted pool without draw");
    f.rules.definitions.push_back({4});
    check(g.AddRelic(c, 2, 0, martyred_apostle) == 4 && g.works.back().name == "LOC_RELIGION_MARTYRED_APOSTLE",
          "martyr name");
    f.rules.definitions.push_back({4});
    check(g.AddRelic(c, 2, 0, 0) == 5 && g.works.back().name.empty(), "unknown source");
}

void creation() {
    Fixture f;
    auto& g = f.game;
    auto& target = f.cities[1];
    AutoTheme theme{2};
    target.auto_theme = &theme;
    std::string trace;
    g.themed = [&](const Buildings& city, Int building) {
        check(&city == &target && building == 2 && g.works.size() == 2 && city.city.great_works == 2
              && city.GetGreatWorkInSlot(2, 1) == 1, "placement precedes theme signal");
        trace += 'T';
    };
    g.created = [&](Int player, Int type) {
        check(player == 6 && type == 3, "created receives definition index");
        trace += 'C';
    };
    g.notify = [&](Notice notice) {
        check(notice.type == 0xae278cfa && notice.player == 6 && notice.city == f.second.location
              && notice.building == 2 && notice.work == 1, "notice receives game list index");
        trace += 'N';
        target.works[0].slots[1].work = 0;
    };
    g.report = [&](Report report) {
        check(report.type == 0x1a71e9f0 && report.player == 6 && report.unit == 0xffffffffu
              && report.city == f.second.location && report.building == 2 && report.work == 0,
              "report reads slot after listeners");
        trace += 'R';
    };
    f.player.CreateRelic({0, 1}, natural_wonder);
    check(trace == "TCNR" && f.rng.seed == 0xc5531b80 && f.rng.calls == 1
          && g.works[1].type == 3 && g.works[1].player == 6 && g.works[1].turn == 23
          && g.works[1].name == "LOC_NATURAL_WONDER_NAME", "creation order, name, turn and RNG");
    f.player.CreateRelic({0, 1}, governor);
    f.rules.relic_buildings.clear();
    f.player.CreateRelic({0, 1}, natural_wonder);
    check(trace == "TCNR" && g.works.size() == 2 && f.rng.calls == 1 && f.rng.seed == 0xc5531b80,
          "no candidate or no slot leaves state untouched");
}

} // namespace

int main() {
    try {
        slots();
        construction();
        placement();
        theming();
        nearest();
        selection();
        creation();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::GreatWork
// XP2 test 0x29074c0
void test_0x29074c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29074c0";
}
// XP2 test 0x29074e0
void test_0x29074e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29074e0";
}
// XP2 test 0x297e890
void test_0x297e890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297e890";
}
// XP2 test 0x297e9f0
void test_0x297e9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297e9f0";
}
// XP2 test 0x297f030
void test_0x297f030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297f030";
}
// XP2 test 0x2977600
void test_0x2977600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 30>
// XP2 test 0x297a9b0
void test_0x297a9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297a9b0";
}
// XP2 test 0x297ab90
void test_0x297ab90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297ab90";
}
// XP2 test 0x297aa50
void test_0x297aa50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297aa50";
}
// XP2 test 0x297aa90
void test_0x297aa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297aa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 30>::WeightedElement
// XP2 test 0x297f350
void test_0x297f350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297f350";
}
// XP2 test 0x297f500
void test_0x297f500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297f500";
}
#endif // XP2 scaffold
