#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameEffects/Effects/Plot.hpp"
#include "YieldEffectFixture.hpp"
#include "CityProductionFixture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Database/Sqlite.hpp"
#include "GameEffects/Collections/Roster.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation::PlotYield;
using namespace Simulation::PlotEffects;
constexpr auto high = std::numeric_limits<Index>::max();
constexpr auto low = std::numeric_limits<Index>::min();

void check(bool result, const char* label) {
    if (!result) throw std::runtime_error(label);
}

struct Fixture {
    GameCore::Map::IInstance map{5, 5, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    const GameCore::Map::IInstance::Plot& center = *map.GetPlot(0, 2);
    Plot& plot = rules.plots.at(center.index);
    PlotTarget target{&rules, [&] { return center.location; }};
    Player player;

    Fixture() {
        defs.yields = {{food}, {production}, {gold}};
        defs.terrains = {{101, false, {0, 1}}};
        defs.terrain_class_count = 2;
        defs.improvements = {{201}, {202}};
        rules.players.slots[0] = {0, &player};
        rules.cities.push_back({{0, 7}, center.index});
        plot.owner = 0;
        plot.city_id = 7;
        plot.terrain = 0;
        plot.improvement = 0;
    }

    Index index(Index direction) const {
        return map.GetAdjacentPlot(center.location, direction)->index;
    }
    Index get(Index yield) const { return rules.GetYield(center, yield, -1); }
};

void properties() {
    Property value{21, 0x1234567800000001ULL, 0x20000000, std::make_shared<PropertyMap>()};
    value.Set(-3);
    check(value.type == 2 && value.bits == 0x12345678fffffffdULL && !value.flags
        && !value.entries && value.AsInt() == -3, "integer store replaces low word and flags");
    value.Clear();
    check(!value.type && !value.bits && !value.flags, "clear all variant fields");

    Fixture f;
    auto& root = f.plot.EditDynamicProperties();
    check(&root == &f.plot.EditDynamicProperties() && root.empty(), "create plot map only once");
    const auto edit = [&] { return f.plot.EditDynamicProperties(improvement_properties); };
    const auto mask = [&] { return f.plot.GetDynamicProperties(improvement_properties).at(directions).AsUnsigned(); };
    auto* entries = edit();
    check(entries && entries->empty() && root.at(improvement_properties).type == 10
        && f.plot.EditDynamicProperties(improvement_properties) == entries, "create nested map once");
    root[improvement_properties].type = 22;
    check(edit() == entries, "second keyed tag accepted");
    root[improvement_properties].type = 2;
    check(!edit() && root[improvement_properties].type == 2,
        "existing noncontainer is left untouched");
    root.erase(improvement_properties);
    check(f.plot.EditDynamicProperties(root_properties) != &root && root.contains(root_properties),
        "mutable keyed accessor always looks up the key");

    GameEffects::Effects::AdjustImprovementProperty effect;
    check(effect.Initialize({.amount_q8 = -1, .key = "Directions"})
        && effect.key == directions && effect.amount == -1, "name hash and negative Q8 floor");
    check(!effect.Apply({}) && !effect.Remove({&f.rules})
        && !effect.Apply({&f.rules, [] { return Simulation::PlotCoord::Default(); }})
        && !root.contains(improvement_properties), "rejected targets allocate nothing");
    f.plot.improvement = -1;
    check(effect.Apply(f.target) && mask() == 0xffffffffu,
        "owner pointer is sufficient without an improvement type");
    check(effect.Remove(f.target) && mask() == 0
        && f.plot.GetDynamicProperties(improvement_properties).contains(directions), "zero is written, key retained");
    check(effect.Remove(f.target) && mask() == 1, "subtract from current value");
    (*edit())[directions].Set(low);
    check(effect.Apply(f.target) && mask() == high, "property addition wraps");
    (*edit())[directions].flags = 0x20000000;
    check(effect.Apply(f.target) && mask() == 0xffffffffu, "array read converts to zero");
    check(effect.Initialize({}) && effect.key == 0xffffffffu && effect.amount == 0, "key defaults");
}

void adjacent_grant() {
    Fixture f;
    GameEffects::Effects::GrantImprovementAdjacentYields grant;
    check(grant.Initialize({}) && grant.scaling_factor == 100, "default scaling factor");
    check(!grant.Apply({}) && !grant.Remove({&f.rules})
        && !grant.Remove({&f.rules, [] { return Simulation::PlotCoord::Default(); }})
        && !f.plot.properties, "missing subject and invalid location");
    check(!grant.Apply({&f.rules, f.target.location, [] { return Property{}; }})
        && f.plot.properties && f.plot.GetDynamicProperties(improvement_properties).empty(),
        "map factory failure follows nested map creation");
    check(grant.Remove(f.target) && f.plot.GetDynamicProperties(improvement_properties).empty(),
        "removal skips absent value");

    f.rules.features.changes[f.index(0)] = {3, -3, high};
    f.rules.features.changes[f.index(1)] = {3, -3, high};
    f.rules.features.changes[f.index(5)] = {-1, 1, 0};
    int lookups = 0;
    f.target.location = [&] { ++lookups; return f.center.location; };
    check(grant.Initialize({.scaling_factor_q8 = 50 * 256 + 255})
        && grant.scaling_factor == 50 && grant.Apply(f.target) && lookups == 8,
        "validate, resolve and enumerate all six directions");
    check(f.get(0) == 2 && f.get(1) == -2 && f.get(2) == high - 1,
        "64-bit product and signed truncation for each neighboring yield");
    const auto& properties = f.plot.GetDynamicProperties(improvement_properties);
    check(properties.at(yield_changes).AsMap()->size() == 3, "one key per yield");
    f.rules.features.changes[f.index(0)][0] = 11;
    check(f.get(0) == 2, "stored grant does not track neighbor edits");
    f.plot.pillaged = true;
    check(f.get(0) == 0, "pillage hides stored grant");
    f.plot.pillaged = false;
    // Check both direction order and that the previous grant survives until the scan finishes.
    f.defs.improvements[1].appeal_yield = food;
    f.defs.improvements[1].appeal_percent = 100;
    std::vector<Index> visited;
    for (Index dir : {0, 3, 5}) f.rules.plots.at(f.index(dir)).improvement = 1;
    f.rules.unowned_appeal = [&](const GameCore::Map::IInstance::Plot& neighbor) {
        check(f.get(0) == 2, "old grant readable throughout scan");
        visited.push_back(neighbor.index);
        return 0;
    };
    check(grant.Initialize({}) && grant.Apply(f.target)
        && visited == std::vector<Index>{f.index(0), f.index(3), f.index(5)}
        && f.get(0) == 13 && f.get(1) == -5 && f.get(2) == -2,
        "ordered rescan replaces map and wraps accumulated values");
    check(grant.Remove(f.target) && f.get(0) == 0 && properties.at(yield_changes).type == 0
        && !properties.at(yield_changes).entries && grant.Remove(f.target),
        "removal clears the value without erasing the key");

    Fixture edge;
    edge.defs.yields = {{food}, {food}};
    edge.rules.features.fallback = {1, 2};
    const auto& location = *edge.map.GetPlot(0, 0);
    auto& plot = edge.rules.plots.at(location.index);
    plot.improvement = 0;
    check(grant.Apply({&edge.rules, [&] { return location.location; }})
        && plot.GetDynamicProperties(improvement_properties).at(yield_changes).AsMap()->at(food).AsInt() == 12,
        "edge skips two missing plots and accumulates duplicate definition hashes");
}

void city_yields() {
    Fixture f;
    auto& city = f.rules.cities.front();
    GameCore::Player::Religion religion{0};
    GameCore::City::Instance record{{0, 7}, religion};
    city.buildings = &record.buildings;
    record.plot_state.per_flood.resize(3);
    record.ChangeYieldPerFlood(GameCore::YieldTypes(-1), high);
    record.ChangeYieldPerFlood(GameCore::YieldTypes(3), 1);
    check(city.GetYieldPerFlood(-7) == low && city.GetYieldPerFlood(0) == 0,
        "invalid flood indices share the mutable fallback");
    GameCore::Map::River::Instance river{2, {}, {{1, 1, 0}, {4, 1, 1}}};
    f.plot.floodplain_river = &river;
    Simulation::Test::YieldEffectFixture args;
    auto flood = args.Create<GameEffects::Effects::AdjustCityYieldPerFlood>("YIELD_PRODUCTION", "2.75");
    check(flood->Apply(&record)
        && city.GetYieldPerFlood(1) == 2 && f.get(1) == 4, "flood history uses live amount");
    auto& neighbor = f.rules.plots.at(f.index(1));
    neighbor.improvement = 1;
    neighbor.owner = 0;
    neighbor.pillaged = true;
    GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements adjacent;
    check(adjacent.Initialize({.amount_q8 = 3 * 256, .yield = 1, .terrain = 0, .improvement = 1})
        && adjacent.Apply(city) && f.get(1) == 7, "terrain bonus on a pillaged neighbor");
    GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement classes;
    check(classes.Initialize({.amount_q8 = 4 * 256, .yield = 1, .improvement = 0})
        && classes.Apply(city) && f.get(1) == 15, "two terrain classes");
    check(adjacent.Remove(city) && f.get(1) == 12 && flood->Remove(&record) && f.get(1) == 8
        && classes.Remove(city) && f.get(1) == 0, "removal changes live plot calculations");
    city.AddCityTerrainModifier(0, -1, 1, 5);
    city.AddCityTerrainModifier(0, 0, 1, 0);
    city.AddCityTerrainModifier(0, 0, 1, -1);
    city.AddCityTerrainModifier(-1, 2, 1, 4);
    city.AddCityTerrainModifier(1, 3, 2, 5);
    city.AddCityTerrainModifier(2, 4, 2, 6);
    city.RemoveCityTerrainModifier(-1, -1, 1, 4);
    city.RemoveCityTerrainModifier(-1, 2, 1, 0);
    check(city.terrain_modifiers.size() == 3, "terrain entry guards");
    city.RemoveCityTerrainModifier(9, 9, 1, 5);
    check(city.terrain_modifiers.size() == 1 && city.terrain_modifiers[0].terrain == -1,
        "yield ignored, amount match drops the suffix");
    city.RemoveCityTerrainModifier(9, 2, 7, 1);
    check(city.terrain_modifiers.empty(), "improvement alone matches");
    city.AddYieldPerTerrainClassCitiesImprovement(-1, 0, 1);
    city.AddYieldPerTerrainClassCitiesImprovement(2, -1, 1);
    city.AddYieldPerTerrainClassCitiesImprovement(2, 1, 0);
    city.AddYieldPerTerrainClassCitiesImprovement(2, 1, -4);
    city.AddYieldPerTerrainClassCitiesImprovement(1, 0, 3);
    city.RemoveYieldPerTerrainClassCitiesImprovement(-1, 1, 0);
    check(city.class_modifiers.size() == 3 && classes.Remove(city)
        && city.class_modifiers.size() == 1 && city.class_modifiers[0].change.amount == 0,
        "class effect negates its amount and truncates on a lone amount match");
    city.RemoveYieldPerTerrainClassCitiesImprovement(2, 5, 99);
    check(city.class_modifiers.empty(), "class yield alone matches");
}

void person_resource() {
    Fixture f;
    f.defs.resources = {{301, 401, "bonus"}};
    f.defs.great_person_classes = {1};
    f.plot.resource = 0;
    f.player.unlocked = {true};
    GreatPeople people{{{1, 0}, {1, 1}, {1, 0}}};
    f.rules.great_people = &people;
    auto& p = f.player;
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(-1, 1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, -1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, -1, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, 0);
    check(p.resource_modifiers.size() == 1, "invalid references rejected, zero is stored");
    GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource effect;
    check(effect.Initialize({.amount_q8 = 3 * 256, .yield = 2, .person_class = 1, .resource = 0})
        && effect.Apply(p) && f.get(2) == 6 && effect.Remove(p) && f.get(2) == 12,
        "resource effect removal passes the same positive amount as application");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 1, -3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -4);
    check(p.resource_modifiers.size() == 3, "all four fields required for negative branch");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -3);
    check(p.resource_modifiers.size() == 1 && f.get(2) == 0, "first exact match drops the suffix");
}

void district_bonuses() {
    using namespace Simulation::Modifiers;
    namespace def = GameCore::Definition;
    auto fixture = std::make_unique<Simulation::Test::CityProductionFixture>();
    auto& f = *fixture;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    auto hub = std::make_unique<def::District>();
    hub->SetDistrictType("DISTRICT_COMMERCIAL_HUB");
    hub->SetCollectionIndex(1);
    const_cast<def::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions()).push_back(std::move(hub));
    auto mountain = std::make_unique<def::Terrain>();
    mountain->SetTerrainType("TERRAIN_GRASS_MOUNTAIN");
    mountain->SetCollectionIndex(2);
    const_cast<def::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(mountain));
    auto jungle = std::make_unique<def::Feature>();
    jungle->SetFeatureType("FEATURE_JUNGLE");
    jungle->SetCollectionIndex(1);
    const_cast<def::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions()).push_back(std::move(jungle));

    ModifierRegistry registry;
    for (auto name : {"EFFECT_TERRAIN_ADJACENCY", "EFFECT_FEATURE_ADJACENCY", "EFFECT_DISTRICT_ADJACENCY"})
        registry.rows.push_back({0, GameCore::Utilities::MakeHash(name), 1});
    RegisterEffects(registry, f.effects);
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == 3, "one factory per adjacency product");
    auto& rows = f.city.plot_state.dynamic_adjacency;
    const auto create = [&](unsigned index) {
        auto effect = registry.effects[index]->create(f.definition, f.owner);
        check(effect && !effect->apply(f.owner, 0) && !effect->remove(f.owner, 0),
            "reject subjects without a city");
        return std::move(*effect);
    };
    // Commercial Hub arguments from adjacent districts, Amazon and Machu Picchu.
    f.definition->arguments = {{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"},
        {"Amount", "1"}, {"Description", "LOC_DISTRICT_DISTRICT_1_GOLD"}};
    auto district = create(0);
    f.definition->arguments = {{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"},
        {"Amount", "1"}, {"FeatureType", "FEATURE_JUNGLE"}, {"Description", "LOC_DISTRICT_JUNGLE_2_GOLD"}};
    auto feature = create(1);
    f.definition->arguments = {{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"},
        {"Amount", "1"}, {"TerrainType", "TERRAIN_GRASS_MOUNTAIN"}, {"Description", "LOC_BUILDING_MACHU_PICCHU_GOLD"}};
    auto terrain = create(2);
    f.definition->arguments.clear();
    Simulation::DistrictConstruction::Placed commercial{f.yields, *f.p, 0};
    Simulation::DistrictConstruction::Placed neighbor{f.yields, *f.neighbor(0), 0};
    const auto place = [&](auto& district, int type) {
        auto& plot = district.yields.plot;
        district.work.SetLocation(f.map, plot.location.x, plot.location.y);
        district.work.SetCity(f.city);
        district.work.SetType(type);
        f.city.plot_state.districts.push_back(&district.state);
        auto& tile = f.yields.plots.at(plot.index);
        tile.district = &district.state;
        tile.owner = 0;
        tile.city_id = f.city.key.id;
    };
    place(commercial, 1);
    commercial.work.SetComplete(true, false, nullptr);
    Simulation::CityYields cityYields{f.city.city, f.city.citizens, f.city.queue, f.yields, f.city.plot_state};
    const auto total = [&] { return commercial.yields.GetYield(2); };
    auto subject = f.objects.MakeObject(&f.city);
    check(district.apply(subject, 0) && feature.apply(subject, 1) && terrain.apply(subject, 2)
        && rows.size() == 3 && rows[0].m_bAdjacentDistrict
        && int(rows[1].m_eFeatureType) == 1 && int(rows[2].m_eTerrainType) == 2
        && rows[0].m_szDescription == "LOC_DISTRICT_DISTRICT_1_GOLD" && rows[1].m_szDescription == "LOC_DISTRICT_JUNGLE_2_GOLD"
        && rows[2].m_szDescription == "LOC_BUILDING_MACHU_PICCHU_GOLD" && total() == 0, "startup order and owned descriptions");
    place(neighbor, 2);
    f.other(1).terrain = 2;
    f.other(2).feature = 1;
    check(total() == 2, "mountain and rainforest, adjacent district unfinished");
    neighbor.work.SetComplete(true, false, nullptr);
    check(total() == 3 && cityYields.CalculateYieldFromDistricts(2).total_q8 == 3 * 256
        && commercial.yields.GetYield(1) == 0 && f.yields.GetDistrictYieldFrom(2, 2, f.p) == 0,
        "district completion and yield selectors");
    f.other(3).terrain = 2;
    f.other(2).feature = -1;
    check(total() == 3 && feature.remove(subject, 1) && terrain.remove(subject, 2) && total() == 1
        && district.remove(subject, 0) && total() == 0 && rows.empty()
        && cityYields.CalculateYieldFromDistricts(2).total_q8 == 0, "live map changes and independent removals");

    GameEffects::Effects::DistrictAdjacency fractional;
    f.definition->arguments = {{"Amount", "-1.25"}, {"TilesRequired", "2.75"},
        {"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"}};
    check(fractional.Initialize(f.params) && fractional.Apply(&f.city) && rows.back().m_iAmount == -2
        && rows.back().m_iTilesRequired == 2 && total() == -1 && fractional.Remove(&f.city),
        "negative Q8 floor before tile division");
    f.definition->arguments = {{"DistrictType", "UNKNOWN"}};
    check(fractional.Initialize(f.params) && fractional.Apply(&f.city) && int(rows.back().m_eDistrict) == -1
        && int(rows.back().m_eYield) == -1 && rows.back().m_iTilesRequired == 1 && !rows.back().m_iAmount
        && rows.back().m_szDescription.IsEmpty() && fractional.Remove(&f.city) && rows.empty(), "default adjacency arguments");

    Arguments args{.amount_q8 = 5 * 256 + 1, .yield = 2, .improvement = 1,
        .tiles_required_q8 = 2 * 256 + 255, .district = 1};
    args.description = "LOC_ADJACENCY_DESCRIPTION_TEST";
    f.plot.river = true;
    f.other(4).improvement = 1;
    auto* city = &f.city;
    GameEffects::Effects::RiverAdjacency river;
    GameEffects::Effects::ImprovementAdjacency improvement;
    check(river.Initialize(args) && river.Apply(city) && total() == 5
        && rows.back().m_iTilesRequired == 1, "river always uses one tile");
    check(improvement.Initialize(args) && improvement.Apply(city) && total() == 7
        && rows.size() == 2 && rows[0].m_szDescription == args.description.c_str()
        && rows[1].m_szDescription == args.description.c_str(), "one matching improvement");
    args.amount_q8 = 7 * 256;
    args.tiles_required_q8 = 256;
    check(improvement.Initialize(args) && improvement.Apply(city) && total() == 14
        && improvement.Remove(city) && total() == 5 && river.Remove(city) && total() == 0
        && rows.empty(), "remove every matching improvement bonus");
}

void stock(const char* path) {
    using namespace Simulation::Modifiers;
    sqlite3* raw = nullptr;
    const auto rc = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!rc, "open gameplay rules read-only");
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    Simulation::Test::CityProductionFixture f;
    f.game.players[0].id = 0;
    auto& context = f.catalog.context;
    context.m_pkDefinitions.reset();
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.StartupGame();
    {
        Collections::City city{f.objects.MakeObject(&f.city), f.city.key};
        Collections::Player player{f.objects.MakeObject(&f.game.players[0]), 0};
        player.cities.push_back(&city);
        Collections::Roster roster;
        roster.player = [&](int id) { return id == player.id ? &player : nullptr; };
        EffectBindings bindings;
        const auto name = "COLLECTION_PLAYER_CITIES";
        auto factory = roster.Factory(GameCore::Utilities::MakeHash(name), name);
        bindings.modifiers.collections.push_back(std::make_shared<CollectionFactory>(factory.value()));
        GameEffects::Instance game(f.objects.pool, std::move(bindings));
        auto& system = game.GetModifierSystem();
        const auto calls = f.gameplay.GetCallCount();
        const auto& rows = f.city.plot_state.dynamic_adjacency;
        const auto links = game.GetDatabaseUtility().GetModifierDefinitions(R"(
            SELECT ModifierId FROM (
                SELECT ModifierId FROM BuildingModifiers UNION ALL SELECT ModifierId FROM TraitModifiers
            ) JOIN Modifiers USING (ModifierId) JOIN DynamicModifiers USING (ModifierType)
            WHERE EffectType IN ('EFFECT_TERRAIN_ADJACENCY','EFFECT_FEATURE_ADJACENCY','EFFECT_DISTRICT_ADJACENCY')
            ORDER BY Modifiers.rowid)");
        check(links.size() == 30, "stock building and trait adjacency links");
        int mountains = 0, terrain = 0, features = 0, districts = 0;
        for (const auto& link : links) {
            const auto& id = link->GetId();
            const auto& owner = id == "STAVE_CHURCH_FAITHWOODSADJACENCY" ? city.object : player.object;
            auto attached = system.AttachModifier(owner, id, true);
            check(!attached.code && attached.modifier && attached.modifier->GetSubjects() == Objects{city.object}
                && rows.size() == 1, id.c_str());
            const auto& bonus = rows.front();
            check(int(bonus.m_eDistrict) >= 0 && int(bonus.m_eYield) >= 0 && bonus.m_iAmount == 1 && bonus.m_iTilesRequired == 1
                && !bonus.m_szDescription.IsEmpty(), id.c_str());
            terrain += int(bonus.m_eTerrainType) >= 0;
            features += int(bonus.m_eFeatureType) >= 0;
            districts += bonus.m_bAdjacentDistrict;
            if (id.starts_with("MACHUPICCHU_")) {
                check(int(bonus.m_eTerrainType) >= 0, id.c_str());
                ++mountains;
            }
            system.ClearModifier(attached.modifier);
            attached.modifier.reset();
            check(rows.empty(), id.c_str());
        }
        check(mountains == 15 && terrain == 19 && features == 5 && districts == 6, "stock dynamic selectors");
        check(f.gameplay.GetCallCount() == calls, "adjacency products consume no gameplay random draws");
    }
    context.ShutdownGame();
    context.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void permissions() {
    CityState city{{0, 7}};
    city.AddCityValidTerrainImprovement(-1, 2);
    city.AddCityValidTerrainImprovement(3, -1);
    city.AddCityValidTerrainImprovement(3, 4);
    city.RemoveCityValidTerrainImprovement(-1, 4);
    check(city.valid_terrains.size() == 1 && city.HasCityValidTerrainImprovement(3, 4)
        && !city.HasCityValidTerrainImprovement(4, 3), "valid terrain guards and key order");
    GameEffects::Effects::AdjustImprovementValidTerrain terrain;
    check(terrain.Initialize({.terrain = 5, .improvement = 1}) && terrain.Apply(city)
        && city.HasCityValidTerrainImprovement(1, 5), "terrain permission applied");
    city.AddCityValidTerrainImprovement(2, 6);
    check(terrain.Remove(city) && city.valid_terrains.size() == 1, "terrain permission truncates");
    city.RemoveCityValidTerrainImprovement(9, 4);
    check(city.valid_terrains.empty(), "terrain alone matches");
    auto live = std::make_unique<Simulation::Test::CityProductionFixture>();
    auto& owner = live->city;
    using GameCore::ImprovementTypes;
    for (int id : {-1, 2, 3, 2}) owner.AddCityAllowedImprovement(ImprovementTypes(id));
    owner.RemoveCityAllowedImprovement(ImprovementTypes(2));
    check(owner.plot_state.allowed_improvements == std::vector<Index>{-1, 3, 2}
        && owner.GetCityAllowedImprovement(ImprovementTypes(2)), "only the first allowance is removed");
    owner.RemoveCityAllowedImprovement(ImprovementTypes(2));
    owner.RemoveCityAllowedImprovement(ImprovementTypes(2));
    check(!owner.GetCityAllowedImprovement(ImprovementTypes(2)) && owner.GetCityAllowedImprovement(ImprovementTypes(-1))
        && owner.GetCityAllowedImprovement(ImprovementTypes(3)), "unconditional insertion and absent removal");
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2) stock(argv[1]);
        properties();
        adjacent_grant();
        city_yields();
        person_resource();
        permissions();
        district_bonuses();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}


// XP2 test 0x25ef540 AdjustCityYieldPerTerrainClassCitiesImprovement::AdjustCityYieldPerTerrainClassCitiesImprovement

// XP2 test 0x2490b80 AdjustImprovementProperty::AdjustImprovementProperty

// XP2 test 0x25f7930 AdjustImprovementValidTerrain::AdjustImprovementValidTerrain

// XP2 test 0x24a50b0 AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource

// XP2 test 0x260d7e0 AdjustTerrainYieldFromAdjacentImprovements::AdjustTerrainYieldFromAdjacentImprovements

// XP2 test 0x25a14b0 GrantImprovementAdjacentYields::GrantImprovementAdjacentYields

// XP2 test 0x24f4630 ImprovementAdjacency::ImprovementAdjacency

// XP2 test 0x25a2fd0 RiverAdjacency::RiverAdjacency
