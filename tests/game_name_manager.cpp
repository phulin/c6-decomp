#include "c6/game_name_manager.hpp"
#include "c6/rules_catalog.hpp"
#include "construction_fixture.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using components::NameCatalog;
using components::NameManager;
using Names = NameManager::Names;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture {
    NameCatalog rows;
    NameManager names{cities, rows};
    Fixture() {
        config.slots[0].SetCivilizationTypeName("A");
        config.slots[0].SetLeaderTypeName("L");
        game.lists.ever_majors = {0};
        rows.civilizations = {{"A", 1}, {"B", 2}, {"C", 3}};
        rows.continents = {"East", "West"};
        rows.capitals = {{"A", "Old", "First"}, {"A", "L", "Capital"}, {"A", "Empty", ""}};
        rows.cities = {{"A", {}, "East", "East A"}, {"C", {}, {}, "C1"},
                       {"A", "L", {}, "Any A"}, {"A", "Other", "West", "Other"},
                       {{}, {}, "West", "West"}, {{}, {}, {}, "Any"}, {"B", "X", {}, "B1"}};
        gameplay.Initialize(3);
        names.Initialize();
    }
};

void lifecycle() {
    Fixture f;
    NameManager blank(f.cities, f.rows);
    check(blank.archive_id == 0x47ffff && !blank.skip_continent_searches &&
          blank.used.empty() && blank.unit_parts.empty(), "name archive before catalog initialization");
    auto& n = f.names;
    check(!n.skip_continent_searches, "continent rows enable searches");
    f.rows.cities.clear();
    f.rows.unit_names = {{"Y", "First"}, {{}, "skip"}, {"X", {}}, {"X", "Second"}};
    n.used = {"old"};
    n.Initialize();
    check(n.used.empty() && n.skip_continent_searches && n.unit_parts.size() == 2 &&
          n.unit_parts[0].first < n.unit_parts[1].first &&
          n.unit_parts[0].first == initialization::MakeHash(n.unit_parts[0].second == "First" ? "Y" : "X"),
          "load and sort non-null parts by unsigned type hash");
    n.Initialize();
    check(n.unit_parts.size() == 4, "direct initialization appends unit parts");
    n.MarkCityNamedAsUsed("X");
    n.Reset();
    check(n.unit_parts.size() == 2 && n.used.empty() && n.skip_continent_searches, "reset reinitializes");
    n.MarkCityNamedAsUsed("X");
    n.Uninitialize();
    check(n.unit_parts.empty() && n.used.empty() && !n.skip_continent_searches &&
          !f.gameplay.calls && !f.map_rng.calls, "uninitialize clears both vectors and flag");
}

void usage() {
    Fixture f;
    auto& n = f.names;
    for (auto key : {"X", "Y", "X", "", ""}) n.MarkCityNamedAsUsed(key);
    check(n.used == Names{"X", "Y", "", ""} && n.CityNameWasUsed("X") &&
          !n.CityNameWasUsed("x") && !n.CityNameWasUsed(""), "empty keys never test used");
    Names candidates{"X", "X", "x", "", "X", "x"};
    n.RemoveDuplicates(candidates);
    check(candidates == Names{"X", "X", "x", "", "X", "x"}, "unique slot addresses preserve equal keys");
    n.RemoveCityNamesInUse(candidates);
    check(candidates == Names{"x", "", "x"}, "filter every used key in order");
    n.used.push_back("X");
    n.MarkCityNamedAsUnused("");
    n.MarkCityNamedAsUnused("missing");
    n.MarkCityNamedAsUnused("X");
    check(n.used == Names{"Y", "", "", "X"} && !f.gameplay.calls, "release first match only");
}

void catalog_queries() {
    Fixture f;
    auto& n = f.names;
    std::string name = "unchanged";
    check(!n.FindCapitalCityName(false, "A", "L", name) && !n.FindCapitalCityName(true, {}, "L", name) &&
          !n.FindCapitalCityName(true, "A", "", name) && name == "unchanged", "capital guards");
    check(n.FindCapitalCityName(true, "A", "L", name) && name == "Capital" && n.used.empty(),
          "leader-specific capital leaves usage to caller");
    check(n.FindCapitalCityName(true, "A", "Empty", name) && name == "First" &&
          n.FindCapitalCityName(true, "A", "Missing", name) && name == "First", "first civilization row");
    n.MarkCityNamedAsUsed("Capital");
    check(!n.FindCapitalCityName(true, "A", "L", name) && name == "First", "used leader capital rejects");
    check(n.FindCapitalCityName(true, "Unknown", "L", name) && name.empty(), "empty result accepted");
    Names list{"existing"};
    n.GetPossibleCityNames("A", "L", "West", list);
    check(list == Names{"existing", "Any A", "West", "Any", "East A", "Any A"}, "three ordered passes");
    list.clear();
    n.GetPossibleCityNames({}, {}, {}, list);
    check(list == Names{"Any"}, "SQL null parameters do not match by equality");
    f.rows.cities = {{"A", {}, {}, "One"}, {{}, {}, {}, "Any"}, {"A", "Other", {}, "Other"}};
    n.Reset();
    list.clear();
    n.GetPossibleCityNames("A", "L", {}, list);
    check(list == Names{"One"} && !f.gameplay.calls, "no continent data skips both special queries");
}

void fallback() {
    Fixture f;
    auto& n = f.names;
    check(n.CanUseUnusedCivilizationCityNames(), "unused civilizations enabled");
    std::string name;
    for (auto expected : {"Other", "West", "B1", "C1", "East A", "Any A", "Any"}) {
        check(n.GetFirstUnusedCivilizationCityName("West", name) && name == expected &&
              !n.CityNameWasUsed(name), "continent, absent civilizations in definition order, global");
        n.MarkCityNamedAsUsed(name);
    }
    check(!n.GetFirstUnusedCivilizationCityName({}, name) && name == "Any" && !f.gameplay.calls,
          "exhaustion preserves output and RNG");
}

void weighted() {
    Fixture f;
    auto& n = f.names;
    std::string name = "unchanged";
    Names list{"a", "b", "c", "d"};
    check(!n.PickWeightedRandomName({}, name) && !n.PickWeightedRandomName(list, 0, name) &&
          !n.PickWeightedRandomName(list, -1, name) && name == "unchanged" &&
          list.size() == 4 && !f.gameplay.calls, "empty and disabled draws");
    check(n.PickWeightedRandomName(list, 3, name) && list == Names{"a", "b", "c"} &&
          name == "b" && f.gameplay.calls == 1 && f.gameplay.seed == 3310558080u, "4 of 6");
    f.gameplay.Initialize(2);
    check(n.PickWeightedRandomName(list, name) && name == "b" && f.gameplay.seed == 2207042835u,
          "3 of 6 crosses first boundary");
    check(n.PickWeightedRandomName(list, 1, name) && name == "a" && list.size() == 1 &&
          f.gameplay.calls == 2, "singleton draws");
    list.assign(362, "later");
    list.front() = "first";
    f.gameplay.Initialize(3);
    check(n.PickWeightedRandomName(list, name) && name == "first" && f.gameplay.calls == 1 &&
          !f.map_rng.calls, "65703 narrows to a 167-wide draw");
}

void generate() {
    Fixture f;
    auto& n = f.names;
    std::string name;
    check(n.GenerateCityName("A", "L", {}, true, 1, name) && name == "Capital" &&
          n.CityNameWasUsed(name) && !f.gameplay.calls, "reserve capital without drawing");
    f.cities.plots.at(f.p->index).continent = 1;
    n.GenerateCityName(0, true, f.p->location, name);
    check(name == "Any A" && n.CityNameWasUsed(name) && f.gameplay.calls == 1,
          "used capital falls through with live continent and depth one");
    check(n.GenerateCityName("A", "L", {}, false, 0, name) && name == "B1" &&
          n.CityNameWasUsed(name) && f.gameplay.calls == 1, "disabled random uses fallback");
    f.rows.civilizations.clear();
    f.rows.cities.clear();
    for (int i = 0; i < 12; ++i) f.rows.cities.push_back({"A", {}, {}, std::to_string(i)});
    n.Reset();
    f.gameplay.Initialize(3);
    n.GenerateCityName(0, false, initialization::invalid, name);
    check(name == "5" && f.gameplay.calls == 1, "missing definition defaults to depth ten");
    f.rows.cities.clear();
    check(!n.GenerateCityName("A", "L", {}, false, 10, name) && name == "5", "failed internal generation");
    n.GenerateCityName(0, false, initialization::invalid, name);
    check(name == "LOC_CITY_NAME_BLANK" && !n.CityNameWasUsed(name) && f.gameplay.calls == 1 &&
          !f.map_rng.calls, "exhaustion returns unreserved blank key");
}

void archived_catalog(const char* path, const char* before) {
    Fixture f;
    f.rows = components::LoadNameCatalog(rules::Catalog(path));
    f.names.Reset();
    std::ifstream random(before, std::ios::binary);
    f.gameplay.Read(random);
    check(random.good(), "missing gameplay random state");
    const auto start = f.gameplay.calls;
    auto& slot = f.config.slots[0];
    slot.SetCivilizationTypeName("CIVILIZATION_AMERICA");
    slot.SetLeaderTypeName("LEADER_T_ROOSEVELT");
    std::string name;
    f.names.GenerateCityName(0, true, f.p->location, name);
    check(f.gameplay.calls == start && f.names.unit_parts.size() == 620 &&
          f.rows.cities.size() == 875 && f.names.skip_continent_searches, "archived capital and rows");
    std::cout << name << '\n';
    f.names.GenerateCityName(0, false, f.p->location, name);
    check(f.gameplay.calls == start + 1 && !f.map_rng.calls, "one draw to name the second city");
    std::cout << name << '\n' << f.gameplay.calls << ' ' << f.gameplay.seed << '\n';
}
} // namespace

int main(int argc, char** argv) {
    try {
        lifecycle();
        usage();
        catalog_queries();
        fallback();
        weighted();
        generate();
        if (argc == 3) archived_catalog(argv[1], argv[2]);
        else if (argc != 1) throw std::invalid_argument("expected catalog and random stream");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::NameManager
// XP2 test 0x2a02570
void test_0x2a02570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a02570";
}
// XP2 test 0x2a025b0
void test_0x2a025b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a025b0";
}
// XP2 test 0x29ff870
void test_0x29ff870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ff870";
}
// XP2 test 0x29ff890
void test_0x29ff890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ff890";
}
// XP2 test 0x29ff8b0
void test_0x29ff8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ff8b0";
}
// XP2 test 0x29ff930
void test_0x29ff930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ff930";
}
// XP2 test 0x2a00c30
void test_0x2a00c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a00c30";
}
// XP2 test 0x2a00d20
void test_0x2a00d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a00d20";
}
// XP2 test 0x2a00da0
void test_0x2a00da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a00da0";
}
// XP2 test 0x2a00eb0
void test_0x2a00eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a00eb0";
}
// XP2 test 0x2a01040
void test_0x2a01040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a01040";
}
#endif // XP2 scaffold
