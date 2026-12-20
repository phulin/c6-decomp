#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "Collection/UnsortedUnique.hpp"
#include "String/Basic.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "ConstructionFixture.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "Serialization/UnitStream.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <sstream>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using Components::NameCatalog;
using Names = GameCore::Game::NameManager::Names;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture {
    NameCatalog rows;
    GameCore::Game::NameManager names{cities, rows};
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
    GameCore::Game::NameManager blank(f.cities, f.rows);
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
          n.unit_parts[0].first == GameCore::Utilities::MakeHash(n.unit_parts[0].second == "First" ? "Y" : "X"),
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

void unique_slots() {
    check(Collection::UnsortedUnique<String::Basic*>(nullptr, nullptr) == nullptr,
          "unallocated range has no slots");
    String::Basic keys[]{"guard", "Z", "Z", "", "A", "Z", "tail"};
    auto* first = keys + 1;
    check(Collection::UnsortedUnique(first, first) == first, "empty range returns its start");
    const auto* a = keys[1].c_str();
    const auto* b = keys[2].c_str();
    auto* end = Collection::UnsortedUnique(first, keys + 6);
    check(end == keys + 6 && keys[0] == "guard" && keys[1].c_str() == a &&
          keys[2].c_str() == b && keys[1] == "Z" && keys[2] == "Z" &&
          keys[3].IsEmpty() && keys[4] == "A" &&
          keys[5] == "Z" && keys[6] == "tail", "keep slot order and original string buffers");
}

void usage() {
    Fixture f;
    auto& n = f.names;
    for (auto key : {"X", "Y", "X", "", ""}) n.MarkCityNamedAsUsed(key);
    check(n.used == Names{"X", "Y", "", ""} && n.CityNameWasUsed("X") &&
          !n.CityNameWasUsed("x") && !n.CityNameWasUsed(""), "empty keys never test used");
    Names empty;
    n.RemoveDuplicates(empty);
    check(empty.empty(), "unallocated candidate list stays empty");
    const std::string long_key(100, 'Z');
    Names mixed{long_key, "", "short", long_key};
    n.RemoveDuplicates(mixed);
    check(mixed == Names{long_key, "", "short", long_key}, "self-swaps preserve short and long names");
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
    n.GenerateCityName(0, false, Initialization::invalid, name);
    check(name == "5" && f.gameplay.calls == 1, "missing definition defaults to depth ten");
    f.rows.cities.clear();
    check(!n.GenerateCityName("A", "L", {}, false, 10, name) && name == "5", "failed internal generation");
    n.GenerateCityName(0, false, Initialization::invalid, name);
    check(name == "LOC_CITY_NAME_BLANK" && !n.CityNameWasUsed(name) && f.gameplay.calls == 1 &&
          !f.map_rng.calls, "exhaustion returns unreserved blank key");
}

void registry() {
    Fixture f;
    Components::Context context;
    Components::Game game(context, {});
    check(!GameCore::Game::NameManager::Get(game) && !GameCore::Game::NameManager::Edit(game), "no registered manager");
    game.RegisterComponent("Earlier", [] { return nullptr; });
    GameCore::Game::NameManager::RegisterComponent(game, "NameManager", [&] {
        return GameCore::Game::NameManager::CreateComponent(f.cities, f.rows).release();
    });
    check(game.name_manager_index == 1 && game.name_manager_hash == GameCore::Utilities::MakeHash("NameManager") &&
          !GameCore::Game::NameManager::Get(game), "registered index precedes construction");
    for (auto& entry : game.m_kComponentRegistry) game.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    auto* n = GameCore::Game::NameManager::Edit(game);
    check(n && GameCore::Game::NameManager::Get(game) == n && &n->world == &f.cities && &n->catalog == &f.rows &&
          n->archive_id == 0x47ffff, "factory and accessors share live state");
    n->Initialize();
    n->MarkCityNamedAsUsed("X");
    game.live.pop_back();
    check(!GameCore::Game::NameManager::Get(game) && f.rows.cities.size() == 7, "deleting destructor leaves borrowed rows");
    std::optional<GameCore::Game::NameManager> local(std::in_place, f.cities, f.rows);
    local->used.assign(2, std::string(100, 'x'));
    local->unit_parts.emplace_back(0, std::string(100, 'y'));
    local.reset();
    check(!local.has_value(), "in-place destructor");
}

void classes() {
    Fixture f;
    auto& n = f.names;
    GameCore::Game::NameManager::Unit unit{0, 0, 5};
    const auto expect = [&](const char* prefix, const char* suffix) {
        check(n.GetUnitNamePrefix(unit) == GameCore::Utilities::MakeHash(prefix) &&
              n.GetUnitNameSuffix(unit) == GameCore::Utilities::MakeHash(suffix), "unit name categories");
    };
    expect("PREFIX_ALL", "SUFFIX_ALL");
    auto& type = f.grants.types.emplace_back();
    for (auto name : {"ROCK_BAND", "MONK", "VAMPIRE", "GIANT_DEATH_ROBOT"}) {
        type.promotion_class = std::string("PROMOTION_CLASS_") + name;
        const std::string tag = type.promotion_class == "PROMOTION_CLASS_GIANT_DEATH_ROBOT" ? "GDR" : name;
        expect(("PREFIX_" + tag).c_str(), ("SUFFIX_" + tag).c_str());
    }
    type.domain = 0;
    expect("PREFIX_GDR", "SUFFIX_NAVAL");
    type.domain = 1;
    expect("PREFIX_GDR", "SUFFIX_AIR");
    type.domain = 4;
    expect("PREFIX_GDR", "SUFFIX_ALL");
    type.domain = 2;
    for (auto name : {"LIGHT_CAVALRY", "HEAVY_CAVALRY", "SIEGE", "RANGED", "RECON", "MELEE"}) {
        type.promotion_class = std::string("PROMOTION_CLASS_") + name;
        const std::string_view tag(name);
        expect("PREFIX_ALL", tag.ends_with("CAVALRY") ? "SUFFIX_CAVALRY" :
               tag == "RECON" ? "SUFFIX_RECON" : tag == "MELEE" ? "SUFFIX_ALL" : "SUFFIX_RANGED");
    }
    check(!f.gameplay.calls, "classification does not draw");
}

void parts() {
    Fixture f;
    auto& n = f.names;
    GameCore::Game::NameManager::Unit unit{0, 0, 5};
    f.rows.unit_names = {{"PREFIX_ALL", "P"}, {"SUFFIX_ALL", "S"}, {"PREFIX_ALL", "P"},
                         {"PREFIX_ALL", "Q"}, {"SUFFIX_ALL", "T"}};
    n.Reset();
    n.MarkCityNamedAsUsed("P");
    const auto p = n.GetUnitNamePrefix(unit), s = n.GetUnitNameSuffix(unit);
    std::vector<int> bounds;
    const auto roll = [&](std::uint16_t count, const char* tag) {
        check(std::string_view(tag) == "NameManager::GetUnitNamePart", "native roll label");
        bounds.push_back(count);
        return f.game.GetRandNum(count);
    };
    std::string out = "old";
    check(!n.GetUnitNamePart(unit, 0, out, roll) && !n.GenerateUnitName(unit, 0, s, out, roll) &&
          out == "old" && bounds.empty(), "missing prefix stops before suffix");
    check(!n.GenerateUnitName(unit, p, 0, out, roll) && out == "old" && bounds == std::vector{3} &&
          f.gameplay.seed == 3310558080u, "missing suffix retains prefix draw");
    check(n.GenerateUnitName(unit, out, roll) && out == "{LOC_UNITNAME_BASE_TEMPLATE << {P} << {S}}" &&
          bounds == std::vector{3, 3, 2} && f.gameplay.calls == 3 && f.gameplay.seed == 679304702u &&
          n.used == Names{"P"}, "duplicate parts survive and city usage is independent");
    f.grants.types.emplace_back().promotion_class = "PROMOTION_CLASS_ROCK_BAND";
    check(!n.GenerateUnitName(unit, out, roll) && f.gameplay.calls == 3, "no fallback on missing band keys");
    check(n.GenerateUnitName(unit, p, s, out, roll) && out == "{LOC_BANDNAME_BASE_TEMPLATE << {P} << {T}}" &&
          f.gameplay.calls == 5, "unit selects template even with overridden categories");
    n.unit_parts.assign(65536, {p, "only"});
    check(!n.GetUnitNamePart(unit, p, out, roll) && f.gameplay.calls == 5, "zero after narrowing");
    n.unit_parts.emplace_back(p, "outside");
    check(n.GetUnitNamePart(unit, p, out, roll) && out == "only" && bounds.back() == 1 &&
          f.gameplay.calls == 6 && !f.map_rng.calls, "narrow count before draw");
    n.unit_parts = {{1, "low"}, {0x80000000u, "Z"}, {0x80000000u, "A"}, {UINT32_MAX, "high"}};
    check(!n.GetUnitNamePart(unit, 0x7fffffffu, out, roll) && f.gameplay.calls == 6 &&
          n.GetUnitNamePart(unit, 0x80000000u, out, roll) && bounds.back() == 2 &&
          f.gameplay.calls == 7, "unsigned key comparison ignores part text across the sign bit");
}

void veteran() {
    Fixture f;
    GameCore::Game::NameManager::Unit unit{0, 0, 5};
    f.grants.types.emplace_back().promotion_class = "PROMOTION_CLASS_ROCK_BAND";
    f.rows.unit_names = {{"PREFIX_ROCK_BAND", "LIVE"}};
    f.names.Reset();
    PlayerPromotions player{f.gameplay, 1, {}, {}};
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{unit, unit.health, player, ready, notify};
    const std::string expected = "{LOC_BANDNAME_BASE_TEMPLATE << {LIVE} << {SHOW}}";
    int reports = 0;
    xp.report = [&](std::uint32_t event, int id) {
        check(event == 0xa479f83f && id == -1 && unit.veteran_name == expected &&
              unit.citizen_name == -1, "experience reports after the assignment");
        ++reports;
    };
    unit.citizen_name = 0;
    check(!f.names.NameUnnamedVeteran(xp) && !f.gameplay.calls, "existing citizen key");
    unit.citizen_name = -1;
    check(!f.names.NameUnnamedVeteran(xp) && f.gameplay.calls == 1 && !reports &&
          unit.veteran_name.empty(), "failed generation does not publish");
    f.rows.unit_names.emplace_back("SUFFIX_ROCK_BAND", "SHOW");
    f.names.Reset();
    check(f.names.NameUnnamedVeteran(xp) && reports == 1 && f.gameplay.calls == 3, "two singleton draws");
    UnitOperations::Definitions defs({});
    UnitOperations::Registry registry(defs);
    Initialization::UnitStreamTypes types;
    Initialization::UnitStream stream{f.grants, registry, types};
    std::stringstream data;
    stream.WriteExperience(data, xp);
    xp.Reset();
    stream.ReadExperience(data, xp);
    check(data.good() && unit.veteran_name == expected && unit.citizen_name == -1 &&
          !f.names.NameUnnamedVeteran(xp) && reports == 1 && f.gameplay.calls == 3 && !f.map_rng.calls,
          "restored localization expression prevents repeat naming");
}

void archived_catalog(const char* path, const char* before) {
    Fixture f;
    f.rows = Components::LoadNameCatalog(Rules::Catalog(path));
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

    // Separate synthetic draws on the recorded catalog. No unit names were captured.
    auto& type = f.grants.types.emplace_back();
    GameCore::Game::NameManager::Unit unit{0, 0, 1};
    f.gameplay.Initialize(3);
    for (auto tag : {"PROMOTION_CLASS_RECON", "PROMOTION_CLASS_ROCK_BAND"}) {
        type.promotion_class = tag;
        check(f.names.GenerateUnitName(unit, name, [&](std::uint16_t bound, const char*) {
            return f.game.GetRandNum(bound);
        }), "stock unit name");
        check(name == (type.promotion_class == "PROMOTION_CLASS_RECON"
            ? "{LOC_UNITNAME_BASE_TEMPLATE << {LOC_UNITNAME_PREFIX_SCREAMING} << {LOC_UNITNAME_SUFFIX_APES}}"
            : "{LOC_BANDNAME_BASE_TEMPLATE << {LOC_UNITNAME_ROCK_BAND_PREFIX_ENLIGHTENED} << "
              "{LOC_UNITNAME_ROCK_BAND_SUFFIX_HUNTED}}"), "stock ASL name part order");
    }
    check(f.gameplay.calls == 4 && f.gameplay.seed == 2692258143u, "stock unit draws");
}
} // namespace

int main(int argc, char** argv) {
    try {
        lifecycle();
        registry();
        classes();
        parts();
        veteran();
        unique_slots();
        usage();
        catalog_queries();
        fallback();
        ::weighted();
        generate();
        if (argc == 3) archived_catalog(argv[1], argv[2]);
        else if (argc != 1) throw std::invalid_argument("expected catalog and random stream");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
