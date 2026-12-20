#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "Serialization/CityStream.hpp"
#include "GameEffects/Effects/BuildingOverrides.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/PropertyStream.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace Simulation;
using Id = std::int32_t;
using Hash = std::uint32_t;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

std::string words(std::initializer_list<Hash> values) {
    std::string bytes;
    for (auto word : values)
        for (int i = 0; i < 4; ++i) bytes.push_back(char(word >> (i * 8)));
    return bytes;
}

constexpr Hash buildings[]{0x874bf3a0, 0xd26a83b4}, units[]{0xd0649d28};
constexpr Hash districts[]{0x71d9cd60}, projects[]{0x81654321}, features[]{0xb1234567};
constexpr Hash yields[]{0x24f057ec, 0xbb19ce0a, 0xb761634a, 0x3a81f8ab, 0xeb3f55e8, 0x7f0f8e76};
constexpr Hash terrain[]{0x81234567}, resources[]{0x83456789}, improvements[]{0x84567890};
constexpr Hash religions[]{0x85678901}, eras[]{0x86789012}, persons[]{0x87890123}, happy[]{0x88901234};
const Simulation::Map::LiveCityMap map(44, 26, true, false);
constexpr Hash levels[]{0xaabbccdd, 0xaabbccde, 0xaabbccdf, 0x97585242};
const CityStream codec{{map, {buildings}, {units}, {districts}, {projects}, features},
                       yields, terrain, resources, improvements, religions, eras, persons, happy, levels};

struct Fixture {
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    GameCore::Player::Religion owner{0};
    GameCore::City::Instance r{{0, 65536}, owner};
    CityTransfer::State transfer{};
    Relics::Buildings works{r.identity, r.buildings};
    CityStream::State state{r, transfer, works};

    Fixture() {
        defs.yields = {{0x24f057ec}, {0xbb19ce0a}, {0xb761634a},
                       {0x3a81f8ab}, {0xeb3f55e8}, {0x7f0f8e76}};
        defs.terrains = PlotRows::terrains({{0x81234567}});
        defs.terrain_changes = {{0x81234567, {PlotYield::food, 2}}};
        for (auto& plot : rules.plots) plot.terrain = 0;
        transfer.activation.owner = 0;
        r.yields.emplace(CityYields{r.city, r.citizens, r.queue, rules, r.plot_state});
        r.yields->gold = &r.gold;
        r.yields->religion = &r.faith;
        r.gold.rates = &*r.yields;
        r.per_unit = r.per_building = r.per_wonder = r.per_terrain_class = r.plot_state.per_flood =
            std::vector<Id>(6);
        r.queue.Reset({2, 1, 1, 1, 1});
        r.citizens.Initialize(r, 6);
        r.buildings.entries.resize(2);
        r.gold.unit_discount = r.gold.unit_faith = r.gold.district_discount = r.gold.terrain_modifiers = {0};
        r.gold.building_discount = r.gold.building_faith = {0, 0};
        r.resources.by_count.values.resize(6);
        r.resources.by_type.values.resize(6);
        r.resources.terrain_modifiers = r.resources.specific_modifiers = {0};
        r.identity.location = {18, 11};
        r.identity.original_owner = r.identity.owner_before_occupation = 0;
        r.city.population = 1;
    }
};

std::string save(const auto& row, const CityStream& stream = codec) {
    std::ostringstream out;
    check(&stream.Write(out, row) == &out, "writer stream identity");
    return out.str();
}

void load(const std::string& bytes, auto& row, const CityStream& stream = codec) {
    std::istringstream in(bytes + "!");
    check(&stream.Read(in, row) == &in && in.get() == '!', "reader stream identity and alignment");
}

template<class Error = std::runtime_error>
void rejects(auto operation, const char* message) {
    try { operation(); } catch (const Error&) { return; }
    throw std::runtime_error(message);
}

void string_fields() {
    std::string copy = "keep";
    load(words({0}), copy);
    check(copy == "keep", "zero length leaves destination untouched");
    for (std::size_t n : {3, 2048, 2049}) {
        std::string bytes(n, 'x');
        bytes[1] = '\0';
        bytes.back() = char(0xc2);
        check(save(bytes) == words({Hash(n)}) + bytes, "counted city bytes");
        load(save(bytes), copy);
        check(copy == bytes, "short and long city byte strings");
    }
    const auto before = copy;
    std::istringstream short_body(words({UINT32_MAX}) + "x");
    rejects([&] { codec.Read(short_body, copy); }, "short city string");
    check(copy == before, "string assigned after full read");
    std::ostringstream failed;
    failed.setstate(std::ios::badbit);
    rejects([&] { codec.Write(failed, copy); }, "failed string output");
}

void building_names() {
    SavedText source{"Hall", {{std::monostate{}}, {Id(-7)}, {std::int64_t(-2), "amount"},
                              {Hash(0x7fc00021)}, {std::uint64_t(0xfff8000012345678ULL)},
                              {SavedText{"Hero"}, "name"}}};
    const auto prefix = words({UINT32_MAX}) + '\1';
    const auto text = prefix + words({4}) + "Hall" + std::string("\6\0\1", 3) + words({Hash(-7)}) +
        '\2' + words({Hash(-2), UINT32_MAX}) + '\3' + words({0x7fc00021}) +
        '\4' + words({0x12345678, 0xfff80000}) + '\5' + prefix + words({4}) + "Hero" +
        std::string("\0\0\2", 3) + words({2}) + '\1' + words({6}) + "amount" +
        words({5}) + '\1' + words({4}) + "name";
    check(save(source) == text, "current text prefix, argument widths, nested and named arguments");
    SavedText copy;
    load(text, copy);
    check(copy.key == "Hall" && copy.arguments.size() == 6 &&
          std::get<std::int64_t>(copy.arguments[2].value) == -2 && copy.arguments[2].name == "amount" &&
          std::get<SavedText>(copy.arguments[5].value).key == "Hero" && save(copy) == text, "argument bits");

    const BuildingName first{0, source}, second{1, {}};
    const auto row = words({10, buildings[0]}) + text;
    const auto empty = words({10, buildings[1]}) + prefix + std::string(6, '\0');
    check(save(first) == row && save(second) == empty, "version, building hash, saved override");
    BuildingName decoded;
    load(row, decoded);
    check(decoded.building == 0 && save(decoded.text) == text, "read building name");
    const std::vector<BuildingName> names{first, second, first};
    const auto list = words({3}) + row + empty + row;
    check(save(names) == list, "name sequence retains duplicates");
    std::vector<BuildingName> restored{second};
    load(list, restored);
    check(restored.size() == 3 && save(restored) == list, "name sequence replaces existing list");

    Fixture a, b;
    a.r.buildings.names = names;
    a.r.buildings.entries[1].location = 502;
    std::stringstream buildings_bytes;
    check(&codec.WriteBuildings(buildings_bytes, a.state) == &buildings_bytes &&
          buildings_bytes.str().ends_with(list), "building override vector follows feature adjustments");
    auto reduced = codec;
    reduced.production.buildings.rows = std::span{buildings}.last(1);
    check(&reduced.ReadBuildings(buildings_bytes, b.state) == &buildings_bytes &&
          buildings_bytes.peek() == EOF && b.r.buildings.names.size() == 3 &&
          b.r.buildings.names[0].building == -1 && b.r.buildings.names[1].building == 0 &&
          b.r.buildings.names[2].building == -1, "name references remap without filtering missing types");
    const auto full = save(a.state);
    load(full, b.state);
    std::string key;
    check(save(b.state) == full && CityTransfer::GetBuildingNameOverride(b.r.buildings, 0, key) &&
          key == "Hall", "restored override visible to building replacement");
    CityTransfer::SetBuildingNameOverride(b.r.buildings, 0, "updated");
    check(b.r.buildings.names.back().text.arguments.empty() && save(b.r.buildings.names.front()) == row,
          "replacing last duplicate clears only its arguments");

    for (std::size_t i = 0; i < list.size(); ++i) {
        std::istringstream short_list(list.substr(0, i));
        rejects([&] { codec.Read(short_list, restored); }, "truncated override sequence");
    }
    check(restored.size() == 3 && restored.back().building == 0, "append before reading nested name");
    for (auto invalid : {prefix + words({0}) + "\1\6", prefix + words({0}) +
                         std::string("\0\1", 2) + words({1}) + '\1', words({UINT32_MAX}) + '\2'}) {
        std::istringstream in(invalid);
        rejects([&] { codec.Read(in, copy); }, "malformed text argument or format");
    }
    SavedText nested;
    auto* next = &nested;
    for (int i = 0; i < 64; ++i)
        next = &next->arguments.emplace_back().value.emplace<SavedText>();
    auto at_limit = save(nested);
    load(at_limit, copy);
    check(save(copy) == at_limit, "bounded name recursion");
    next->arguments.emplace_back().value.emplace<SavedText>();
    rejects<std::invalid_argument>([&] { save(nested); }, "excessive output nesting");
    std::istringstream too_deep(prefix + words({0}) + "\1\5" + at_limit + '\0');
    rejects([&] { codec.Read(too_deep, copy); }, "excessive input nesting");
    a.r.buildings.names[0].text.arguments.resize(256);
    rejects<std::invalid_argument>([&] { save(a.r.buildings.names.front()); }, "bad name row");
    rejects<std::invalid_argument>([&] { save(a.r.buildings.names); }, "bad name sequence");
    std::istringstream missing_text(words({10, buildings[1]}));
    rejects([&] { codec.Read(missing_text, decoded); }, "missing text in building name");
    check(decoded.building == 1, "building reference precedes failed text read");
    std::ostringstream out;
    rejects<std::invalid_argument>([&] { codec.WriteBuildings(out, a.state); }, "argument count overflow");
    rejects<std::invalid_argument>([&] { save(a.state); }, "city propagates invalid building override");
    const auto short_record = buildings_bytes.str().substr(0, buildings_bytes.str().size() - 1);
    std::istringstream in(short_record);
    rejects([&] { codec.ReadBuildings(in, b.state); }, "truncated building override");
    check(b.r.buildings.entries[1].location == 502 && b.r.buildings.names.size() == 3,
          "previous fields remain after failed building read");
}

GameCore::City::DynamicAdjacencyBonus adjacencyRow() {
    GameCore::City::DynamicAdjacencyBonus row;
    row.m_eDistrict = GameCore::DistrictTypes(0);
    row.m_eTerrainType = GameCore::TerrainTypes(0);
    row.m_eFeatureType = GameCore::FeatureTypes(0);
    row.m_eImprovementType = GameCore::ImprovementTypes(0);
    row.m_bRiver = true;
    row.m_bAdjacentDistrict = false;
    row.m_iAppeal = -1;
    row.m_eYield = GameCore::YieldTypes(5);
    row.m_iTilesRequired = 2;
    row.m_iAmount = 3;
    return row;
}

void modifier_rows() {
    auto dynamic = adjacencyRow();
    GameCore::City::DynamicAdjacencyBonus copy;
    const auto bytes = save(dynamic);
    check(bytes == words({51, districts[0], features[0], terrain[0], improvements[0]}) +
          std::string("\1\0", 2) + words({UINT32_MAX, yields[5], 2, 3, 0}), "adjacency field order");
    load(bytes, copy);
    check(copy.m_eFeatureType == GameCore::FeatureTypes(0) && copy.m_eImprovementType == GameCore::ImprovementTypes(0)
          && copy.m_bRiver && copy.m_eYield == GameCore::YieldTypes(5)
          && copy.m_iTilesRequired == 2 && copy.m_iAmount == 3, "read adjacency");
    const std::string text("A\0B", 3);
    dynamic.m_szDescription.Assign(text.data(), text.size());
    const auto described = bytes.substr(0, bytes.size() - 4) + words({3}) + text;
    check(save(dynamic) == described, "adjacency carries counted description bytes");
    load(described, copy);
    check(save(copy) == described && copy.MatchesDynamic(GameCore::DistrictTypes(0), GameCore::TerrainTypes(0),
          GameCore::FeatureTypes(0), true, -1, false, GameCore::YieldTypes(5)), "saved text excluded from matching");
    load(bytes, copy);
    check(save(copy) == described, "empty bonus description retains the previous bytes");
    std::istringstream truncated(described.substr(0, described.size() - 1));
    rejects([&] { codec.Read(truncated, copy); }, "truncated adjacency description");
    std::ostringstream failed;
    failed.setstate(std::ios::badbit);
    rejects([&] { codec.Write(failed, dynamic); }, "failed adjacency output");
    load(words({14, districts[0], features[0], terrain[0]}) + '\1' + words({3, 4, 0}), copy);
    check(copy.m_eImprovementType == GameCore::ImprovementTypes(-1) && !copy.m_bRiver
          && copy.m_bAdjacentDistrict && copy.m_iAppeal == -1 && copy.m_iTilesRequired == 1
          && copy.m_eYield == GameCore::YieldTypes(3), "old adjacency raw yield");
    GameCore::City::YieldPerTerrainType t;
    t.m_eTerrainType = GameCore::TerrainTypes(0);
    t.m_eYieldType = GameCore::YieldTypes(4);
    t.m_xAmount.SetRaw(-2);
    check(save(t) == words({51, terrain[0], yields[4], Hash(-2)}), "terrain yield hashes");
    load(words({50, terrain[0], yields[3], 53}), t);
    check(t.m_eYieldType == GameCore::YieldTypes(3) && t.m_xAmount.GetRaw() == 53, "terrain Q8");
    load(words({49}), t);
    check(t.Matches(GameCore::TerrainTypes(-1), GameCore::YieldTypes(-1), {}), "old terrain defaults");
    HappinessYield h{Happiness::Revolt, 4, 15, 0, 21};
    check(save(h) == words({0, persons[0], 4, 15, 21}), "raw happiness, class hash");
    load(words({happy[0], UINT32_MAX, 3, 5, 7}), h);
    check(h.happiness == Happiness::Revolt && h.person_class == -1 && h.yield == 3 && h.points == 7,
          "happiness reader also accepts hash");
    PlotYield::TerrainModifier a{0, 0, {3, 11}};
    check(save(a) == words({terrain[0], improvements[0], 3, 11}), "terrain modifier");
    load(words({terrain[0], UINT32_MAX, 4, 9}), a);
    check(a.improvement == -1 && a.change.amount == 9, "terrain null improvement");
    PlotYield::CityState::ValidTerrain valid{0, 0};
    check(save(valid) == words({terrain[0], improvements[0]}), "valid terrain");
    load(words({UINT32_MAX, improvements[0]}), valid);
    check(valid.terrain == -1 && valid.improvement == 0, "valid improvement");
    PlotYield::TerrainClassModifier m{0, {2, 15}};
    check(save(m) == words({improvements[0], 2, 15}), "class modifier");
    load(words({improvements[0], 3, 9}), m);
    check(m.change.yield == 3 && m.change.amount == 9, "class change");
}

void array_fields() {
    using namespace MessageStream;
    auto verify = []<class T>(T a, T b, const std::string& payload) {
        const T values[]{a, b};
        std::ostringstream out;
        check(WriteArray(out, values) && out.str() == words({2}) + payload, "raw array byte order");
        T dest[]{b, a, b};
        std::istringstream in(out.str() + out.str() + words({0, 123}));
        check(ReadArray(in, dest) == 2 && dest[0] == a && dest[1] == b && dest[2] == b,
              "short saved array preserves destination suffix");
        dest[0] = b;
        dest[1] = a;
        check(ReadArray(in, std::span<T>(dest, 1)) == 2 && dest[0] == a && dest[1] == a &&
              ReadArray(in, dest) == 0 && dest[0] == a && in.peek() == 123, "long saved array skips tail");
        std::istringstream truncated(out.str().substr(0, out.str().size() - 1));
        bool failed = false;
        try { ReadArray(truncated, std::span<T>{}); } catch (const std::runtime_error&) { failed = true; }
        check(failed, "short discarded payload fails");
    };
    verify(0xf1234567u, 0u, words({0xf1234567, 0}));
    verify(-3, 7, words({Hash(-3), 7}));
    verify(std::uint16_t(0x9876), std::uint16_t(0x4321), words({0x43219876}));
    verify(std::int16_t(-2), std::int16_t(5), words({0x0005fffe}));
    verify(false, true, std::string("\0\1", 2));
}

void economy() {
    Fixture a, b;
    a.r.districts.ids = {0x20001, 0x10004};
    auto bytes = save(a.r.districts);
    check(bytes == words({4, 2, 0x20001, 0x10004, 0}), "district count and extra");
    load(bytes, b.r.districts);
    check(a.r.districts.ids == b.r.districts.ids, "district IDs preserve order");
    a.r.districts.SetExtraDistricts(-3);
    bytes = save(a.r.districts);
    load(bytes, b.r.districts);
    check(bytes == words({4, 2, 0x20001, 0x10004, Hash(-3)}) &&
          b.r.districts.GetExtraDistricts() == -3 && save(b.r.districts) == bytes,
          "signed district allowance round trips without a production manager");
    auto& c = a.r.citizens;
    c.plots[8] = {1, 3};
    c.unassigned = 2;
    c.assigned = 4;
    c.focus[2].favored = c.focus[1].disfavored = true;
    bytes = save(c);
    auto& loaded = b.r.citizens;
    load(bytes, loaded);
    check(loaded.assigned == 4 && loaded.unassigned == 2 && loaded.focus[2].favored &&
          loaded.focus[1].disfavored && loaded.plots[8].forced == 3 && !loaded.pending_post_load,
          "workers, locks and focus");
    loaded.plots.resize(4);
    c.plots[1] = {-3, 7};
    load(save(c), loaded);
    check(loaded.plots.size() == 4 && loaded.plots[1].ordinary == -3 && loaded.plots[1].forced == 7 &&
          loaded.focus[2].favored && loaded.assigned == 4, "larger saved worker arrays leave focus aligned");
    loaded.plots[3] = {42, 31};
    c.plots.resize(2);
    load(save(c), loaded);
    check(loaded.plots[3].ordinary == 42 && loaded.plots[3].forced == 31 && loaded.unassigned == 2,
          "short worker arrays preserve existing counts");
    bytes[0] = 1;
    bytes.pop_back();
    load(bytes, loaded);
    check(loaded.pending_post_load, "v1 schedules appeal update");
    auto& g = a.r.gold;
    g.unit_discount = {-7};
    g.building_faith = {0, 9};
    g.siphoned_gold = -21;
    g.purchase_districts = true;
    g.gold_per_citizen = 5;
    auto reversed = codec;
    constexpr Hash swapped[]{buildings[1], buildings[0]};
    reversed.production.buildings.rows = swapped;
    load(save(g), b.r.gold, reversed);
    check(b.r.gold.building_faith[0] == 9 && b.r.gold.unit_discount[0] == -7 &&
          b.r.gold.siphoned_gold == -21 && b.r.gold.purchase_districts && b.r.gold.gold_per_citizen == 5,
          "purchase rows remap by hash");
    std::istringstream old_gold(words({5, 1, 1, 2, 2, 3, 4, 5, 1}) + '\1' + words({1}) + '\0');
    codec.Read(old_gold, b.r.gold);
    check(b.r.gold.siphoned_gold == 5 && !b.r.gold.purchase_districts && !b.r.gold.gold_per_citizen &&
          old_gold.peek() == EOF, "legacy cost and discarded faith lists");
    auto& r = a.r.resources;
    r.by_count.values[2] = -20;
    r.by_type.values[1] = 31;
    r.specific_modifiers = {-1};
    a.r.growth.amenities.extra_per_local_luxury = 4;
    std::stringstream resource;
    codec.WriteResources(resource, a.r);
    check(resource.str().starts_with(words({10, 0x20000, 65536, 0})), "resource parent ID precedes yield tables");
    codec.ReadResources(resource, b.r);
    check(b.r.resources.by_count.values[2] == -20 && b.r.resources.by_type.values[1] == 31 &&
          b.r.resources.specific_modifiers[0] == -1 && b.r.growth.amenities.extra_per_local_luxury == 4 &&
          b.r.resources.parent == &b.r, "local resource owner and bonuses");
    b.r.resources.ChangeExtraAmenityModifier(3);
    check(b.r.growth.amenities.extra_per_local_luxury == 7 && a.r.growth.amenities.extra_per_local_luxury == 4,
          "loaded resource modifier updates only the restored city");
}

void culture() {
    Tourism::Modifier m{0, 3, true, false, 5, -17};
    const auto bytes = save(m);
    check(bytes == words({17, improvements[0], 3}) + std::string("\1\0", 2) + words({5, Hash(-17)}),
          "tourism flags");
    load(words({10, improvements[0], 2}) + '\1' + words({9}), m);
    check(m.wonder && !m.religious && m.source == 0 && m.percent == 9, "legacy tourism");
    GameCore::City::Culture::GreatWorkYield w{1, 4, 20, 9};
    check(save(w) == words({17, 1, 4, 20, 9}), "work yield fields");
    load(words({6, 2, 23}), w);
    check(w.object == 2 && w.yield == 0 && !w.change && w.percent == 23, "old work uses food");
    Fixture a, b;
    std::istringstream old(words({2, 1024, 5, 6, 21}) + '\1' + words({eras[0], 50}));
    codec.ReadCulture(old, b.state);
    check(b.r.turn.culture.min_era == 0 && b.r.turn.culture.enhanced_percent == 50 &&
          old.peek() == EOF, "v2 discards one integer and one flag");
    auto& c = a.r.turn.culture;
    c.great_work_yields = {w};
    c.min_era = 0;
    c.next_plot = 77;
    c.no_expansion = true;
    c.expended_person_tiles = -8;
    c.plots_from_culture = 3;
    c.plots_acquired = 11;
    a.r.EditCulture().ChangeLoyaltyFromGreatWorksCitizen(2);
    c.tourism_modifiers = {m, {0, 2, false, true, -5, 37}};
    c.improvement_percent = -10;
    c.park_percent = 20;
    c.green_percent = 30;
    c.per_feature = 4;
    std::stringstream out;
    codec.WriteCulture(out, a.state);
    check(out.str().starts_with(words({17, 0, 11, 0, eras[0]})), "minimum era hash");
    codec.ReadCulture(out, b.state);
    GameCore::Random rng;
    BorderExpansion border{map, rng, true, true, true, 10, 4, 1.0f};
    check(b.r.turn.culture.plots_acquired == 11 &&
          b.r.turn.culture.GetCultureCostNextPlot(border, Economic{100}) == 22,
          "cost after reload uses only plots acquired by culture");
    check(b.r.turn.culture.great_work_yields == c.great_work_yields && b.r.turn.culture.next_plot == 77 &&
          b.r.turn.culture.no_expansion && b.r.turn.culture.plots_from_culture == 3 &&
          b.r.turn.culture.expended_person_tiles == -8 && b.r.identity.GetLoyaltyFromGreatWorksCitizen() == 2,
          "culture counters reach live components");
    const auto& loaded = b.r.GetCulture();
    check(loaded.tourism_modifiers == c.tourism_modifiers && loaded.improvement_percent == -10 &&
          loaded.park_percent == 20 && loaded.green_percent == 30 && loaded.per_feature == 4 &&
          &loaded.GetCity() == &b.r && out.peek() == EOF && !rng.calls,
          "tourism round trip without a separate view keeps the recipient binding");
}

void growth() {
    Fixture a, b;
    auto& g = a.r.city.growth;
    g.food_q8 = -387;
    b.r.EditGrowth().universal_fresh_water = true;
    b.r.growth.housing.owner_fresh_water_bonus = true;
    g.feature_appeal = {{0, -5}};
    g.last_housing = 22;
    a.r.growth.housing.great_works = 7;
    a.r.growth.amenities.minimum_followers = 12;
    std::stringstream stream;
    codec.WriteGrowth(stream, a.state);
    check(stream.str().size() == 141 && stream.str().ends_with(words({1, features[0], Hash(-5)})),
          "growth size with one appeal modifier");
    codec.ReadGrowth(stream, b.state);
    check(b.r.city.growth.last_housing == 22 && b.r.city.growth.food_q8 == -387 &&
          b.r.city.growth.GetFeatureAppealModifier(0) == -5 && b.r.growth.housing.great_works == 7 &&
          b.r.growth.amenities.minimum_followers == 12 && !b.r.GetGrowth().universal_fresh_water &&
          b.r.growth.housing.owner_fresh_water_bonus && &b.r.EditGrowth().EditCity() == &b.r &&
          &b.r.growth == &b.r.GetGrowth().sources, "growth modifiers and parent binding after loading");
    std::istringstream old(words({9, 300, 7, 1, 2, 3, 4, 5, 6, 7, 8}) + '\1' +
                           words({9, 10, 11, 100, 101, 0, 333}));
    codec.ReadGrowth(old, b.state);
    check(b.r.city.growth.last_housing == INT32_MIN && b.r.city.growth.feature_appeal.empty() &&
          b.r.growth.amenities.religion == 11 && b.r.city.growth.universal_fresh_water &&
          b.r.growth.housing.great_works == 0 && old.tellg() == std::streamoff(old.str().size() - 4),
          "legacy growth discards two words");
}

void religion_and_identity() {
    GameCore::City::ReligionInCity row{GameCore::ReligionTypes(0), 2, GameCore::FixedPoint::FromRaw(251), true};
    row.m_xRemainder.SetRaw(7);
    check(save(row) == words({5, religions[0], 2, 251}) + '\1', "religion excludes remainder");
    load(words({3, UINT32_MAX, 1, 256}), row);
    check(row.m_eReligion == GameCore::ReligionTypes(-1) && !row.m_bInitiationBonusPaid && row.m_xRemainder.raw == 7, "old religion row");
    Fixture a, b;
    auto& r = a.r.faith;
    r.entries = {{GameCore::ReligionTypes(0), 6, GameCore::FixedPoint::FromRaw(912), true}};
    r.majority = r.previous_majority = 0;
    r.turns = -1;
    r.extra_promotions = 2;
    r.ignore_pressure = true;
    load(save(r), b.r.faith);
    check(b.r.faith.entries == r.entries && b.r.faith.ignore_pressure && b.r.faith.turns == -1 &&
          b.r.faith.extra_promotions == 2 && b.r.faith.previous_majority == 0, "religion forecast");
    for (int i = 1; i < 9; ++i) {
        r.entries.push_back({GameCore::ReligionTypes(0), i, GameCore::FixedPoint::FromRaw(-i), i % 2 != 0});
        r.entries.back().m_xRemainder.SetRaw(i);
    }
    load(save(r), b.r.faith);
    check(b.r.faith.entries.size() == 9 && b.r.faith.entries.capacity() == 9 &&
          b.r.faith.entries[7].m_bInitiationBonusPaid && b.r.faith.entries[7].m_xPressure.raw == -7 &&
          !b.r.faith.entries.back().m_bInitiationBonusPaid && b.r.faith.entries.back().m_xRemainder.IsZero(),
          "religion load reserves the saved count and reconstructs each transient remainder");
    GameCore::City::PlayerIdentityPresence p{GameCore::PlayerTypes(2), GameCore::FixedPoint::FromRaw(-17), true};
    check(save(p) == words({14, 2, Hash(-17)}) + '\1', "presence rejection flag");
    load(words({5, 3, 4, 78}), p);
    check(p.xIdentityTotal.raw == 4 * 20 * 256 && !p.bRejectedCity, "old presence conversion");
    auto& c = a.r.identity;
    c.accumulated = {p};
    c.cached_level = 2;
    c.age_q8 = 100;
    c.governor_domestic_q8 = 101;
    c.governor_foreign_q8 = 102;
    c.transfer_player = 9;
    c.trend = Identity::Trend::falling;
    auto bytes = save(c);
    check(bytes.ends_with(words({levels[2], 0})), "cached level uses a hash");
    load(bytes, b.r.identity);
    check(b.r.identity.cached_level == 2 && b.r.identity.transfer_player == 9 &&
          b.r.identity.governor_foreign_q8 == 102 && b.r.identity.accumulated[0].ePlayer == GameCore::PlayerTypes(3) &&
          b.r.identity.trend == Identity::Trend::falling, "loyalty and transfer");
}

void buildings_test() {
    Relics::Slot slot{3, 72};
    check(save(slot) == words({10, 3, 72}), "slot and work indices");
    load(words({4, 9, 22, 8}), slot);
    check(slot.type == 9 && slot.work == -1, "old slots discard obsolete object and work");
    FeatureAdjustment f{0, 4, -3};
    check(save(f) == words({10, features[0], 4, Hash(-3)}), "feature hash, raw yield");
    load(words({10, 0, 5, 9}), f);
    check(f.feature == 0 && f.yield == 5 && f.amount == 9, "feature index accepted");
    Fixture a, b;
    a.r.buildings.entries[1] = {502, 4, true, 7};
    a.works.works = {{1, {{3, 77}, {4, -1}}}};
    a.works.extra = {{1, 2, 5}};
    a.r.yields->modifiers = {{0, 2, 13}, {1, 3, -3}};
    a.r.yields->wonder_changes = {{1, 21}};
    a.r.yields->features = {f};
    std::stringstream stream;
    codec.WriteBuildings(stream, a.state);
    auto reduced = codec;
    reduced.production.buildings.rows = std::span{buildings}.last(1);
    reduced.ReadBuildings(stream, b.state);
    check(b.r.buildings.entries.size() == 1 && b.r.buildings.GetBuildingLocation(0) == 502 &&
          b.r.buildings.IsPillaged(0) && b.r.buildings.GetEraCreated(0) == 4 &&
          b.r.buildings.entries[0].units_supported == 7 && b.r.yields->modifiers.size() == 1 &&
          b.r.yields->modifiers[0].building == 0 && b.r.yields->modifiers[0].amount == -3 &&
          b.r.yields->features[0].amount == 9 && b.r.yields->wonder_changes[0].amount == 21 &&
          b.works.extra[0].count == 5 && b.r.identity.great_works == 1 && b.works.works[0].building == 0,
          "building state, skipped definitions and slots");
}

void trade_and_combat() {
    Fixture a, b;
    auto& t = a.r.EditTrade();
    t.m_vbConstructedTradingPosts[21] = true;
    t.m_iNumForeignRoutesPassingThrough = 3;
    t.m_axYieldFromForeignRoutesPassingThrough[3].raw = 10;
    t.m_axYieldPerMajorTradePartner[1].raw = -100;
    t.m_axYieldPerLocalBonusResourceForDomestic[2].raw = 41;
    auto bytes = save(t);
    GameCore::City::Trade assigned;
    {
        const GameCore::City::Trade snapshot(t);
        assigned.InitializeLists(2);
        assigned = snapshot;
        check(&snapshot.GetCity() == &a.r && &assigned.GetCity() == &a.r &&
              snapshot.m_vbConstructedTradingPosts.data() != t.m_vbConstructedTradingPosts.data() &&
              assigned.m_vbConstructedTradingPosts.data() != snapshot.m_vbConstructedTradingPosts.data() &&
              assigned.m_axYieldPerMajorTradePartner.data() != snapshot.m_axYieldPerMajorTradePartner.data(),
              "trade copies keep the parent and own their post and yield storage");
        t.ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{1}, GameCore::FixedPoint::FromRaw(200));
        t.SetHasConstructedTradingPost(21, false, nullptr);
        check(save(snapshot) == bytes && save(t) != bytes, "copy survives source mutation");
    }
    check(save(assigned) == bytes && assigned.GetYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{3}).raw == 30,
          "assignment survives snapshot destruction");
    check(bytes.size() == 76 + 14 * 52 && bytes[29] == 1, "post vector and fourteen trade arrays");
    load(bytes, b.r.EditTrade());
    check(&b.r.GetTrade().GetCity() == &b.r && save(b.r.GetTrade()) == bytes &&
          b.r.GetTrade().m_vbConstructedTradingPosts[21] && b.r.GetTrade().m_axYieldPerLocalBonusResourceForDomestic[2].raw == 41 &&
          b.r.GetTrade().m_axYieldFromForeignRoutesPassingThrough[3].raw == 10 && b.r.GetTrade().m_axYieldPerMajorTradePartner[1].raw == -100,
          "trade yield rates");
    load(words({1}), b.r.EditTrade());
    check(!b.r.GetTrade().m_axYieldPerMajorTradePartner[1].raw && !b.r.GetTrade().m_iNumForeignRoutesPassingThrough, "v1 rate defaults");
    auto& c = a.r.turn.combat;
    c.outer_strength = 3;
    c.hit_points_modifier = -4;
    c.siege_protection = true;
    check(save(c) == words({7, 3, 0, 0}) + '\1' + words({0, 0, 0, 0, Hash(-4)}), "defense field order");
    load(words({1, 8, 9, 10}), c);
    check(c.ranged_modifier == 10 && !c.siege_protection && !c.hit_points_modifier, "legacy defense");
}

void power() {
    const GameCore::City::FreePowerSource free{256, 12, 2, {7, 3}};
    const GameCore::City::TemporaryPowerSource temporary{22, 0, {5, 33}};
    const GameCore::City::RequiredPowerSource required{19, 1, -1};
    const GameCore::City::GeneratedPowerSource generated{5, 0, 6, {7, 65}, {8, 9}};
    check(save(free) == words({10, 256, 12, 2, 7, 3}) &&
          save(temporary) == words({10, 22, resources[0], 0x20005, 33}) &&
          save(required) == words({10, 19, buildings[1], UINT32_MAX}) &&
          save(generated) == words({10, 5, resources[0], 6, 0x20007, 65, 8, 9}), "power field widths");
    auto f = free;
    auto t = temporary;
    auto r = required;
    auto g = generated;
    load(words({6, 1, 5}), f);
    load(words({6, 0, UINT32_MAX}), t);
    load(words({6, 7, UINT32_MAX, projects[0]}), r);
    load(words({8, 2, resources[0], 0x20007, 65}), g);
    check(f.plot == PlotCoord::Default() && !f.count && t.generator == temporary.generator &&
          t.resource == -1 && r.project == 0 && r.building == -1 && g.plot == PlotCoord::Default() &&
          !g.fuel_q8 && g.recipient == generated.recipient, "source version gates");
    GameCore::City::Power p, copy;
    p.free_sources = {free};
    p.temporary_sources = {temporary};
    p.sources = {required};
    p.generated_sources = {generated};
    p.ever_powered = true;
    p.free_percent = 41;
    load(save(p), copy);
    check(copy.free_sources == p.free_sources && copy.temporary_sources == p.temporary_sources &&
          copy.sources == p.sources && copy.generated_sources == p.generated_sources &&
          copy.ever_powered && copy.free_percent == 41, "all power lists");
    load(words({1, 5, 7}), copy);
    check(copy.sources.empty() && copy.free_sources.empty() && !copy.ever_powered &&
          copy.m_xFreePower.raw == 5 && copy.m_xTemporaryPower.raw == 7, "reset before old power");
}

struct Events final : Simulation::Religion::Effects {
    void GiveFreeTokenToPlayer(int, int) override { throw std::runtime_error("unexpected envoy"); }
    void CityChangedReligion(GameCore::City::Religion&, int, int) override {}
    void ReportReligion(const GameCore::City::Religion&, int) override {}
    void PlayerSignal(int, int, int) override {}
    void SetHasCityConvertedBy(int, int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(int, int) const override { return false; }
    int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, int, bool) const override {
        return 0;
    }
};

// The host supplies production rates, culture, eligible plots and a Monument
// order between activations. Growth reads the actual city workers and buildings.
void activate(Fixture& city, Id granary, bool first, GameCore::Random& rng) {
    auto& r = city.r;
    BuildingWork work{.center = 502};
    BuildingCompletion completion{r.buildings, 0};
    completion.work = &work;
    BorderExpansion border{map, rng, true, true, true, 10, 3, 1.5f};
    border.culture_yield_q8 = [] { return 409; };
    border.buyable_plots = [] { return std::vector<Id>{591}; };
    CityTurnInputs inputs{completion, border, {}, {}};
    inputs.production = first ? ProductionRules{65, buildings[1]} : ProductionRules{60, buildings[0]};
    inputs.yield_q8 = inputs.base_q8 = first ? 1024 : 1280;
    std::vector<GameCore::Definition::Building_XP2> rows(r.buildings.entries.size());
    if (granary == 3) rows[1] = {1, 2, false};
    rows[granary] = {2, 0, false};
    rows[granary].food.base = 1;
    inputs.growth = r.growth;
    inputs.growth.buildings = rows;
    inputs.growth.housing.fresh_water = true;
    std::vector<WorkerPlot> plots(r.citizens.plots.size());
    for (auto& p : plots) p.present = false;
    for (int i : {0, 1, 3}) plots[i] = {.location = {i, 0}, .owner = 0};
    PopulationEffects pop{r.citizens, {.city = r.key, .plots = plots, .yields = r.citizens.focus}};
    pop.workers.yield_rules = &city.rules;
    PlotYield::Player worker_player;
    city.rules.players.slots[r.key.owner] = {r.key.owner, &worker_player};
    pop.workers.food_surplus_q8 = [&] {
        return GameCore::City::Growth::GetFoodSurplus(r.city, r.turn.ResolveGrowth(inputs).food_yield_q8, completion.economic);
    };
    Events events;
    GameCore::City::Religion* live[]{&r.faith};
    GameCore::Game::Religion faith{map, events, {}, {}, live, live};
    pop.faith = &r.faith;
    pop.religions = &faith;
    inputs.population = &pop;
    GameCore::Player::CulturalIdentity owner{0};
    owner.capital = &r.identity;
    const GameCore::City::CulturalIdentity* sources[]{&r.identity};
    Identity::Context context{.map = &map, .alive = {&owner, 1}, .cities = sources};
    inputs.identity.emplace(r.identity, context, city.transfer.activation);
    if (!first) {
        faith.UpdateNextReligionForCities();
        r.queue.effects.new_front[1] = [] { return true; };
        check(r.queue.AddOrder({{ProductionKind::building, 0}}, BuildInsertMode::back), "external Monument");
    }
    r.turn_manager.DoTurnActivate(inputs);
}

void same(const std::string& expected, const std::string& actual) {
    const auto mismatch = std::ranges::mismatch(expected, actual);
    if (mismatch.in1 != expected.end() || mismatch.in2 != actual.end())
        throw std::runtime_error("city replay mismatch at " + std::to_string(mismatch.in1 - expected.begin()));
}

void instance() {
    Fixture a, b;
    auto& r = a.r;
    r.city.growth.food_q8 = 3839;
    r.citizens.plots[0].ordinary = r.citizens.plots[3].ordinary = 1;
    r.citizens.assigned = 1;
    r.faith.entries = {{GameCore::ReligionTypes(-1), 1, GameCore::FixedPoint::FromRaw(12800), true}};
    r.queue.entries.push_back({{ProductionKind::building, 1}});
    r.queue.construction_plots[1] = 502;
    r.queue.buildings_q8[1] = 16639;
    r.growth.amenities.entertainment_adjustment = 2;
    r.identity.capital = r.original_capital = true;
    r.last_warmonger_penalty[63] = -3;
    r.founded = 43;
    r.controller_id = 93;
    r.city_build_ai_id = 123;
    r.name = "Delta";
    r.plot_state.dynamic_adjacency = {adjacencyRow()};
    r.plot_state.dynamic_adjacency.front().m_szDescription = "river";
    r.buildings.names = {{1, {"Granary", {{Id(12), "id"}}}}};
    GameCore::Random one, two;
    one.Initialize(412);
    two.Initialize(412);
    r.queue.effects.new_front[1] = [&] { one.Get(5); return true; };
    b.r.queue.effects.new_front[1] = [&] { two.Get(5); return true; };
    r.plot_state.allowed_improvements = {0};
    r.population_unit_created = {-1};
    r.EditTrade().m_axYieldPerMajorTradePartner[3].raw = 48;
    r.yields->effects[4].powered_row_bonus = 7;
    a.transfer.activation.just_conquered_from = 5;
    a.transfer.activation.just_rebelled_from = 3;
    const auto bytes = save(a.state);
    check(bytes.starts_with(words({51, 65536, 18, 11, 0, 0, 0, UINT32_MAX, 123, 1}) + "\1\1") &&
          bytes.substr(311, 4) == words({Hash(-3)}) &&
          bytes.substr(bytes.size() - 12, 4) == words({7}), "city prefix, static player array, final yield");
    auto& dst = b.r;
    dst.key = {1, 22};
    dst.yields->cache.assign(8, 91);
    codec.ResetCache(*dst.yields);
    check(dst.yields->cache.size() == 6 && !dst.yields->cache[4], "reset cache uses current definition count");
    dst.yields->cache[0] = 92;
    dst.archive_id = 100;
    bool failed = false;
    try {
        std::istringstream short_read(bytes.substr(0, bytes.size() - 1));
        codec.Read(short_read, b.state);
    } catch (const std::runtime_error&) { failed = true; }
    check(failed && dst.founded == 43 && dst.archive_id == 100 && dst.yields->cache[0] == 92 &&
          dst.queue.GetCurrentBuildProgress() == 16639, "late truncation precedes archive and cache reset");
    load(bytes, b.state);
    check(dst.archive_id == dst.GetComponentID().GetBits() && !dst.yields->cache[0] &&
          dst.key == dst.plot_state.key && dst.view.location == dst.identity.location &&
          dst.GetTrade().plot == 502 && dst.GetTrade().key == dst.key && dst.queue.parent == &dst &&
          dst.turn_manager.m_pCity == &dst && &dst.turn.queue == &dst.queue &&
          dst.identity.capital && dst.original_capital && dst.name == "Delta" &&
          dst.population_unit_created[0] == -1 && dst.plot_state.allowed_improvements[0] == 0 &&
          b.transfer.activation.just_conquered_from == 5 && b.transfer.activation.just_rebelled_from == 3 &&
          dst.yields->trade == &dst.GetTrade() && dst.GetTrade().GetYieldPerMajorTradePartner(GameCore::YieldTypes{3}).raw == 48 && dst.yields->effects[4].powered_row_bonus == 7,
          "live owner, view and manager bindings");
    same(bytes, save(b.state));
    check(one.seed == 412 && two.seed == 412 && !one.calls && !two.calls &&
          dst.plot_state.dynamic_adjacency.at(0).m_szDescription == "river" &&
          dst.buildings.names.at(0).text.key == "Granary", "load and rejection leave gameplay RNG untouched");
    activate(a, 1, true, one);
    activate(b, 1, true, two);
    same(save(a.state), save(b.state));
    check(dst.city.population == 2 && dst.city.growth.food_q8 == 767 && dst.buildings.HasBuilding(1) &&
          dst.faith.entries[0].m_iFollowers == 2 && dst.queue.overflow_q8 == 1023, "growth after reload");
    Fixture resumed;
    load(save(b.state), resumed.state);
    activate(a, 1, false, one);
    activate(resumed, 1, false, two);
    same(save(a.state), save(resumed.state));
    check(one.seed == two.seed && one.calls == 2 && two.calls == 2 &&
          resumed.r.city.growth.food_q8 == 1535 && resumed.r.queue.GetCurrentBuildProgress() == 2303 &&
          !resumed.r.queue.overflow_q8, "two reloads preserve overflow and external RNG consumption");
}

void property_payloads() {
    using namespace MessageStream;
    Fixture a, b;
    b.r.name = "old";
    a.r.ChangeUnitProductionBonus(-2);
    a.r.ChangeBuildingProductionBonus(3);
    a.r.ChangeDistrictProductionBonus(4);
    const auto bytes = save(a.state);
    check(bytes.substr(315, 12) == words({Hash(-2), 3, 4}), "unit, building, district stream order");
    load(bytes, b.state);
    check(b.r.GetUnitProductionBonus() == -2 && b.r.GetBuildingProductionBonus() == 3 &&
          b.r.GetDistrictProductionBonus() == 4, "flat city production counters survive load");
    check(b.r.name == "old", "empty saved name does not overwrite the destination");
    a.r.name = "City";
    auto& arrays = a.r.attribute_arrays;
    a.r.attributes[12].Set(7);
    arrays[12].SetValue(2, 2, std::string("A\0\0\0", 4), 0x01000000);
    arrays[14].SetValue(std::uint64_t(0x8123456789abcdefULL));
    arrays[15].entries = std::make_shared<PlotYield::PropertyMap>();
    (*arrays[15].entries)[7].Set(-4);
    std::ostringstream attributes;
    WriteAttributes(attributes, a.r.attributes, arrays);
    const auto expected = words({1, 12, 7, 3, 12, 0x21000002, 2, 65, 14, 0x80000000, 0,
                                 0x89abcdef, 0x81234567, 15, 0x05000000, 0, 1, 7, 2, 0, 0, Hash(-4)});
    check(attributes.str() == expected, "equal attribute keys, raw array, wide value and bare nested keys");
    std::istringstream duplicate(expected + "!");
    ReadAttributes(duplicate, b.r.attributes, b.r.attribute_arrays);
    check(duplicate.get() == '!' && b.r.attributes.at(12).AsInt() == 7 &&
          b.r.attribute_arrays.at(12).bytes == arrays.at(12).bytes &&
          b.r.attribute_arrays.at(14).bits == arrays.at(14).bits &&
          b.r.attribute_arrays.at(15).entries->at(7).AsInt() == -4, "untyped attribute arrays");

    auto stream = codec;
    std::vector<std::string> registered;
    stream.property_names.find = [](Hash hash) { return hash == 7 ? "id" : ""; };
    stream.property_names.register_key = [&](const char* name) { registered.emplace_back(name); };
    auto& named = a.r.properties[7];
    named.Set("ab");
    named.modifiers = 1;
    a.r.controller_id = 141;
    const auto body = save(a.state, stream);
    const auto typed = words({0x80000001, 1, 7, 0x64690002, 0x10005, 0x21000003, 1}) +
        std::string("ab\0", 3);
    check(body.find(typed) != std::string::npos && body.find(expected) != std::string::npos,
          "typed map requests names and attribute children use bare keys");
    load(body, b.state, stream);
    const auto& restored = b.r.properties.at(7);
    check(registered == std::vector<std::string>{"id"} && restored.modifiers == 1 &&
          restored.bytes == named.bytes && b.r.controller_id == 141 && save(b.state, stream) == body,
          "registered property name, raw bytes, modifiers and following fields");

    for (std::size_t i = 0; i < expected.size(); ++i) {
        std::istringstream short_data(expected.substr(0, i));
        rejects([&] { ReadAttributes(short_data, b.r.attributes, b.r.attribute_arrays); }, "short attribute array");
    }
    check(b.r.attributes.at(12).AsInt() == 7 && b.r.attribute_arrays.at(14).bits == arrays.at(14).bits,
          "truncation retains completed attributes");
    std::istringstream overflow(words({0, 1, 4, 0x21000002, UINT32_MAX}));
    rejects<std::invalid_argument>([&] { ReadAttributes(overflow, b.r.attributes, b.r.attribute_arrays); },
                                   "oversize untyped array");
    std::istringstream negative(words({UINT32_MAX, UINT32_MAX}) + "!");
    ReadAttributes(negative, b.r.attributes, b.r.attribute_arrays);
    check(negative.get() == '!' && b.r.attributes.empty() && b.r.attribute_arrays.empty(),
          "negative section counts skip their loops");
    arrays[12].bytes.pop_back();
    rejects<std::invalid_argument>([&] { save(a.state); }, "wrong raw attribute width");
    b.r.attribute_arrays[3].SetValue(11);
    a.r.properties.clear();
    a.r.attributes.clear();
    arrays.clear();
    load(save(a.state), b.state);
    check(b.r.properties.empty() && b.r.attributes.empty() && b.r.attribute_arrays.empty(),
          "empty save clears all property tables");
}

void boundaries() {
    Fixture a, b;
    a.r.properties[12].Set(90);
    a.r.attributes[12].Set(19);
    auto stream = codec;
    std::ostringstream attributes, properties;
    MessageStream::WriteAttributes(attributes, a.r.attributes, a.r.attribute_arrays);
    MessageStream::WriteProperties(properties, a.r.properties, MessageStream::PropertyKeys::names);
    check(attributes.str() == words({1, 12, 19, 0}) &&
          properties.str() == words({0x80000001, 1, 12, 0x20000, 0, 0}) + std::string(2, '\0') + words({90}),
          "untagged attributes and option-one typed properties");
    auto& group = a.r.properties[13];
    group.type = 10;
    group.entries = std::make_shared<PlotYield::PropertyMap>();
    (*group.entries)[8].Set(-1);
    (*group.entries)[9] = {20, 0x98765432abcdef01ULL, 0x80000000};
    const auto bytes = save(a.state);
    load(bytes, b.state);
    const auto* nested = b.r.properties.at(13).AsMap();
    check(b.r.attributes.at(12).AsInt() == 19 && b.r.properties.at(12).AsInt() == 90 &&
          nested && nested->at(8).AsInt() == -1 && nested->at(9).bits == 0x98765432abcdef01ULL &&
          save(b.state) == bytes, "city properties and nested keys round-trip");
    a.r.attributes[15] = group;
    bool rejected = false;
    try { save(a.state); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "maps cannot be stored in the scalar table");
    a.r.attributes.erase(15);
    using Kind = CityStream::MapKind;
    std::vector<Kind> visits;
    stream.write_map = [&](std::ostream& out, Kind kind, const auto& record) {
        const auto& map = kind == Kind::attributes ? record.attributes : record.properties;
        visits.push_back(kind);
        MessageStream::Write(out, map.at(12).AsInt());
    };
    b.r.citizens.assigned = -17;
    a.r.turn.power.free_percent = 17;
    a.r.founded = 25;
    stream.read_map = [&](std::istream& in, Kind kind, auto& record) {
        auto& map = kind == Kind::attributes ? record.attributes : record.properties;
        visits.push_back(kind);
        if (kind == Kind::attributes)
            check(b.r.citizens.assigned == -17 && b.r.max_unit_level == 2, "attributes before workers");
        else check(b.r.turn.power.free_percent == 17 && b.r.founded == -1, "properties after power");
        Id value;
        MessageStream::Read(in, value);
        map[12].Set(value);
    };
    load(save(a.state, stream), b.state, stream);
    check(visits == std::vector{Kind::attributes, Kind::properties, Kind::attributes, Kind::properties} &&
          b.r.properties.at(12).AsInt() == 90 && b.r.attributes.at(12).AsInt() == 19 && b.r.founded == 25,
          "map boundaries in reader and writer");
}

// Vary the outer version independently of the nested components.
void versions() {
    Fixture source;
    std::stringstream children;
    auto& r = source.r;
    codec.Write(children, r.districts);
    codec.Write(children, r.citizens);
    codec.WriteCulture(children, source.state);
    codec.Write(children, r.gold);
    codec.WriteGrowth(children, source.state);
    codec.Write(children, r.faith);
    codec.WriteResources(children, r);
    codec.production.Write(children, r.queue);
    codec.WriteBuildings(children, source.state);
    codec.Write(children, r.turn.combat);
    codec.Write(children, r.GetTrade());
    for (Hash v = 1; v <= 51; ++v) {
        auto data = words({v, 65536, 18, 11, 0, 4});
        auto word = [&](Hash first, Hash value = 0) { if (v >= first) data += words({value}); };
        auto flag = [&](Hash first) { if (v >= first) data += '\1'; };
        word(5, 3);
        word(31, 7);
        data += words({9, 1});
        flag(1);
        flag(3);
        word(28, 10);
        if (v >= 6) word(6, 8);
        else flag(2);
        word(29, 9);
        word(9, 45);
        flag(4);
        if (v >= 43) for (Hash i = 0; i < 64; ++i) word(43, i);
        else word(13, 91);
        word(7, 1);
        word(7, 2);
        word(7, 3);
        word(14, 4);
        flag(1);
        flag(12);
        if (v >= 37 && v <= 44) data += words({1, yields[0], 191});
        word(1);
        word(1);
        word(34);
        word(1);
        word(1);
        if (v >= 21) data += words({1, yields[2], Hash(-2)});
        for (auto first : {26, 16, 47, 47, 41, 10, 49, 19, 40, 42, 44}) word(first);
        word(11, 112);
        word(20, 5);
        word(1);
        word(50);
        data += words({3, 4});
        word(18, 2);
        word(19, 7);
        flag(23);
        word(38);
        word(25);
        flag(32);
        word(48, 6);
        word(48, 7);
        if (v == 33 || v == 34) word(33, 97);
        data += words({1}) + "X" + words({0, 0}) + children.str();
        if (v >= 17) data += save(r.identity);
        if (v >= 36) data += save(r.turn.power);
        data += words({0, 73});
        word(8, 52);
        word(24);
        word(39);
        word(46);
        Fixture dest;
        auto& d = dest.r;
        load(data, dest.state);
        check(d.identity.owner_before_occupation == (v >= 5 ? 3 : 0) &&
              d.identity.liberator == (v >= 31 ? 7 : -1) && d.name == "X" &&
              d.last_warmonger_penalty[15] == (v >= 43 ? 15 : v >= 13 ? 91 : 0) &&
              d.yields->effects[2].extra_per_population_q8 == (v >= 30 ? -2 : v >= 21 ? -512 : 0) &&
              d.turn.combat.attacks_per_turn == (v >= 18 ? 2 : 1) && d.controller_id == 73 &&
              d.founded == (v >= 8 ? 52 : 0) && d.IsDelayedDeath(), "city version gates");
    }
}

// These offsets are specific to the archived player components. Read only
// the city body and infer definition order from the first capture's arrays.
void archived(const std::filesystem::path& root) {
    const auto capture = [&](std::string label, int offset, int size, std::string suffix = "-player-0-0.bin") {
        std::ifstream in(root / (label + suffix), std::ios::binary);
        std::string bytes(size, 0);
        if (!in.seekg(offset).read(bytes.data(), size)) throw std::runtime_error("cannot load " + label);
        return bytes;
    };
    const std::string prefix = "linux-granary-growth/native-1/action/";
    std::istringstream sample(capture(prefix + "before", 747, 18669));
    const auto catalog = [&](Id offset, Hash count) {
        sample.seekg(offset - 747);
        Hash n;
        MessageStream::Read(sample, n);
        check(n == count, "archived catalog size");
        std::vector<Hash> rows(n);
        for (auto& key : rows) {
            MessageStream::Read(sample, key);
            sample.ignore(4);
        }
        return rows;
    };
    const auto y = catalog(1080, 6), t = catalog(4416, 17), r = catalog(6837, 52);
    const auto b = catalog(3312, 109), u = catalog(2380, 116), d = catalog(4188, 28);
    const auto p = catalog(10539, 34), f = catalog(7341, 31);
    const CityStream stream{{map, {b}, {u}, {d}, {p}, f}, y, t, r, {}, {}, {}, {}, {}, levels};
    const auto compare = [&](Fixture& city, std::string name, int start, int size) {
        const auto body = capture(name, start, size);
        load(body, city.state, stream);
        const auto bytes = save(city.state, stream);
        if (bytes != body) {
            const auto mismatch = std::ranges::mismatch(body, bytes);
            throw std::runtime_error(name + " first mismatch at " + std::to_string(start + (mismatch.in1 - body.begin())));
        }
    };
    Fixture first, second, third;
    compare(first, prefix + "before", 747, 18669);
    compare(second, prefix + "granary-round-1/after", 691, 18633);
    compare(third, prefix + "after", 691, 18669);
    check(first.r.city.population == 1 && first.r.city.growth.food_q8 == 3839 &&
          first.r.queue.Front()->item == ProductionItem{ProductionKind::building, 3} &&
          first.r.queue.buildings_q8.at(3) == 16639, "Granary before");
    check(second.r.city.population == 2 && second.r.city.growth.food_q8 == 767 &&
          second.r.queue.IsEmpty() && second.r.buildings.entries.at(3).location == 502,
          "Granary first activation");
    check(third.r.city.population == 2 && third.r.city.growth.food_q8 == 1535 &&
          third.r.queue.GetSize() == 1, "Granary second activation");
    GameCore::Random rng;
    rng.Initialize(1);
    int reports = 0;
    first.r.population_report = [&](Hash event, GameCore::Player::ComponentID target, int count) {
        check(event == 0x10419f1f && target == second.r.GetComponentID() &&
              count == second.r.city.GetPopulation(), "Granary report reflects the recorded city");
        ++reports;
    };
    activate(first, 3, true, rng);
    check(reports == 1, "one population report on Granary growth");
    same(save(second.state, stream), save(first.state, stream));
    Fixture resumed;
    load(save(first.state, stream), resumed.state, stream);
    resumed.r.population_report = first.r.population_report;
    activate(resumed, 3, false, rng);
    check(reports == 1, "no population report on the following activation");
    same(save(third.state, stream), save(resumed.state, stream));
    const std::string settler = "linux-settler-production/native-1/action/";
    compare(first, settler + "before", 747, 18673);
    compare(second, settler + "after", 747, 18633);
    for (const std::string order : {
        "linux-city-builder/frozen-26d65f2/source/artifacts/native-city-builder-1/action/city-builder-",
        "linux-city-scout/frozen-5963fb92/source/artifacts/native-city-scout-2/action/city-builder-",
        "linux-city-scout/frozen-5963fb92/source/artifacts/native-city-warrior-1/action/city-builder-"}) {
        compare(first, order + "selected", 747, 18673);
        compare(second, order + "completed", 803, 18633);
    }
    const std::string monument =
        "linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1/action/city-monument-";
    compare(first, monument + "selected", 747, 18669);
    compare(second, monument + "progress", 747, 18669);
    compare(third, monument + "completed", 747, 18633);
    const std::string campus =
        "linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action/city-campus-";
    compare(first, campus + "selected", 747, 18673);
    compare(second, campus + "completed", 747, 18637);

    // The query-only capture has one completed City Center next to
    // the Campus. Supply just that neighborhood and no static bonuses.
    const std::string action = "native-dynamic-adjacency-1/action/";
    const auto before = capture(action + "before", 747, 19065, "-player-1-0.bin");
    const auto after = capture(action + "after", 747, 19065, "-player-1-0.bin");
    std::istringstream initial(capture(action + "before", 0, 18, "-random.bin"));
    GameCore::Random gameplay;
    gameplay.Read(initial);
    Fixture city;
    city.owner.id = 1;
    city.r.queue.effects.new_front[1] = [&] { gameplay.Get(5); return true; };
    load(before, city.state, stream);
    same(before, save(city.state, stream));
    const auto& bonuses = city.r.plot_state.dynamic_adjacency;
    check(city.r.key == WorkerCityID{1, 65536} && bonuses.size() == 6 &&
          std::ranges::all_of(bonuses, [](const auto& row) { return !row.m_szDescription.IsEmpty(); }) &&
          int(bonuses.front().m_eYield) == 3 && int(bonuses.front().m_eDistrict) == 2 && bonuses.front().m_bAdjacentDistrict,
          "six archived dynamic bonuses including Campus science");
    std::istringstream rows(before.substr(1784 - 747, 433));
    std::ostringstream serialized;
    for (const auto& saved : bonuses) {
        GameCore::City::DynamicAdjacencyBonus bonus{};
        stream.Read(rows, bonus);
        check(bonus.m_szDescription == saved.m_szDescription, "archived description alignment");
        stream.Write(serialized, bonus);
    }
    check(rows.peek() == EOF && serialized.str() == before.substr(1784 - 747, 433),
          "archived adjacency rows byte for byte");
    PlotYield::Player owner;
    city.defs.districts.resize(d.size());
    city.rules.players.slots[1] = {0, &owner};
    city.rules.cities.push_back(city.r.plot_state);
    const auto* campus_plot = map.GetPlot(28, 17);
    auto& tile = city.rules.plots.at(campus_plot->index);
    tile.owner = 1;
    tile.city_id = city.r.key.id;
    PlotYield::DistrictState center{0, true};
    auto& neighbor = city.rules.plots.at(city.r.plot_state.center);
    neighbor.owner = 1;
    neighbor.district = &center;
    check(city.rules.GetPlayerDistrictYieldFrom(1, 65536, 2, 3, campus_plot) == 1 &&
          city.rules.GetDistrictYieldFrom(2, 3, campus_plot) == 1 &&
          city.rules.GetPlayerDistrictYieldFrom(1, UINT32_MAX, 2, 3, campus_plot) == 0,
          "archived dynamic Science delta after load");
    same(after, save(city.state, stream));
    std::ostringstream final;
    gameplay.Write(final);
    same(capture(action + "after", 0, 18, "-random.bin"), final.str());
    std::cout << "Matched 16 city records, two Granary activations and the dynamic adjacency query with RNG\n";
}

// Checkpoint metadata and owner-delimited records come from city_stream.py.
void checkpoint() {
    const auto count = [] {
        Hash size;
        MessageStream::Read(std::cin, size);
        return size;
    };
    const auto catalog = [&] {
        std::vector<Hash> keys;
        for (auto n = count(); n; --n) keys.push_back(count());
        return keys;
    };
    const auto record = [&] {
        std::string bytes(count(), '\0');
        if (!std::cin.read(bytes.data(), bytes.size())) throw std::runtime_error("short checkpoint fixture");
        return bytes;
    };
    const auto b = catalog(), d = catalog(), f = catalog(), t = catalog();
    const CityStream stream{{map, {b}, {}, {d}, {}, f}, yields, t, {}};
    Fixture city;
    for (auto n = count(); n; --n) {
        const auto bytes = record();
        std::istringstream in(bytes);
        stream.ReadBuildings(in, city.state);
        check(in.peek() == EOF && city.r.buildings.names.empty(), "checkpoint building boundary");
        std::ostringstream out;
        stream.WriteBuildings(out, city.state);
        same(bytes, out.str());
    }
    for (auto n = count(); n; --n) {
        const auto bytes = record();
        GameCore::City::DynamicAdjacencyBonus row{};
        load(bytes, row, stream);
        check(!row.m_szDescription.IsEmpty(), "checkpoint bonus description");
        same(bytes, save(row, stream));
    }
    check(std::cin.peek() == EOF, "trailing checkpoint fixture data");
}

} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--checkpoint") {
        checkpoint();
        return 0;
    }
    string_fields();
    building_names();
    modifier_rows();
    array_fields();
    economy();
    culture();
    growth();
    religion_and_identity();
    buildings_test();
    trade_and_combat();
    power();
    instance();
    property_payloads();
    boundaries();
    versions();
    if (argc == 2) archived(argv[1]);
}
