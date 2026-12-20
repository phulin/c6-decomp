#include "GameCore/Player/Religion.hpp"
#include "GameCore/Map/Instance.hpp"
#include "PlotRows.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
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

constexpr auto high = std::numeric_limits<Index>::max();
constexpr auto low = std::numeric_limits<Index>::min();

void check(bool result, const char* label) {
    if (!result) throw std::runtime_error(label);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{5, 5, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    const GameCore::Map::IInstance::Plot& center = *map.GetPlot(0, 2);
    Plot& plot = rules.plots.at(center.index);

    Player player;

    Fixture() {
        defs.yields = {{food}, {production}, {gold}};
        defs.terrains = PlotRows::terrains({{101, false, {0, 1}}});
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

struct PlotSubject final : GameEffects::Objects::ModifierObject, GameEffects::IPlotInterface {
    GameCore::PlotCoord location = Simulation::PlotCoord::Default();
    mutable int lookups = 0;

    GameEffects::PlotReference GetPlot() const override { return nullptr; }
    GameEffects::PlotIndex GetPlotIndex() const override { return -1; }
    GameCore::PlotCoord GetPlotLocation() const override { ++lookups; return location; }
    bool IsFixedLocation() const override { return true; }
    GameEffects::IModifierObjectInterface* QueryInterface(
            const GameEffects::ModifierObjectInterfaceTypeId& type, bool report) override {
        check(report && type == GameEffects::IPlotInterface::GetInterfaceTypeId(), "required plot interface");
        return static_cast<GameEffects::IPlotInterface*>(this);
    }
};

struct MapFixture : Simulation::Test::CityProductionFixture {
    GameCore::Map::Instance active{map, world};
    std::shared_ptr<PlotSubject> target = std::make_shared<PlotSubject>();

    MapFixture() {
        game.map_instance = &active;
        defs.yields = {{food}, {production}, {gold}};
        defs.improvements = {{201}, {202}};
        plot.improvement = 0;
        Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    }

    int index(int direction) const { return neighbor(direction)->index; }
    int get(int yield) const { return yields.GetYield(*p, yield, -1); }
};

void add_improvement(const char* type, unsigned index) {
    auto row = std::make_unique<GameCore::Definition::Improvement>();
    row->SetImprovementType(type);
    row->SetCollectionIndex(index);
    const_cast<GameCore::Definition::ImprovementCollection&>(
        GameCore::Definitions::GetImprovementDefinitions()).push_back(std::move(row));
}

void terrain(const char* type, unsigned index) {
    auto row = std::make_unique<GameCore::Definition::Terrain>();
    row->SetTerrainType(type);
    row->SetCollectionIndex(index);
    const_cast<GameCore::Definition::TerrainCollection&>(
        GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(row));
}

void resource_products() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Simulation::Test::CityProductionFixture f;
    constexpr std::array names{
        "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_TYPE",
        "EFFECT_ADJUST_IMPROVEMENT_PROPERTY",
        "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT",
        "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE",
        "EFFECT_ADJUST_RESOURCE_YIELD_BY_COUNT",
        "EFFECT_ADJUST_YIELD_BY_NUMBER_OF_RESOURCES",
        "EFFECT_ADJUST_BUILDING_FEATURE_YIELD_CHANGE",
        "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT",
        "EFFECT_GRANT_FREE_RESOURCE_FROM_UNIT_PLOT",
        "EFFECT_GRANT_FREE_RESOURCE_IN_CITY",
        "EFFECT_GRANT_FREE_RESOURCE_VISIBILITY",
        "EFFECT_GRANT_TOURISM_PER_EXCESS_LUXURIES",
        "EFFECT_GRANT_YIELD_PER_EXCESS_LUXURIES",
        "EFFECT_GRANT_YIELD_PER_FEATURE_IN_CITY",
        "EFFECT_IMPROVEMENT_ADJACENCY",
        "EFFECT_ADJUST_CITY_ALLOWED_INCOMING_REGIONAL_STACKING",
        "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL",
        "EFFECT_GRANT_IMPROVEMENT_ADJACENT_YIELDS",
        "EFFECT_RIVER_ADJACENCY",
        "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT",
        "EFFECT_ADJUST_EXTRA_ACCUMALATION_TERRAIN",
        "EFFECT_ADJUST_IMPROVEMENT_VALID_TERRAIN",
        "EFFECT_ADJUST_PLAYER_BAN_RESOURCE",
        "EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE",
        "EFFECT_ADJUST_TERRAIN_YIELD_FROM_ADJACENT_IMPROVEMENTS",
    };
    ModifierRegistry registry;
    for (auto it = names.rbegin(); it != names.rend(); ++it)
        registry.rows.push_back({0, MakeHash(*it), 1});
    RegisterEffects(registry, f.effects);
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == names.size(), "one factory per resource, plot and yield product");
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == MakeHash(names[i]), "resource, plot and yield startup order");
        check(bool(factory->create(f.definition, f.owner)), names[i]);
    }
}

void properties() {
    Property value{21, 0x1234567800000001ULL, 0x20000000, std::make_shared<PropertyMap>()};
    value.Set(-3);
    check(value.type == 2 && value.bits == 0x12345678fffffffdULL && !value.flags
        && !value.entries && value.AsInt() == -3, "integer store replaces low word and flags");
    value.Clear();
    check(!value.type && !value.bits && !value.flags, "clear all variant fields");

    MapFixture f;
    check(GameCore::Context::Globals::EditMap() == &f.active, "live map binding");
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

    f.definition->arguments = {{"Amount", "-0.00390625"}, {"Key", "Directions"}};
    auto effect = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>().Create(f.params);
    f.definition->arguments.clear();
    check(effect && !effect->Apply(f.owner, 0) && !effect->Remove(f.target, 0)
        && !root.contains(improvement_properties), "rejected targets allocate nothing");
    f.target->location = f.p->location;
    f.plot.improvement = -1;
    check(effect->Apply(f.target, 0) && mask() == 0xffffffffu,
        "owner pointer is sufficient without an improvement type");
    check(effect->Remove(f.target, 0) && mask() == 0
        && f.plot.GetDynamicProperties(improvement_properties).contains(directions), "zero is written, key retained");
    check(effect->Remove(f.target, 0) && mask() == 1, "subtract from current value");
    (*edit())[directions].Set(low);
    check(effect->Apply(f.target, 0) && mask() == high, "property addition wraps");
    (*edit())[directions].flags = 0x20000000;
    check(effect->Apply(f.target, 0) && mask() == 0xffffffffu, "array read converts to zero");
    check(effect->Initialize(f.params) && effect->Apply(f.target, 0) && edit()->at(0xffffffffu).AsInt() == 0, "key defaults");
}

void adjacent_grant() {
    MapFixture f;
    using Grant = GameEffects::Effects::GrantImprovementAdjacentYields;
    auto grant = Simulation::Test::CreateAmount<Grant>(f, nullptr);
    check(!grant->Apply(f.target, 0) && !grant->Remove(f.target, 0)
        && !f.plot.properties, "missing subject and invalid location");
    f.target->location = f.p->location;
    f.plot.EditDynamicProperties()[improvement_properties].Set(3);
    check(!grant->Apply(f.target, 0), "malformed property map rejected");
    f.plot.EditDynamicProperties().erase(improvement_properties);
    check(grant->Remove(f.target, 0) && f.plot.GetDynamicProperties(improvement_properties).empty(),
        "removal skips absent value");

    f.yields.features.changes[f.index(0)] = {3, -3, high};
    f.yields.features.changes[f.index(1)] = {3, -3, high};
    f.yields.features.changes[f.index(5)] = {-1, 1, 0};
    f.target->lookups = 0;
    f.definition->arguments = {{"ScalingFactor", "50.99609375"}};
    check(grant->Initialize(f.params) && grant->Apply(f.target, 0) && f.target->lookups == 8,
        "validate, resolve and enumerate all six directions");
    check(f.get(0) == 2 && f.get(1) == -2 && f.get(2) == high - 1,
        "64-bit product and signed truncation for each neighboring yield");
    const auto& properties = f.plot.GetDynamicProperties(improvement_properties);
    check(properties.at(yield_changes).AsMap()->size() == 3, "one key per yield");
    f.yields.features.changes[f.index(0)][0] = 11;
    check(f.get(0) == 2, "stored grant does not track neighbor edits");
    f.plot.pillaged = true;
    check(f.get(0) == 0, "pillage hides stored grant");
    f.plot.pillaged = false;
    // Check both direction order and that the previous grant survives until the scan finishes.
    f.defs.improvements[1].appeal_yield = food;
    f.defs.improvements[1].appeal_percent = 100;
    std::vector<Index> visited;
    for (Index dir : {0, 3, 5}) f.yields.plots.at(f.index(dir)).improvement = 1;
    f.yields.unowned_appeal = [&](const GameCore::Map::IInstance::Plot& neighbor) {
        check(f.get(0) == 2, "old grant readable throughout scan");
        visited.push_back(neighbor.index);
        return 0;
    };
    f.definition->arguments.clear();
    check(grant->Initialize(f.params) && grant->Apply(f.target, 0)
        && visited == std::vector<Index>{f.index(0), f.index(3), f.index(5)}
        && f.get(0) == 13 && f.get(1) == -5 && f.get(2) == -2,
        "ordered rescan replaces map and wraps accumulated values");
    check(grant->Remove(f.target, 0) && f.get(0) == 0 && properties.at(yield_changes).type == 0
        && !properties.at(yield_changes).entries && grant->Remove(f.target, 0),
        "removal clears the value without erasing the key");

    f.defs.yields = {{food}, {food}};
    auto& rows = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    rows.clear();
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_FOOD"});
    f.yields.features.fallback = {1, 2};
    const auto& location = *f.map.GetPlot(0, 0);
    auto& plot = f.yields.plots.at(location.index);
    plot.improvement = 0;
    f.target->location = location.location;
    check(grant->Apply(f.target, 0)
        && plot.GetDynamicProperties(improvement_properties).at(yield_changes).AsMap()->at(food).AsInt() == 12,
        "edge skips two missing plots and accumulates duplicate definition hashes");
}

void city_yields() {
    Fixture f;
    GameCore::Player::Religion religion{0};
    GameCore::City::Instance record{{0, 7}, religion};
    auto& city = record.plot_state;
    f.rules.cities.front().buildings = &record.buildings;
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
    terrain("TERRAIN_GRASS", 0);
    add_improvement("IMPROVEMENT_FARM", 0);
    add_improvement("IMPROVEMENT_MINE", 1);
    args.definition->arguments = {{"TerrainType", "TERRAIN_GRASS"}, {"ImprovementType", "IMPROVEMENT_MINE"},
        {"Amount", "3"}, {"YieldType", "YIELD_PRODUCTION"}};
    using Adjacent = GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements;
    auto adjacent = std::static_pointer_cast<Adjacent>(GameEffects::Factories::EffectFactory<Adjacent>().Create(args.params));
    check(adjacent && adjacent->Apply(&record) && f.get(1) == 7, "terrain bonus on a pillaged neighbor");
    args.definition->arguments = {{"ImprovementType", "IMPROVEMENT_FARM"}, {"Amount", "4"}, {"YieldType", "YIELD_PRODUCTION"}};
    using Classes = GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement;
    auto classes = std::static_pointer_cast<Classes>(GameEffects::Factories::EffectFactory<Classes>().Create(args.params));
    check(classes && classes->Apply(&record) && f.get(1) == 15, "two terrain classes");
    check(adjacent->Remove(&record) && f.get(1) == 12 && flood->Remove(&record) && f.get(1) == 8
        && classes->Remove(&record) && f.get(1) == 0, "removal changes live plot calculations");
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
    check(city.class_modifiers.size() == 3 && classes->Remove(&record)
        && city.class_modifiers.size() == 1 && city.class_modifiers[0].change.amount == 0,
        "class effect negates its amount and truncates on a lone amount match");
    city.RemoveYieldPerTerrainClassCitiesImprovement(2, 5, 99);
    check(city.class_modifiers.empty(), "class yield alone matches");
}

void person_resource() {
    Fixture f;
    f.defs.resources = PlotRows::resources({{301, 401, "bonus"}});
    f.defs.great_person_classes = {1};
    f.plot.resource = 0;
    f.player.unlocked = {true};
    GreatPeople people{{{1, 0}, {1, 1}, {1, 0}}};
    f.rules.great_people = &people;
    auto& p = f.player;
    Simulation::Test::PlayerAmountFixture live;
    GameCore::Game::GreatPeople manager;
    Simulation::GreatPeople::Player owner{.id = 0, .plot_player = &p};
    GameCore::Player::GreatPeoplePoints points(manager, &owner);
    live.upkeep.great_people.emplace(points, f.defs.types);

    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(-1, 1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, -1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, -1, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, 0);
    check(p.resource_source.lock()->size() == 1, "invalid references rejected, zero is stored");
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    auto merchant = std::make_unique<GameCore::Definition::GreatPersonClass>();
    merchant->SetGreatPersonClassType("GREAT_PERSON_CLASS_MERCHANT");
    merchant->SetCollectionIndex(1);
    const_cast<GameCore::Definition::GreatPersonClassCollection&>(
        GameCore::Definitions::GetGreatPersonClassDefinitions()).push_back(std::move(merchant));
    auto silk = std::make_unique<GameCore::Definition::Resource>();
    silk->SetResourceType("RESOURCE_SILK");
    silk->collection_index = 0;
    const_cast<GameCore::Definition::ResourceCollection&>(
        GameCore::Definitions::GetResourceDefinitions()).push_back(std::move(silk));
    live.definition->arguments = {{"GreatPersonClassType", "GREAT_PERSON_CLASS_MERCHANT"},
        {"ResourceType", "RESOURCE_SILK"}, {"YieldType", "YIELD_GOLD"}, {"Amount", "3"}};
    using Effect = GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource;
    auto effect = GameEffects::Factories::EffectFactory<Effect>().Create(live.params);
    check(effect && effect->Apply(live.recipient, 0) && f.get(2) == 6 &&
          effect->Remove(live.recipient, 0) && f.get(2) == 12,
        "resource effect removal passes the same positive amount as application");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 1, -3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -4);
    check(p.resource_source.lock()->size() == 3, "all four fields required for negative branch");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -3);
    check(p.resource_source.lock()->size() == 1 && f.get(2) == 0, "first exact match drops the suffix");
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

    add_improvement("IMPROVEMENT_MINE", 1);
    f.definition->arguments = {{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"},
        {"Amount", "5.00390625"}, {"ImprovementType", "IMPROVEMENT_MINE"}, {"TilesRequired", "2.99609375"},
        {"Description", "LOC_ADJACENCY_DESCRIPTION_TEST"}};
    f.plot.river = true;
    f.other(4).improvement = 1;
    auto river = GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>().Create(f.params);
    auto mine = GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>().Create(f.params);
    f.definition->arguments.clear();
    check(river && river->Apply(subject, 0) && total() == 5
        && rows.back().m_iTilesRequired == 1, "river always uses one tile");
    check(mine && mine->Apply(subject, 0) && total() == 7
        && rows.size() == 2 && rows[0].m_szDescription == "LOC_ADJACENCY_DESCRIPTION_TEST"
        && rows[1].m_szDescription == "LOC_ADJACENCY_DESCRIPTION_TEST", "one matching improvement");
    f.definition->arguments = {{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}, {"YieldType", "YIELD_GOLD"},
        {"Amount", "7"}, {"ImprovementType", "IMPROVEMENT_MINE"}};
    check(mine->Initialize(f.params) && mine->Apply(subject, 0) && total() == 14
        && mine->Remove(subject, 0) && total() == 5 && river->Remove(subject, 0) && total() == 0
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
    context.LoadCatalogs();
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
    auto live = std::make_unique<Simulation::Test::CityProductionFixture>();
    auto& city = live->city.plot_state;
    city.AddCityValidTerrainImprovement(-1, 2);
    city.AddCityValidTerrainImprovement(3, -1);
    city.AddCityValidTerrainImprovement(3, 4);
    city.RemoveCityValidTerrainImprovement(-1, 4);
    check(city.valid_terrains.size() == 1 && city.HasCityValidTerrainImprovement(3, 4)
        && !city.HasCityValidTerrainImprovement(4, 3), "valid terrain guards and key order");
    terrain("TERRAIN_GRASS", 5);
    add_improvement("IMPROVEMENT_MINE", 1);
    live->definition->arguments = {{"TerrainType", "TERRAIN_GRASS"}, {"ImprovementType", "IMPROVEMENT_MINE"}};
    auto effect = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>().Create(live->params);
    check(effect && effect->Apply(live->subject, 0) && city.HasCityValidTerrainImprovement(1, 5), "terrain permission applied");
    city.AddCityValidTerrainImprovement(2, 6);
    check(effect->Remove(live->subject, 0) && city.valid_terrains.size() == 1, "terrain permission truncates");
    city.RemoveCityValidTerrainImprovement(9, 4);
    check(city.valid_terrains.empty(), "terrain alone matches");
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
        resource_products();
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
