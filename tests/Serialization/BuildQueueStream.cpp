#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Utilities.hpp"
#include "Serialization/BuildQueueStream.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Serialization/MessageStream.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using Kind = ProductionKind;
using Id = std::int32_t;
using Hash = std::uint32_t;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

std::string words(std::initializer_list<Hash> values) {
    std::string result;
    for (auto n : values) {
        for (int i = 0; i < 4; ++i) result.push_back(static_cast<char>(n >> (8 * i)));
    }
    return result;
}

constexpr Hash buildings[]{0x874bf3a0, 0xd26a83b4}, units[]{0x11aabbcc, 0x55ddeeff};
constexpr Hash districts[]{0x71d9cd60}, projects[]{0x8899aabb}, features[]{0x98765432, 0x76543210};
const Simulation::Map::LiveCityMap map(44, 26, true, false);
const ProductionStream types{map, {buildings}, {units}, {districts}, {projects}, features};

void nodes() {
    GameCore::City::BuildQueue q;
    check(!q.parent && q.IsEmpty() && q.units_q8.empty() && !q.pending_front, "unbound empty queue");
    GameCore::City::BuildQueueNode original{{Kind::unit, 1}, 2, 503};
    original.flags = -35;
    original.modifiers = 0x80ffffff;
    original.other_types[1] = 7;
    GameCore::City::BuildQueueNode copy(original);
    GameCore::City::BuildQueueNode moved(std::move(copy)), a, b;
    a = moved;
    b = std::move(a);
    check(moved == original && b == original && moved.flags == -35, "copy/move constructors and assignments");
    BuildRequest order;
    CityBuildOperation{}.MakeUnit(1, 2, order);
    order.flags = 8;
    q.CopyFromOperationNode(b, order);
    check(b.flags == -35 && !b.modifiers && b.GetBuildingType() == -1, "operation copy leaves queue flags");
    std::stringstream bytes;
    check(q.Write(bytes, original, types) &&
          bytes.str() == words({2, 0x2c0f4a46, 0, Hash(-35), units[1], 2, 0x80ffffff, 19, 11}),
          "unit header, flags, hash, formation, modifiers and resolved coordinates");
    GameCore::City::BuildQueueNode decoded;
    check(q.Read(bytes, decoded, types) && decoded.item == original.item && decoded.flags == -35 &&
          decoded.formation == 2 && decoded.plot == 503 && decoded.raw_location == PlotCoord{19, 11} &&
          decoded.modifiers == 0x80ffffff && decoded.GetBuildingType() == -1, "read only selected slot");
    // Granary node at byte 7269 of the archived pre-activation player component.
    std::stringstream granary(words({2, 0x2c0f4a46, 1, 0, 0xd26a83b4, 0, Hash(-9999), Hash(-9999)}));
    check(q.Read(granary, decoded, types) && decoded.item == ProductionItem{Kind::building, 1} &&
          !decoded.flags && decoded.GetUnitType() == 1 && decoded.formation == 2 && decoded.plot == -1,
          "archived Granary remaps to current catalog and leaves inactive fields");
    std::ostringstream saved;
    check(q.Write(saved, decoded, types) && saved.str() == granary.str(), "Granary record round trip");
    std::istringstream old(words({1, 7, 0, 11, units[0], 15, 44, 11, 99}));
    check(q.Read(old, decoded, types) && decoded.GetUnitType() == 0 && decoded.formation == 2 &&
          decoded.modifiers == 15 && decoded.raw_location == PlotCoord{44, 11} && old.tellg() == 32,
          "pre-v2 unit keeps prior formation and consumes no formation word");
    std::stringstream unknown(words({2, 0x2c0f4a46, 87, 22, 7, 3, 4}));
    check(q.Read(unknown, decoded, types) && decoded.item == ProductionItem{Kind(87), -1} &&
          decoded.modifiers == 7 && decoded.plot == 179 && decoded.GetUnitType() == 0,
          "unknown directive skips all type words");
    std::ostringstream unsupported;
    check(q.Write(unsupported, decoded, types) && unsupported.str() == unknown.str(), "unsupported node width");
}

void variants() {
    GameCore::City::BuildQueueNode node{{Kind::district, 3}, 2, 19};
    node.modifiers = 77;
    std::stringstream stream("body");
    check(node.Read(stream) && node.Write(stream) && stream.tellg() == 0 && stream.tellp() == 0 &&
          stream.str() == "body" && node.plot == 19, "virtual stream methods leave stream and node alone");
    check(node.ReadParameters({{0x8ec26d13, {3, units[1]}}, {0x5fae19ef, {3, 0}}, {0xb5361112, {3, buildings[0]}},
                               {0xa803a54b, {3, projects[0]}}, {0x7ec3eadf, {3, Hash(-1)}}}, types) &&
          node.item == ProductionItem{Kind::district, 0} && node.GetUnitType() == 1 &&
          node.GetBuildingType() == 0 && node.GetProjectType() == 0 && node.formation == -1,
          "map resolves all slots and formation, retaining directive");
    Data::TypedVariantMap fields{{0x053af4ae, {3, 0}}, {0xc65a8ea6, {3, Hash(-4)}}, {0x7ec3eadf, {3, 2}}, {0x97b20a17, {3, 3}}};
    check(node.Read(fields, types) && node.item == ProductionItem{Kind::unit, 1} && node.flags == -4 &&
          node.formation == 2 && node.GetDistrictType() == 0 && node.modifiers == 77 && node.plot == 19,
          "directive selects an existing field and leaves location and modifiers untouched");
    Data::TypedVariantMap aliases;
    aliases.SetVariant(0x1e69f64f, buildings[1]);
    aliases.SetVariant(0xf89ea4e0, int(Kind::building));
    aliases.SetVariant(0xa155e5a5, -1);
    aliases.SetVariant(0x353b9141, 42);
    aliases.SetVariant(0xc65a8ea6, -4);
    using GameCore::Utilities::GetAliasArray;
    check(GetAliasArray(0xb5361112).empty(), "no alias registration before manager initialization");
    {
        GameCore::City::Operations::Manager manager;
        manager.Initialize(nullptr);
        manager.Initialize(nullptr);
        check(GetAliasArray(0x53777b05) == GameCore::Utilities::AliasArray{0xea9d0af0, 0x484dc9b4, 0x7323e97c},
              "reinitialization preserves ordered aliases without duplicates");
        manager.Uninitialize();
    }
    GameCore::City::BuildQueueNode restored;
    check(restored.Read(aliases, types) && restored.item == ProductionItem{Kind::building, 1} &&
          restored.formation == -1 && restored.flags == -4 && GetAliasArray(0xb5361112).size() == 1,
          "registration outlives the manager and direct flags take precedence");
    aliases.RemoveVariant(0xc65a8ea6);
    aliases.SetVariant(0xa155e5a5, 2);
    check(restored.Read(aliases, types) && restored.flags == 42 && restored.formation == 2,
          "formation and flag aliases resolve after teardown");
    const auto original = fields;
    check(!node.Write(fields) && fields == original, "unsupported map writer");
    check(node.Read({{0xa803a54b, {3, 0xabcabc}}, {0x8ec26d13, {3, 9}}}, types) &&
          node.GetProjectType() == -1 && node.item == ProductionItem{Kind::unit, -1} && node.flags == -4,
          "missing keys preserved while invalid keys set NO_TYPE");
}

void rows() {
    GameCore::City::BuildQueue::FeatureOverride feature{0, 1};
    DistrictBuildingModifier modifier{0, -7};
    std::stringstream out;
    types.Write(out, feature);
    types.Write(out, modifier);
    check(out.str() == words({16, districts[0], features[1], 16, districts[0], Hash(-7)}),
          "ordered versioned override and modifier rows");
    std::istringstream in(words({4, districts[0], 1, 5, 0, Hash(-7), 2, 99, 0xaaaa}));
    GameCore::City::BuildQueue::FeatureOverride current;
    DistrictBuildingModifier bonus;
    types.Read(in, current);
    types.Read(in, bonus);
    check(current == feature && bonus == modifier, "row readers consume versions, indices and hashes");
    types.Read(in, current);
    check(current == GameCore::City::BuildQueue::FeatureOverride{-1, -1}, "unknown row hashes");
}

std::string save(const GameCore::City::BuildQueue& q) {
    std::ostringstream out;
    types.Write(out, q);
    return out.str();
}

void mixed() {
    GameCore::City::BuildQueue q;
    q.Reset({2, 2, 1, 1, 2});
    q.entries = {{{Kind::unit, 1}, 2}, {{Kind::building, 1}}, {{Kind::district, 0}, -1, 503},
                 {{Kind::project, 0}}, {{Kind::unit, 1}, 0}};
    q.entries[3].flags = 17;
    q.production_yield = PurchaseYield::gold;
    q.wonder_q8 = 111;
    q.river_district_q8 = 112;
    q.river_wonder_q8 = 113;
    q.building_q8 = 114;
    q.non_wonder_q8 = 115;
    q.city_unit_q8 = 116;
    q.district_q8 = 117;
    q.adjacent_city_river_building_q8 = 118;
    q.adjacent_city_river_district_q8 = 119;
    q.district_feature_multipliers_q8[1] = 120;
    q.wonder_feature_multipliers_q8[0] = 121;
    q.units_q8 = {-7, 255};
    q.buildings_q8 = {-11, 129};
    q.construction_plots[1] = 502;
    q.districts_q8[0] = 100;
    q.projects_q8[0] = 123;
    q.zoning_plots[0] = 503;
    q.building_multipliers_q8[0] = 124;
    q.unit_modifiers[0] = {-125, 126, 3};
    q.district_multipliers_q8[0] = 127;
    q.valid_wonder_features[1] = true;
    q.project_multipliers_q8[0] = 130;
    q.valid_district_features = {{0, 1}, {0, 0}};
    q.district_building_modifiers = {{0, 7}, {0, -3}};
    q.previous_type_hash = 0xbaadcafe;
    q.pending_front = q.ignore_strategic_resources = true;
    q.strategic_resource_modifier_q8 = -132;
    q.overflow_q8 = 30;
    q.salvage_q8 = 60;
    const auto bytes = save(q);
    check(bytes.starts_with(words({16, 5, 0x2c0f4a46, 2, 0x2c0f4a46, 0, 0, units[1], 2})) &&
          bytes.substr(196, 40) == words({2, 111, 112, 113, 114, 115, 116, 117, 118, 119}),
          "outer and inner operation hashes and scalar stream order");

    int fronts = 0, releases = 0, reports = 0;
    GameCore::Player::Religion faith{0};
    GameCore::City::Instance owner{{0, 65536}, faith};
    auto& r = owner.turn.queue;
    r.Initialize(owner, PurchaseYield::production, {0, 1, 0, 0, 0});
    r.entries.push_back({{Kind::unit, 0}});
    r.effects.release_reservation = [&](const auto&) { ++releases; };
    r.effects.report = [&](auto) { ++reports; };
    r.effects.new_front[1] = [&] { ++fronts; return true; };
    std::istringstream in(bytes + "end");
    types.Read(in, r);
    check(&owner.GetBuildQueue() == &r && &r.GetCity() == &owner && in.get() == 'e' && save(r) == bytes &&
          !fronts && !releases && !reports && !r.pending_front,
          "replace queue silently, preserve bindings, omit pending check, leave next component aligned");
    check(r.GetSize() == 5 && r.Front()->formation == 2 && r.GetAt(2)->plot == 503 &&
          r.GetAt(3)->item == ProductionItem{Kind::project, 0} && r.GetAt(3)->flags == 17 &&
          r.GetAt(4)->formation == 0 && r.NumEntries({Kind::unit, 1}) == 2 &&
          r.GetCurrentBuildProgress() == 255 && r.overflow_q8 == 30 && r.salvage_q8 == 60,
          "mixed orders with shared progress and deferred carry");
    check(r.DoTurnActivate({1, units[1]}, 40, 40) && !r.pending_front && fronts == 1 &&
          reports == 1 && releases == 0 && r.GetSize() == 4 && r.Front()->GetBuildingType() == 1 &&
          r.GetCurrentBuildProgress() == 129 && !r.units_q8[1] && r.overflow_q8 == 39 &&
          !r.salvage_q8 && r.previous_type_hash == units[1] && r.GetConstructionPlot(1) == 502,
          "one completion, next order activated exactly once and no repeated reservation");
    check(!r.DoTurnActivate({10, buildings[1]}, 50, 50) && r.GetCurrentBuildProgress() == 168 &&
          !r.overflow_q8 && !r.salvage_q8 && fronts == 1, "next activation spends overflow once with restored non-wonder multiplier");

    const Hash new_units[]{units[1], units[0], 0xaabbccdd}, new_buildings[]{buildings[1]};
    const Hash new_features[]{features[1], features[0]};
    ProductionStream changed{map, {new_buildings}, {new_units}, {districts}, {projects}, new_features};
    std::istringstream reload(bytes);
    changed.Read(reload, r);
    check(r.GetAt(0)->GetUnitType() == 0 && r.GetAt(1)->GetBuildingType() == 0 &&
          r.units_q8 == std::vector<Id>{255, -7, 0} && r.buildings_q8 == std::vector<Id>{129} &&
          r.unit_modifiers[1].production_q8 == -125 && r.unit_modifiers[1].formation_discount_q8 == 126 &&
          r.unit_modifiers[1].extra_copies == 3 && r.GetConstructionPlot(0) == 502 &&
          r.district_feature_multipliers_q8[0] == 120 && r.wonder_feature_multipliers_q8[1] == 121 &&
          r.valid_wonder_features[0] && r.valid_district_features.front().second == 0 &&
          r.district_building_modifiers == q.district_building_modifiers &&
          r.strategic_resource_modifier_q8 == -132 && r.ignore_strategic_resources,
          "definition hashes remap progress, sites, modifiers and flags across catalog changes");

    const auto moved = BuildQueue::MoveAssign(r, std::move(q)).GetSize();
    check(moved == 5 && q.GetSize() == 5 && !r.pending_front && q.pending_front && q.units_q8.empty() &&
          q.unit_modifiers.empty() && r.effects.report && &r.GetCity() == &owner && save(r) == bytes,
          "move preserves destination bindings and pending check, copies orders and transfers indexed arrays");
    BuildQueue::MoveAssign(r, std::move(r));
    BuildQueue::DoTurnDeactivate(r);
    check(save(r) == bytes && fronts == 1 && releases == 0 && reports == 1,
          "self assignment and deactivation preserve the loaded queue");
}

void queries() {
    using namespace BuildQueue;
    GameCore::City::BuildQueue q;
    q.Reset({2, 2, 1, 1, 2});
    check(!GetCurrentProductionTypeHash(q, types), "empty queue hash");
    for (const auto& [item, expected] : std::initializer_list<std::pair<ProductionItem, Hash>>{
            {{Kind::unit, 0}, units[0]}, {{Kind::building, 1}, buildings[1]}, {{Kind::district, 0}, districts[0]},
            {{Kind::project, 0}, projects[0]}, {{Kind::unit, -1}, 0}, {{Kind(91), 0}, 0}}) {
        q.entries = {{item}};
        check(GetCurrentProductionTypeHash(q, types) == expected, "hash from current directive and exact index");
    }
    q.SetConstructionPlot(1, 502);
    q.SetZoningPlot(0, 503);
    check(HasBeenPlaced(q, buildings[1], types) && HasBeenPlaced(q, districts[0], types) &&
          !HasBeenPlaced(q, 0, types) && !HasBeenPlaced(q, projects[0], types) &&
          GetConstructionPlot(q, 1, types) == 502 && GetConstructionPlot(q, buildings[1], types) == 502 &&
          GetConstructionPlot(q, districts[0], types) == 503 && GetConstructionPlot(q, units[1], types) == -1,
          "building lookup wins ties, district fallback by hash, unknown types absent");

    q.entries = {{{Kind::unit, 1}}};
    q.previous_type_hash = projects[0];
    BuildRequest order;
    CityBuildOperation{}.MakeBuilding(0, order);
    std::vector<int> events;
    q.effects.release_reservation = [&](const GameCore::City::BuildQueueNode& old) {
        check(old.GetUnitType() == 1 && q.GetSize() == 1, "release previous front before copying");
        order.parameters->SetBuildingType(1);
        events.push_back(1);
    };
    q.effects.new_front[1] = [&] {
        check(!q.pending_front && q.Front()->GetBuildingType() == 1, "check the copied front");
        events.push_back(2);
        return true;
    };
    q.effects.report = [&](auto) { events.push_back(3); };
    PushFront(q, order);
    check(events == std::vector<int>{1, 2, 3} && q.GetSize() == 2 && q.GetAt(1)->GetUnitType() == 1 &&
          q.previous_type_hash == projects[0], "front insertion order and previous type");
    q.effects.uninitializing = true;
    q.effects.release_reservation = {};
    PushFront(q, order);
    check(q.pending_front && events.size() == 3 && q.GetSize() == 3, "shutdown defers the front check");
}

void rejected() {
    GameCore::City::BuildQueue q;
    q.Reset({2, 2, 1, 1, 2});
    q.entries = {{{Kind::building, 12}}, {{Kind(-8), 5}}, {{Kind::district, 0}}};
    q.overflow_q8 = 8;
    q.salvage_q8 = 11;
    auto bytes = save(q);
    bytes.replace(8, 4, words({123}));
    std::istringstream in(bytes);
    types.Read(in, q);
    check(q.GetSize() == 3 && q.Front()->item == ProductionItem{Kind::building, -1} &&
          q.GetAt(1)->item == ProductionItem{Kind(-8), -1} && q.GetAt(2)->GetDistrictType() == 0,
          "unknown operation tag ignored, missing definitions retained as -1");
    for (auto invalid : {false, true}) {
        const auto before = save(q);
        bool caught = false;
        try { q.DoTurnActivate({}, 51, 52); }
        catch (const std::out_of_range&) { caught = !invalid; }
        catch (const std::invalid_argument&) { caught = invalid; }
        check(caught && save(q) == before, "unresolvable front rejects activation before spending carry");
        q.PopFront();
    }
    std::istringstream short_record(bytes.substr(0, 45));
    bool caught = false;
    try { types.Read(short_record, q); }
    catch (const std::runtime_error&) { caught = true; }
    check(caught && q.GetSize() == 1 && !q.overflow_q8, "short queue leaves reset and fully read nodes");
    q.units_q8.clear();
    caught = false;
    try { save(q); }
    catch (const std::invalid_argument&) { caught = true; }
    check(caught, "refuse misaligned definition vectors");
}

void versions() {
    for (Hash v = 1; v <= 16; ++v) {
        std::string bytes = words({v, 0, 1});
        if (v >= 2) bytes += words({51});
        bytes += words({52, 53});
        if (v >= 10) {
            bytes += words({54});
            if (v >= 15) bytes += words({55});
            bytes += words({56, 57});
        }
        if (v >= 12) bytes += words({58, 59});
        if (v >= 11) bytes += words({0, 0});
        bytes += words({0, 0, 0, 0, 0, 0, 0, 0});
        if (v >= 6) bytes += words({1, districts[0], 64});
        bytes += words({0, 0, 99});
        if (v >= 16) bytes += words({101});
        bytes += words({0});
        bytes += v >= 4 ? words({1, units[0], 41}) : words({92});
        if (v >= 7) bytes += words({1, projects[0], 65});
        else if (v >= 5) bytes += words({66});
        if (v >= 8) bytes += words({33});
        if (v >= 9) bytes.push_back(1);
        if (v >= 13) bytes += words({67});
        if (v >= 14) bytes += words({1, v, districts[0], 68});
        std::istringstream in(bytes + "end");
        GameCore::City::BuildQueue q;
        types.Read(in, q);
        check(in.get() == 'e' && q.IsEmpty() && q.wonder_q8 == (v >= 2 ? 51 : 0) &&
              q.river_district_q8 == 52 && q.river_wonder_q8 == 53 && q.building_q8 == (v >= 10 ? 54 : 256) &&
              q.non_wonder_q8 == (v >= 15 ? 55 : 256) && q.adjacent_city_river_district_q8 == (v >= 12 ? 59 : 256) &&
              q.district_multipliers_q8[0] == (v >= 6 ? 64 : 256) && q.overflow_q8 == 99 &&
              q.salvage_q8 == (v >= 16 ? 101 : 0) && q.unit_modifiers[0].formation_discount_q8 == (v >= 4 ? 41 : 0) &&
              q.project_multipliers_q8[0] == (v >= 7 ? 65 : v >= 5 ? 66 : 256) &&
              q.previous_type_hash == (v >= 8 ? 33u : 0u) && q.ignore_strategic_resources == (v >= 9) &&
              q.strategic_resource_modifier_q8 == (v >= 13 ? 67 : 0) &&
              q.district_building_modifiers.size() == (v >= 14 ? 1u : 0u), "legacy version gates");
    }
}

// Optional offline comparisons. Only these captures have these offsets and
// counts. Infer the original collection order from their hash-indexed arrays.
void archived(const std::filesystem::path& root) {
    const auto component = [&](const std::string& file, int offset, int size) {
        std::ifstream in(root / (file + "-player-0-0.bin"), std::ios::binary);
        std::string data(size, 0);
        if (!in.seekg(offset).read(data.data(), size)) throw std::runtime_error("cannot read " + file);
        return data;
    };
    constexpr int empty_size = 8054;
    std::istringstream sample(component("linux-granary-growth/native-1/action/before", 7257, empty_size + 36));
    const auto catalog = [&](int offset, Hash count) {
        sample.seekg(offset);
        Hash n;
        MessageStream::Read(sample, n);
        check(n == count, "unexpected archived catalog");
        std::vector<Hash> keys(n);
        for (auto& key : keys) {
            MessageStream::Read(sample, key);
            sample.ignore(4);
        }
        return keys;
    };
    const auto b = catalog(588, 109), u = catalog(2122, 116), d = catalog(3054, 28);
    const auto p = catalog(3282, 34), f = catalog(84, 31);
    const ProductionStream codec{map, {b}, {u}, {d}, {p}, f};
    const auto encode = [&](const GameCore::City::BuildQueue& queue) {
        std::ostringstream out;
        codec.Write(out, queue);
        return out.str();
    };
    struct Capture {
        std::string prefix, before, after;
        int start, end;
        ProductionItem item;
        ProductionRules rules;
        int selected, base;
    };
    for (const Capture& row : std::initializer_list<Capture>{
        {"linux-granary-growth/native-1/action/", "before", "granary-round-1/after", 7257, 7201,
            {Kind::building, 3}, {65, 0xd26a83b4}, 1024, 1024},
        {"linux-settler-production/native-1/action/", "before", "after", 7257, 7257,
            {Kind::unit, 0}, {80, 0xd0649d28}, 1280, 1280},
        {"linux-city-builder/frozen-26d65f2/source/artifacts/native-city-builder-1/action/city-builder-",
            "selected", "completed", 7257, 7313, {Kind::unit, 1}, {50, 0x11d57532}, 13313, 13057},
        {"linux-city-scout/frozen-5963fb92/source/artifacts/native-city-scout-2/action/city-builder-",
            "selected", "completed", 7257, 7313, {Kind::unit, 20}, {30, 0x6f961899}, 8193, 7937},
        {"linux-city-scout/frozen-5963fb92/source/artifacts/native-city-warrior-1/action/city-builder-",
            "selected", "completed", 7257, 7313, {Kind::unit, 21}, {40, 0xe9b57b30}, 10753, 10497},
        {"linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1/action/city-monument-",
            "selected", "completed", 7257, 7257, {Kind::building, 0}, {60, 0x874bf3a0}, 14592, 14336},
        {"linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action/city-campus-",
            "selected", "completed", 7261, 7261, {Kind::district, 2}, {63, 0x71d9cd60}, 16641, 16385}}) {
        const auto before = component(row.prefix + row.before, row.start,
                                      empty_size + (row.item.kind == Kind::unit ? 40 : 36));
        std::istringstream in(before);
        GameCore::City::BuildQueue queue;
        codec.Read(in, queue);
        check(queue.GetSize() == 1 && queue.Front()->item == row.item && encode(queue) == before,
              "full archived queue before production");
        GameCore::City::Buildings city;
        city.entries.resize(b.size());
        BuildingCompletion completion{city, 0};
        if (row.rules.type_hash == buildings[0]) {
            queue.AddProgress(row.rules, 257, 129, true, &completion);
            check(encode(queue) == component(row.prefix + "progress", row.start, empty_size + 36),
                  "full intermediate Monument queue");
        }
        GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
        GameCore::Map::Improvement::Yields world{map, defs};
        std::vector<ZoningDefinition> zones(d.size());
        zones[2] = {.hash = d[2], .cost = 63};
        GameCore::Player::Districts player{zones, std::vector<Id>(d.size())};
        PlotYield::DistrictState campus{2};
        DistrictWork site{campus, 503, 63};
        GameCore::City::Districts work{player, world, {&site}, 502};
        if (row.item.kind == Kind::district) queue.effects.districts = &work;
        check(queue.DoTurnActivate(row.rules, row.selected, row.base, &completion), "archived completion");
        if (encode(queue) != component(row.prefix + row.after, row.end, empty_size))
            throw std::runtime_error("queue mismatch after production in " + row.prefix);
    }
    std::cout << "Matched 15 archived queue records across seven production orders\n";
}

} // namespace

int main(int argc, char** argv) try {
    nodes();
    variants();
    rows();
    mixed();
    queries();
    rejected();
    versions();
    if (argc == 2) archived(argv[1]);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
