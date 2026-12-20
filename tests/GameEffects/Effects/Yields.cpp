#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Effects/Yields.hpp"
#include "YieldEffectFixture.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "Database/Sqlite.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include <ranges>

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation;
using namespace Simulation::YieldEffects;
namespace py = Simulation::PlotYield;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};
constexpr auto food = types.food, production = types.production, gold = types.gold;
constexpr auto science = types.science, faith = types.faith;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{10, 8, true, false};
    GameCore::AI::ValueManager defs{types};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player player;
    GameCore::Player::Religion owner{0};
    GameCore::City::Instance city{{0, 9}, owner};

    Fixture() {
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        city.plot_state.center = 22;
        city.city.population = 3;
        city.yields.emplace(CityYields{city.city, city.citizens, city.queue, rules, city.plot_state});
        city.per_terrain_class.resize(6);
        city.buildings.entries.resize(4);
        city.yields->buildings.resize(4);
    }
};

struct Subject final : GameEffects::Objects::ModifierObject, Modifiers::Events::CityInterface {
    GameEffects::CityReference city = nullptr;
    GameCore::Player::ComponentID GetCityComponentId() const override { return city->GetComponentID(); }
    const GameCore::City::Instance* GetCity() const override { return city; }
    GameEffects::IModifierObjectInterface* QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId& type,
                                                         bool report) override {
        check(report && type == GameEffects::ICityInterface::GetInterfaceTypeId(), "required city query");
        return static_cast<GameEffects::ICityInterface*>(this);
    }
    GameEffects::CityReference EditCity() override { return city; }
};

void native_city_yields() {
    using namespace GameEffects::Effects;
    static_assert(sizeof(BaseEffect) == 8 && sizeof(CityEffect) == 8);
    static_assert(sizeof(AdjustCityYieldChange) == 56 && sizeof(AdjustCityYieldModifier) == 56);
    static_assert(std::is_abstract_v<BaseEffect> && std::is_abstract_v<CityEffect>);
    static_assert(std::is_base_of_v<GameEffects::IModifierEffect, BaseEffect>);
    static_assert(std::is_base_of_v<BaseEffect, CityEffect>);
    static_assert(std::is_base_of_v<CityEffect, AdjustCityYieldChange>);
    static_assert(std::is_base_of_v<CityEffect, AdjustCityYieldModifier>);
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto row = std::make_unique<GameCore::Definition::Yield>();
    row->SetYieldType("YIELD_GOLD");
    row->SetCollectionIndex(gold);
    rows.push_back(std::move(row));

    Fixture f;
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    auto subject = std::make_shared<Subject>();
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"YieldType", "YIELD_GOLD, unknown, YIELD_GOLD, YIELD_GOLD"},
                             {"Amount", "2.75, invalid, -0.25"}};
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    auto ref = std::make_shared<Modifiers::DefinitionRef>(definition);
    GameEffects::EffectParameters params(game, ref, owner);
    {
        GameEffects::ArgumentProcessor args(params);
        check(owner.use_count() == 3 && ref.use_count() == 2 && args.FindArgument("Amount") == &definition->arguments[1],
              "argument processor shares the owner and borrows the definition arguments");
    }
    GameEffects::Factories::EffectFactory<AdjustCityYieldChange> change_factory;
    GameEffects::Factories::EffectFactory<AdjustCityYieldModifier> modifier_factory;
    Modifiers::ModifierRegistry registry;
    registry.rows = {{0, modifier_factory.GetTypeId(), 1}, {0, change_factory.GetTypeId(), 2}};
    RegisterEffects(registry, game);
    check(registry.effects.size() == 2 && registry.effects[0]->type == change_factory.GetTypeId() &&
          registry.effects[1]->type == modifier_factory.GetTypeId(), "city yields register in XP2 order");
    auto change = change_factory.Create(params);
    auto modifier = modifier_factory.Create(params);
    check(change && modifier && owner.use_count() == 2 && ref.use_count() == 2,
          "native city effects do not retain argument owners");
    auto& yields = f.city.yields->effects.at(gold);
    std::vector<std::pair<int, int>> writes;
    f.city.yield_report = [&](auto event, auto target, int type) {
        check(event == 0xef1e2348 && target == f.city.GetComponentID() && type == gold, "yield event identity");
        writes.emplace_back(yields.change, yields.modifier_percent);
    };
    check(!change->Apply(owner, 41) && !modifier->Remove(owner, 42) &&
          !change->Apply(subject, 41) && !modifier->Remove(subject, 42) && writes.empty(),
          "reject missing interface or unresolved city before virtual dispatch");
    subject->city = &f.city;
    check(change->Apply(subject, 41) && modifier->Apply(subject, 42), "apply through effect interface");
    subject->city = nullptr;
    check(!change->Remove(subject, 41) && !modifier->Remove(subject, 42) && writes.size() == 4,
          "stale target is looked up again on removal");
    subject->city = &f.city;
    check(change->Remove(subject, 41) && modifier->Remove(subject, 42) &&
          writes == std::vector<std::pair<int, int>>{{2,0}, {1,0}, {1,2}, {1,1}, {-1,1}, {0,1}, {0,-1}, {0,0}},
          "native city effects independently resolve arguments and report in forward order");
    auto& typed = dynamic_cast<AdjustCityYieldModifier&>(*modifier);
    check(typed.m_Yields.size() == 3 && typed.m_Amounts.size() == 2 &&
          typed.m_Yields.capacity() == 32 && typed.m_Amounts.capacity() == 32, "native argument vector bounds");
    auto copy = typed;
    definition->arguments.clear();
    check(modifier->Initialize(params) && !typed.m_Yields.size() && !typed.m_Amounts.size() &&
          copy.m_Yields.size() == 3 && copy.m_Amounts.size() == 2 && copy.Apply(&f.city) &&
          yields.modifier_percent == 1 && copy.Remove(&f.city) && yields.modifier_percent == 0,
          "reinitialization clears the original and preserves an independent copy");
    std::weak_ptr<GameEffects::IModifierEffect> weak = modifier;
    modifier.reset();
    check(weak.expired(), "factory product released through interface");
}

void city_pairs() {
    using namespace Simulation::Modifiers;
    Fixture f;
    Test::YieldEffectFixture args;
    auto& c = f.city;
    c.per_unit.resize(6);
    c.plot_state.per_flood.resize(6);
    auto subject = std::make_shared<Subject>();
    subject->city = &c;
    constexpr std::array names{
        "EFFECT_ADJUST_CITY_YIELD_MODIFIER_FROM_FAITH", "EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT",
        "EFFECT_ADJUST_FOLLOWER_YIELD_MODIFIER", "EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST",
        "EFFECT_ADJUST_CITY_YIELD_FROM_POWERED_BUILDING", "EFFECT_ADJUST_CITY_YIELD_PER_FLOOD",
        "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES"
    };
    ModifierRegistry registry;
    for (auto name : names | std::views::reverse)
        registry.rows.push_back({0, GameCore::Utilities::MakeHash(name), 1});
    RegisterEffects(registry, args.game);
    RegisterEffects(registry, args.game);
    check(registry.effects.size() == names.size(), "one city factory per type");
    const auto read = [&](int index) {
        const auto& row = index < 0 ? c.fallback : c.yields->effects.at(index);
        return std::array{row.from_faith_percent, row.per_district, row.follower_percent,
                          c.GetYieldPerUnitComplete(GameCore::YieldTypes(index)), row.powered_row_bonus,
                          c.GetYieldPerFlood(GameCore::YieldTypes(index)),
                          index < 0 ? c.per_terrain_class_fallback : c.per_terrain_class.at(index)};
    };
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == GameCore::Utilities::MakeHash(names[i]), "city startup order");
        args.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "-1.25"},
                                      {"UnitProductionPercent", "4.75"}};
        auto effect = factory->create(args.definition, args.owner);
        const int value = i == 3 ? 4 : -2;
        check(effect && !effect->apply(args.owner, i) && effect->apply(subject, i) &&
              effect->apply(subject, i) && read(gold)[i] == 2 * value &&
              effect->remove(subject, i) && read(gold)[i] == value &&
              effect->remove(subject, i) && !read(gold)[i], names[i]);
        args.definition->arguments[0].value = "UNKNOWN";
        auto invalid = factory->create(args.definition, args.owner);
        check(invalid && invalid->apply(subject, i) && read(i == 3 ? 0 : -1)[i] == value &&
              invalid->remove(subject, i) && !read(i == 3 ? 0 : -1)[i], "city fallback index");
        args.definition->arguments = {{"Amount", "invalid"}};
        auto empty = factory->create(args.definition, args.owner);
        check(empty && empty->apply(subject, i) && !read(i == 3 ? 0 : -1)[i] &&
              empty->remove(subject, i), "absent or invalid amount defaults to zero");
    }
}

void changes() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    std::vector<Id> events, values;
    c.yield_report = [&](auto event, auto target, Id type) {
        check(event == 0xef1e2348 && target == c.GetComponentID(), "yield event target");
        events.push_back(type);
        values.push_back(type == -1 ? c.fallback.change : y.effects.at(type).change);
    };
    GameEffects::Effects::AdjustCityYieldChange selected;
    check(!selected.m_Yields.data() && !selected.m_Amounts.data() &&
          !selected.m_Yields.size() && !selected.m_Amounts.size(), "constructor creates empty native vectors");
    SetResolvedArguments(selected, std::array{food, food, -1, gold}, std::array{767, -1, 256});
    check(selected.m_Amounts.size() == 3 && selected.m_Amounts[0] == 2 && selected.m_Amounts[1] == -1 &&
          selected.m_Amounts[2] == 1, "city amounts floor independently");
    check(selected.Apply(&c) && y.GetYield(food) == 256 && y.GetYield(gold) == 0
          && events == std::vector<Id>{food, food, -1} && values == std::vector<Id>{2, 1, 1},
          "ordered writes, fallback and unmatched yield");
    check(selected.Remove(&c) && values == std::vector<Id>{2, 1, 1, -1, 0, 0},
          "removal follows forward order");
    SetResolvedArguments(selected, std::array{gold}, std::array{0, 256});
    check(selected.Apply(&c)
          && selected.Remove(&c) && events.size() == 8 && events.back() == gold,
          "zero reports and excess amounts are ignored");
    SetResolvedArguments(selected, {}, {});
    check(!selected.m_Yields.size() && !selected.m_Amounts.size()
          && selected.Apply(&c) && selected.Remove(&c) && events.size() == 8,
          "reinitialization clears both ranges and accepts empty arguments");

    Test::YieldEffectFixture args;
    auto all = Test::CreateAmount<GameEffects::Effects::AdjustCityAllYieldsChange>(args, "-1.00390625");
    auto subject = std::make_shared<Subject>();
    subject->city = &c;
    events.clear();
    check(all->Apply(subject, 1) && events == std::vector<Id>{0, 1, 2, 3, 4, 5}
          && y.GetYield(food) == -512, "all yield definitions in order");
    events.clear();
    check(all->Remove(subject, 1) && events == std::vector<Id>{0, 1, 2, 3, 4, 5}
          && y.GetYield(food) == 0 && y.effects[faith].change == 0, "all yields removed");
    auto& rows = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    rows.clear();
    for (int index : {gold, -1, production, gold}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetCollectionIndex(index);
        rows.push_back(std::move(row));
    }
    events.clear();
    check(all->Apply(subject, 1) && y.GetYield(gold) == -1024 && all->Remove(subject, 1)
          && events == std::vector<Id>{gold, production, gold, gold, production, gold},
          "skip invalid indices and retain repeated collection entries");
    rows.clear();
    events.clear();
    check(all->Apply(subject, 1) && all->Remove(subject, 1) && events.empty(), "empty definition collection");

    check(GameEffects::Effects::AdjustPlotYield::WholeAmount(-257) == -2 && GameEffects::Effects::AdjustPlotYield::WholeAmount(511) == 1
          && GameEffects::Effects::AdjustPlotYield::YieldIndex(0xffffffffu) == -1 && GameEffects::Effects::AdjustPlotYield::YieldIndex(4) == 4,
          "plot transforms preserve the yield bits and floor signed amounts");
}

void city_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    Test::YieldEffectFixture args;
    auto districts = args.Create<GameEffects::Effects::AdjustCityYieldPerDistrict>("YIELD_PRODUCTION", "2.75");
    y.district_count = 3;
    check(districts->Apply(&c)
          && y.GetYield(production) == 6 * 256, "whole amount per district");
    check(districts->Remove(&c) && !y.GetYield(production), "per district yield removed");
    districts = args.Create<GameEffects::Effects::AdjustCityYieldPerDistrict>("UNKNOWN", "1");
    check(districts->Apply(&c) && c.fallback.per_district == 1 && districts->Remove(&c)
          && !c.fallback.per_district, "district yield and fallback reversed");

    using Population = GameEffects::Effects::AdjustCityYieldPerPopulation;
    auto population = args.Create<Population>("YIELD_PRODUCTION", "-0.25390625");
    check(population->Apply(&c) && y.GetYield(production) == -195 && population->Remove(&c)
          && !c.GetExtraYieldPerPopulation(production), "fractional population bonus");
    population = args.Create<Population>("YIELD_FOOD", "65536.00390625");
    check(population->Apply(&c) && c.GetExtraYieldPerPopulation(food) == 0x1000000 && population->Remove(&c)
          && !c.GetExtraYieldPerPopulation(food), "population amount passes through single precision");
    population = args.Create<Population>("YIELD_FOOD", "-8388608");
    check(population->Apply(&c) && c.GetExtraYieldPerPopulation(food) == std::numeric_limits<Id>::min()
          && population->Remove(&c) && !c.GetExtraYieldPerPopulation(food), "signed Q8 wraps");

    auto offset = args.Create<GameEffects::Effects::AdjustCityYieldModifierFromFaith>("YIELD_FOOD", "25.5");
    c.ChangeYieldModifierFromFaithCity(GameCore::YieldTypes(-1), -7);
    check(c.GetYieldModifierFromFaithCity(9) == -7, "faith percentage fallback");
    y.effects[faith].change = 4;
    check(offset->Apply(&c) && y.GetYield(food) == 256
          && offset->Remove(&c) && !y.GetYield(food), "city income from final faith");

    auto followers = args.Create<GameEffects::Effects::AdjustFollowerYieldModifier>("YIELD_GOLD", "1.75");
    c.faith.majority = 1;
    c.faith.entries = {{GameCore::ReligionTypes(1), 2, {}, false}, {GameCore::ReligionTypes(2), 1, {}, false}};
    y.religion = &c.faith;
    std::vector<Id> reports;
    c.yield_report = [&](auto, auto, Id type) { reports.push_back(y.effects.at(type).follower_percent); };
    check(followers->Apply(&c)
          && y.CalculateYield(gold).modifier.Value() == 512 && followers->Remove(&c)
          && !y.CalculateYield(gold).modifier.Value() && reports == std::vector<Id>{1, 0},
          "majority followers and reports after each mutation");
}

void terrain_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.plot_state.plots = {22, 23};
    y.working_cities = {{22, 9}, {23, 9}};
    f.rules.plots[22].terrain = f.rules.plots[23].terrain = 5;
    auto& fields = c.archive.variables;
    const auto field = std::ranges::find(fields, "m_aYieldPerTerrainType", &FAutoArchive::Variable::name);
    const auto modifiers = std::ranges::find(fields, "m_aYieldModifiers", &FAutoArchive::Variable::name);
    check(field != fields.end() && modifiers != fields.end(), "terrain and modifier fields registered");
    field->dirty = modifiers->dirty = false;
    Test::YieldEffectFixture args;
    auto desert = std::make_unique<GameCore::Definition::Terrain>();
    desert->SetTerrainType("TERRAIN_DESERT");
    desert->SetCollectionIndex(5);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(desert));
    args.definition->arguments = {{"TerrainType", "TERRAIN_DESERT"}, {"YieldType", "YIELD_FOOD"}, {"Amount", "0.5"}};
    auto bonus = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>().Create(args.params);
    auto subject = std::make_shared<Subject>();
    subject->city = &c;
    check(bonus && bonus->Apply(subject, 0) && bonus->Apply(subject, 0) && y.CalculateYieldPerTerrainType(food) == 2
          && field->dirty && !modifiers->dirty, "fractional terrain rows stack and edit their own archive field");
    const auto terrain = GameCore::TerrainTypes(5);
    const auto foodType = GameCore::YieldTypes(food);
    const auto goldType = GameCore::YieldTypes(gold);
    const auto half = GameCore::FixedPoint::FromRaw(128);
    c.AddYieldPerTerrainType(terrain, foodType, GameCore::FixedPoint::FromRaw(129));
    c.AddYieldPerTerrainType(terrain, goldType, half);
    c.AddYieldPerTerrainType(GameCore::TerrainTypes(4), foodType, half);
    const auto& rows = y.terrain_yields;
    check(rows[1].Matches(terrain, foodType, half) && !rows[2].Matches(terrain, foodType, half)
          && !rows[3].Matches(terrain, foodType, half) && !rows[4].Matches(terrain, foodType, half),
          "terrain predicate includes raw Q8 amount");
    field->dirty = false;
    check(bonus->Remove(subject, 0) && field->dirty && rows.size() == 3 && rows[0].m_xAmount.GetRaw() == 129
          && y.CalculateYieldPerTerrainType(food) == 1, "remove every exact match in stable order");
    c.RemoveYieldPerTerrainType(terrain, goldType, half);
    check(rows.size() == 2 && int(rows[1].m_eTerrainType) == 4, "direct terrain removal");
    field->dirty = false;
    c.RemoveYieldPerTerrainType(terrain, goldType, half);
    check(field->dirty && rows.size() == 2, "missing terrain row still edits the list");

    auto classes = args.Create<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>("YIELD_FOOD", "-0.25");
    c.ChangeYieldPerTerrainClassCities(GameCore::YieldTypes(6), 7);
    check(classes->Apply(&c) && c.per_terrain_class[food] == -1
          && c.per_terrain_class_fallback == 7 && classes->Remove(&c) && !c.per_terrain_class[food],
          "terrain class counter independent of improvement rows");
}

void resources() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    y.resources = &c.resources;
    y.local_resources = {2, 0, 1};
    c.resources.by_count.values.resize(6);
    c.resources.by_type.values.resize(6);
    c.resources.ChangeResourceYieldByCount(-1, 3);
    c.resources.ChangeYieldByNumberOfResources(8, 5);
    check(c.resources.GetResourceYieldByCount(7) == 3 && c.resources.GetYieldByNumberOfResources(-1) == 5,
          "resource lists have separate fallback slots");
    Test::YieldEffectFixture args;
    auto count = args.Create<GameEffects::Effects::AdjustResourceYieldByCount>("YIELD_GOLD", "1.99609375");
    auto kinds = args.Create<GameEffects::Effects::AdjustYieldByNumberOfResources>("YIELD_GOLD", "2");
    check(count->Apply(&c) && y.GetYield(gold) == 5 * 256, "count bonus weights repeated resources");
    check(kinds->Apply(&c) && y.GetYield(gold) == 9 * 256, "number bonus counts distinct resources");
    check(count->Remove(&c) && y.GetYield(gold) == 4 * 256 && kinds->Remove(&c) && !y.GetYield(gold),
          "independent resource removals");
}

void buildings() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    std::array<BuildingDefinition, 4> definitions{};
    PlayerBuildingProduction owner{{1, 1, -1, 3}};
    BuildingProduction production_rules{definitions};
    production_rules.player = &owner;
    c.queue.effects.buildings = &production_rules;
    c.buildings.entries[1] = {22, 0, false};
    y.buildings[1].changes = {{production, 2}};
    y.buildings[1].replaces = {0};

    using namespace GameEffects::Effects;
    using namespace GameCore::Definition;
    static_assert(sizeof(AdjustBuildingYieldModifier) == 24 && sizeof(AdjustBuildingYieldChange) == 24 &&
                  sizeof(AdjustBuildingYieldModifiersForDistrict) == 24 && sizeof(AdjustCityAllYieldsChange) == 16);
    Test::YieldEffectFixture args;
    auto& district_rows = const_cast<DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    auto district = std::make_unique<GameCore::Definition::District>();
    district->SetDistrictType("DISTRICT_CAMPUS");
    district->SetCollectionIndex(3);
    district_rows.push_back(std::move(district));
    auto& building_rows = const_cast<BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions());
    for (int i : {0, -1, 2, 1}) {
        auto row = std::make_unique<GameCore::Definition::Building>();
        row->SetBuildingType(i == 0 ? "BUILDING_LIBRARY" : i == 2 ? "BUILDING_UNIVERSITY" : "OTHER");
        row->SetCollectionIndex(i);
        if (i != 1) {
            row->SetPrereqDistrict("DISTRICT_CAMPUS");
            row->SetPrereqDistrictReference(district_rows.At(0));
        }
        building_rows.push_back(std::move(row));
    }
    GameEffects::Factories::EffectFactory<AdjustBuildingYieldModifier> percent;
    GameEffects::Factories::EffectFactory<AdjustBuildingYieldChange> flat;
    GameEffects::Factories::EffectFactory<AdjustBuildingYieldModifiersForDistrict> group;
    auto subject = std::make_shared<Subject>();
    subject->city = &c;
    args.definition->arguments = {{"YieldType", "YIELD_PRODUCTION"}};
    check(!percent.Create(args.params) && !group.Create(args.params), "require building or district index");
    auto unknown = flat.Create(args.params);
    const auto field = std::ranges::find(c.archive.variables, "m_kBuildings", &FAutoArchive::Variable::name);
    check(field != c.archive.variables.end(), "building archive field");
    field->dirty = false;
    check(unknown && unknown->Apply(subject, 0) && unknown->Remove(subject, 0) && !field->dirty,
          "flat change accepts an unresolved building without editing");
    args.definition->arguments = {{"BuildingType", "BUILDING_LIBRARY"}, {"DistrictType", "DISTRICT_CAMPUS"},
                                  {"YieldType", "UNKNOWN"}, {"Amount", "50.046875"}};
    check(!percent.Create(args.params) && !group.Create(args.params), "both percentages require a yield");
    args.definition->arguments[2].value = "YIELD_PRODUCTION";
    auto modifier = percent.Create(args.params);
    check(modifier && !modifier->Apply(args.owner, 0) && !field->dirty && modifier->Apply(subject, 0) &&
          field->dirty && y.GetYield(production) == 3 * 256, "percentage uses generic building and edits archive");
    args.definition->arguments[3].value = "2.99609375";
    auto local = flat.Create(args.params);
    check(local && local->Apply(subject, 1) && y.GetYieldChange(1, production) == 2 &&
          y.GetYield(production) == 6 * 256, "owner replacement before local adjustment");
    args.definition->arguments.emplace_back("CityStatesOnly", "1");
    auto envoy = flat.Create(args.params);
    check(envoy && envoy->Apply(subject, 2) && y.city_states.size() == 1 && y.city_states[0].building == 1 &&
          y.GetYield(production) == 8 * 256, "city-state component after percentage");
    field->dirty = false;
    check(envoy->Remove(subject, 2) && field->dirty && y.city_states.empty() && local->Remove(subject, 1) &&
          y.adjustments.empty() && modifier->Remove(subject, 0) && y.modifiers.empty() &&
          y.GetYield(production) == 2 * 256, "separate components reversed");
    args.definition->arguments[0].value = "BUILDING_UNIVERSITY";
    args.definition->arguments.back().value = "false";
    field->dirty = false;
    auto unavailable = flat.Create(args.params);
    check(unavailable && unavailable->Apply(subject, 0) && unavailable->Remove(subject, 0) && !field->dirty,
          "unavailable replacement is a successful no-op");
    args.definition->arguments[0].value = "BUILDING_LIBRARY";
    args.definition->arguments[3].value = "1";
    check(local->Initialize(args.params) && local->Apply(subject, 1), "resolve once on apply");
    owner.build_buildings[1] = 3;
    check(local->Remove(subject, 1) && y.GetYieldChange(1, production) == 1
          && y.GetYieldChange(3, production) == -1, "remove resolves the retained type again");

    args.definition->arguments[2].value = "YIELD_FOOD";
    args.definition->arguments[3].value = "-1.00390625";
    auto district_effect = group.Create(args.params);
    check(district_effect && district_effect->Apply(subject, 3) && y.modifiers.size() == 2 &&
          y.modifiers[0].building == 0 && y.modifiers[1].building == 2 && y.modifiers[1].amount == -2,
          "visit matching prerequisites including unowned definitions and skip unresolved indices");
    check(district_effect->Remove(subject, 3) && y.modifiers.empty(), "reverse district changes");
    building_rows.m_Definitions[0]->SetCollectionIndex(3);
    check(district_effect->Apply(subject, 3) && y.modifiers.front().building == 3 &&
          district_effect->Remove(subject, 3) && y.modifiers.empty(), "re-read the live collection on dispatch");
}

void building_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.buildings.entries[0] = {22, 0, false};
    y.buildings[0].wonder = true;
    y.buildings[0].powered = {{gold, 1}, {gold, 2}};
    Test::YieldEffectFixture args;
    auto wonder = args.Create<GameEffects::Effects::AdjustWonderYieldChange>("YIELD_GOLD", "1.99609375");
    check(wonder->Apply(&c) && y.GetYield(gold) == 256
          && wonder->Remove(&c) && !y.GetYield(gold) && y.wonder_changes.size() == 1,
          "wonder amount returns to zero and keeps its row");

    auto powered = args.Create<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>("YIELD_GOLD", "2");
    check(powered->Apply(&c) && !y.GetYield(gold),
          "unpowered rows contribute nothing");
    y.fully_powered = true;
    check(y.GetYield(gold) == 7 * 256 && powered->Remove(&c) && y.GetYield(gold) == 3 * 256,
          "powered bonus paid for each row");

    auto marsh = std::make_unique<GameCore::Definition::Feature>();
    marsh->SetFeatureType("FEATURE_MARSH");
    marsh->SetCollectionIndex(1);
    const_cast<GameCore::Definition::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions()).push_back(std::move(marsh));
    args.definition->arguments = {{"YieldType", "YIELD_FOOD"}, {"FeatureType", "FEATURE_MARSH"}, {"Amount", "2.00390625"}};
    auto feature = GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>().Create(args.params);
    auto subject = std::make_shared<Subject>();
    subject->city = &c;
    f.rules.plots[22].feature = 1;
    y.ChangeYieldChangeFromFeature(-1, food, 4);
    y.ChangeYieldChangeFromFeature(1, -1, 4);
    y.ChangeYieldChangeFromFeature(1, food, 0);
    check(y.features.size() == 1 && !y.features[0].amount, "feature append requires both references");
    check(feature
          && feature->Apply(subject, 0) && y.GetYield(food) == 512 && feature->Remove(subject, 0)
          && y.GetYield(food) == 512 && y.features.size() == 2,
          "negative feature delta discards the temporary copy");
    args.definition->arguments.back().value = "-0.00390625";
    check(feature->Initialize(args.params)
          && feature->Apply(subject, 0) && y.features.size() == 2 && feature->Remove(subject, 0)
          && y.GetYield(food) == 768, "removing a negative modifier appends a positive row");
}

void district_pairs() {
    using namespace Simulation::Modifiers;
    Test::CityProductionFixture f;
    Test::DistrictAmountFixture live(f);
    Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    constexpr std::array names{
        "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_YIELD",
        "EFFECT_ADJUST_DISTRICT_TOURISM_ADJACENCY_YIELD_MOFIFIER", "EFFECT_ADJUST_DISTRICT_YIELD_CHANGE",
        "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"
    };
    constexpr std::array fields{
        "m_aBaseYieldChanges", "m_aExtraRegionalYields", "m_aTourismAdjacencyYieldModifier",
        "m_aYieldChanges", "m_aYieldAdjacencyModifiers"
    };
    ModifierRegistry registry;
    for (auto name : names | std::views::reverse)
        registry.rows.push_back({0, GameCore::Utilities::MakeHash(name), 1});
    RegisterEffects(registry, live.effects);
    check(registry.effects.size() == names.size(), "one district yield factory per type");
    const auto& d = live.site.instance;
    live.definition->arguments = {{"YieldTypeToGrant", "YIELD_GOLD"}, {"YieldTypeToMirror", "UNKNOWN"}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> mirror;
    auto grant = mirror.Create(live.params);
    auto& edited = live.Dirty("m_aYieldAdjacencyMirrors");
    check(grant && !grant->Apply(f.objects.MakeObject(&f.city), 0) && !edited &&
          grant->Apply(live.subject, 0) && edited && d.AdjacencyMirrors().size() == 1 &&
          int(d.AdjacencyMirrors().front().m_eYieldToMirror) == -1 &&
          int(d.AdjacencyMirrors().front().m_eYieldToGrant) == gold &&
          grant->Remove(live.subject, 0) && d.AdjacencyMirrors().empty(), "mirror preserves unknown source index");
    const auto read = [&](int index) {
        const auto type = GameCore::YieldTypes(index);
        return std::array{d.GetBaseYieldChange(type), d.GetExtraRegionalYield(type),
                          d.GetTourismAdjacencyYieldModifier(type), d.GetYieldChange(type),
                          d.GetAdjacencyYieldModifier(type)};
    };
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == GameCore::Utilities::MakeHash(names[i]), "district startup order");
        live.definition->arguments = {{"Amount", "-1.25"}, {"YieldType", "YIELD_GOLD"}};
        auto effect = factory->create(live.definition, live.owner);
        auto& dirty = live.Dirty(fields[i]);
        dirty = false;
        check(effect && !effect->apply(f.objects.MakeObject(&f.city), i) && !dirty && effect->apply(live.subject, i) && dirty &&
              effect->apply(live.subject, i) && read(gold)[i] == -4, names[i]);
        dirty = false;
        check(effect->remove(live.subject, i) && dirty && read(gold)[i] == -2 &&
              effect->remove(live.subject, i) && !read(gold)[i], "unstack archived district yields");
        live.definition->arguments[1].value = "UNKNOWN";
        auto invalid = factory->create(live.definition, live.owner);
        const bool guarded = i == 1 || i == 2;
        dirty = false;
        check(invalid && invalid->apply(live.subject, i) && dirty == !guarded &&
              read(77)[i] == (guarded ? 0 : -2) && invalid->remove(live.subject, i) && !read(-1)[i],
              "only regional and tourism indices are guarded before edit");
    }
}

void player_pairs() {
    using namespace Simulation::Modifiers;
    Test::PlayerAmountFixture f;
    Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    ModifierRegistry registry;
    registry.rows.push_back({0, GameCore::Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE"), 1});
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == 1, "player yield factory");
    auto& treasury = f.roster.grants.treasury;
    auto player = f.objects.MakeObject(f.game.GetPlayer(0));
    f.definition->arguments = {{"Amount", "2.75"}, {"YieldType", "YIELD_GOLD"}};
    auto effect = registry.effects.front()->create(f.definition, f.owner);
    check(effect && !effect->apply(f.owner, 0) && !effect->remove(f.owner, 0) &&
          !treasury.GetGoldRateChange(), "reject subjects without a player interface");
    auto city = f.objects.MakeObject(&f.city);
    check(effect->apply(city, 0) && treasury.GetGoldRateChange() == 512 &&
          effect->remove(city, 0) && !treasury.GetGoldRateChange(), "city resolves its owning player");
    check(effect->apply(player, 0) && effect->apply(player, 0) && treasury.GetGoldRateChange() == 1024 &&
          effect->remove(player, 0) && treasury.GetGoldRateChange() == 512 &&
          effect->remove(player, 0) && !treasury.GetGoldRateChange(), "player gold Q8 stacking");
    f.definition->arguments[1].value = "UNKNOWN";
    auto invalid = registry.effects.front()->create(f.definition, f.owner);
    check(invalid && invalid->apply(player, 0) && !treasury.GetGoldRateChange() &&
          invalid->remove(player, 0), "unresolved yield is ignored");
}

void districts() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    DistrictConstruction::Placed site{f.rules, *f.map.GetPlot(22), 0};
    auto& state = site.state;
    state.type = 0;
    state.complete = true;
    c.plot_state.districts.push_back(&state);
    Test::YieldEffectFixture args;
    auto base = args.Create<GameEffects::Effects::AdjustDistrictBaseYieldChange>("YIELD_PRODUCTION", "4.25");
    auto flat = args.Create<GameEffects::Effects::AdjustDistrictYieldChange>("YIELD_PRODUCTION", "-0.25");
    auto percent = args.Create<GameEffects::Effects::AdjustDistrictYieldModifier>("YIELD_PRODUCTION", "50");
    GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus mirror;
    static_assert(sizeof(mirror) == 16);
    args.definition->arguments = {{"YieldTypeToMirror", "YIELD_PRODUCTION"}, {"YieldTypeToGrant", "YIELD_GOLD"}};
    check(base->Apply(&site.instance) && flat->Apply(&site.instance) && percent->Apply(&site.instance)
          && y.GetYield(production) == 5 * 256, "percentage excludes ordinary district changes");
    check(mirror.Initialize(args.params) && mirror.Apply(&site.instance) && mirror.Apply(&site.instance)
          && site.instance.AdjacencyMirrors().front().m_iMirrorCount == 2
          && y.GetYield(gold) == 6 * 256, "mirror grants only the modified adjacency once");
    state.pillaged = true;
    check(!y.GetYield(production) && !y.GetYield(gold), "pillage suppresses both district paths");
    state.pillaged = false;
    check(mirror.Remove(&site.instance) && y.GetYield(gold) == 6 * 256 && mirror.Remove(&site.instance)
          && !y.GetYield(gold) && percent->Remove(&site.instance) && y.GetYield(production) == 3 * 256
          && base->Remove(&site.instance) && y.GetYield(production) == -256
          && flat->Remove(&site.instance) && !y.GetYield(production), "independent reversals");
    base = args.Create<GameEffects::Effects::AdjustDistrictBaseYieldChange>("UNKNOWN", "1");
    check(base->Apply(&site.instance) && site.yields.GetBaseYieldChange(7) == 1
          && base->Remove(&site.instance) && !site.yields.GetBaseYieldChange(-1), "missing district yield uses fallback");
}

void regional() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.buildings.entries[0] = {22, 0, false};
    y.buildings[0].regional_range = 2;
    y.buildings[0].changes = {{production, 2}};
    GameCore::City::Buildings other{{{23, 0, false}}};
    f.rules.cities = {{{0, 10}, 23, &other}};
    y.other_power[10] = false;
    DistrictConstruction::Placed site{f.rules, *f.map.GetPlot(23), 0};
    site.state.type = 0;
    site.state.complete = true;
    f.rules.plots[23].district = &site.state;
    Test::YieldEffectFixture args;
    auto extra = args.Create<GameEffects::Effects::AdjustDistrictExtraRegionalYield>("YIELD_PRODUCTION", "1.75");
    auto stack = args.Create<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>("YIELD_PRODUCTION", "0");
    check(extra->Apply(&site.instance)
          && y.GetYield(production) == 3 * 256, "incoming regional bonus uses source district");
    check(stack->Apply(&c) && stack->Apply(&c)
          && y.GetYield(production) == 5 * 256 && stack->Remove(&c) && y.IsAllowIncomingRegionalStacking(production)
          && stack->Remove(&c) && y.GetYield(production) == 3 * 256, "counted stacking on receiving city");
    check(extra->Remove(&site.instance) && y.GetYield(production) == 2 * 256, "regional removal");
}

void appeal_bonus() {
    Fixture f;
    auto& r = f.rules;
    f.defs.districts.resize(1);
    r.players.slots[0] = {0, &f.player};
    r.cities.push_back(f.city.plot_state);
    auto& city = f.city;
    const auto& rows = city.plot_state.dynamic_adjacency;
    auto& plot = r.plots[22];
    plot.owner = 0;
    plot.city_id = city.key.id;
    plot.SetAppeal(3);
    Test::YieldEffectFixture args{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_SCIENCE"};
    auto campus = std::make_unique<GameCore::Definition::District>();
    campus->SetDistrictType("DISTRICT_CAMPUS");
    campus->SetCollectionIndex(0);
    const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions()).push_back(std::move(campus));
    args.definition->arguments = {{"YieldType", "YIELD_SCIENCE"}, {"DistrictType", "DISTRICT_CAMPUS"},
        {"RequiredAppeal", "3.00390625"}, {"TilesRequired", "2.00390625"}, {"YieldChange", "5"},
        {"Description", "LOC_APPEAL_DESCRIPTION"}};
    auto bonus = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>().Create(args.params);
    auto subject = std::make_shared<Subject>();
    subject->city = &city;
    args.definition->arguments.clear();
    check(bonus && bonus->Apply(subject, 0) && rows.size() == 1 && rows.front().m_szDescription == "LOC_APPEAL_DESCRIPTION"
          && r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)) == 2,
          "appeal threshold inclusive and divisor applied");
    plot.SetAppeal(2);
    check(!r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)), "low appeal skips the grant");
    city.AddDynamicAdjacencyBonus(GameCore::DistrictTypes(0), GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1),
        false, 3, false, GameCore::YieldTypes(science), 1, 10, {});
    check(bonus->Remove(subject, 0) && rows.empty(), "removal ignores divisor and amount");
    args.definition->arguments = {{"DistrictType", "DISTRICT_CAMPUS"}, {"RequiredAppeal", "-0.00390625"}};
    check(bonus->Initialize(args.params) && bonus->Apply(subject, 0)
          && rows.empty() && bonus->Remove(subject, 0), "negative threshold skips the bonus");
    args.definition->arguments.clear();
    check(bonus->Initialize(args.params)
          && bonus->Apply(subject, 0) && rows.empty() && bonus->Remove(subject, 0), "missing district skips the bonus");
}

void registered_yields() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Test::CityProductionFixture f;
    Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    auto& city = f.city;
    city.yields.emplace(CityYields{city.city, city.citizens, city.queue, f.yields, city.plot_state});
    auto row = std::make_unique<GameCore::Definition::Building>();
    row->SetBuildingType("BUILDING_SHRINE");
    row->SetCollectionIndex(2);
    const_cast<GameCore::Definition::BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions())
        .push_back(std::move(row));
    constexpr std::array names{
        "EFFECT_ADJUST_BUILDING_YIELD_MODIFIER", "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS",
        "EFFECT_ADJUST_WONDER_YIELD_CHANGE", "EFFECT_ADJUST_BUILDING_YIELD_CHANGE",
        "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT", "EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE",
        "EFFECT_ADJUST_CITY_YIELD_PER_POPULATION"
    };
    ModifierRegistry registrations;
    for (auto name : names | std::views::reverse)
        registrations.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(name), MakeHash(name)});
    RegisterEffects(registrations, f.effects);
    RegisterEffects(registrations, f.effects);
    check(registrations.effects.size() == names.size(), "one registration per yield effect");
    for (unsigned i = 0; i < names.size(); ++i)
        check(registrations.effects[i]->type == MakeHash(names[i]), "XP2 yield startup order");
    const auto type = MakeHash("MODIFIER_BUILDING_YIELD_CHANGE");
    EffectBindings bindings;
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash("EFFECT_ADJUST_BUILDING_YIELD_CHANGE"), type});
    GameEffects::Instance game(f.objects.pool, std::move(bindings));
    auto& system = game.GetModifierSystem();
    auto subject = f.objects.MakeObject(&city);
    f.definition->id = "FEED_THE_WORLD_SHRINE_FOOD3_MODIFIER";
    f.definition->type = type;
    f.definition->arguments = {{"BuildingType", "BUILDING_SHRINE"}, {"YieldType", "YIELD_FOOD"}, {"Amount", "3"}};
    system.AddModifierDefinition(f.definition);
    const auto& changes = city.yields->adjustments;
    auto result = system.AttachModifier(subject, f.definition->id, true);
    check(!result.code && result.modifier && result.modifier->GetSubjects() == Objects{subject} &&
          changes.size() == 1 && changes[0].building == 2 && changes[0].yield == food && changes[0].amount == 3,
          "native building change dispatched to city owner");
    system.ClearModifier(result.modifier);
    check(!changes.empty(), "retained modifier owns the effect");
    result.modifier.reset();
    check(changes.empty() && subject->GetOwnedModifiers().empty(), "last release reverses building changes");
}

void stock(const char* path) {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    sqlite3* raw = nullptr;
    const auto rc = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!rc, "open gameplay rules read-only");
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    Test::CityProductionFixture f;
    Test::DistrictAmountFixture live(f);
    auto& context = f.catalog.context;
    context.m_pkDefinitions.reset();
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.LoadCatalogs();
    {
        Collections::Roster roster;
        EffectBindings bindings;
        for (const char* name : {"COLLECTION_PLAYER_CITIES", "COLLECTION_PLAYER_DISTRICTS", "COLLECTION_ALL_DISTRICTS"}) {
            auto factory = roster.Factory(MakeHash(name), name);
            bindings.modifiers.collections.push_back(std::make_shared<CollectionFactory>(factory.value()));
        }
        GameEffects::Instance game(f.objects.pool, std::move(bindings));
        auto& system = game.GetModifierSystem();
        auto city = f.objects.MakeObject(&f.city);
        auto player = f.objects.MakeObject(&f.game.players[0]);
        f.city.yields.emplace(CityYields{f.city.city, f.city.citizens, f.city.queue, f.yields, f.city.plot_state});
        auto& y = *f.city.yields;
        y.buildings.resize(GameCore::Definitions::GetBuildingDefinitions().size());
        // These rows include conditional effects. Exercise their products on chosen
        // subjects separately from eligibility and collection enumeration.
        auto rows = game.GetDatabaseUtility().GetModifierDefinitions(R"(
            SELECT ModifierId FROM Modifiers JOIN DynamicModifiers USING (ModifierType)
            WHERE EffectType IN (
                'EFFECT_ADJUST_BUILDING_YIELD_CHANGE', 'EFFECT_ADJUST_BUILDING_YIELD_MODIFIER',
                'EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT', 'EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE',
                'EFFECT_ADJUST_CITY_YIELD_PER_POPULATION', 'EFFECT_ADJUST_WONDER_YIELD_CHANGE',
                'EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS')
            ORDER BY Modifiers.rowid)");
        check(rows.size() == 67, "stock yield definition count");
        const auto calls = f.gameplay.GetCallCount();
        for (const auto& row : rows) {
            auto factory = system.GetLibrary().GetModifierFactoryByType(row->GetTypeId());
            check(factory && factory->effect, row->GetId().c_str());
            auto type = factory->GetEffectTypeId();
            auto subject = type == MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS")
                ? live.subject : city;
            auto product = factory->effect->create(row, factory->collection ? player : subject);
            check(product && product->apply(subject, 0), row->GetId().c_str());
            const auto* id = row->GetId().c_str();
            if (type == MakeHash("EFFECT_ADJUST_BUILDING_YIELD_CHANGE")) {
                const bool envoy = std::ranges::any_of(row->GetArguments(), [](const auto& arg) {
                    return arg.name == "CityStatesOnly" && arg.value == "1";
                });
                const auto& change = envoy ? y.city_states : y.adjustments;
                check(change.size() == 1 && change.front().amount > 0 && change.front().yield >= 0, id);
            } else if (type == MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIER")) {
                check(y.modifiers.size() == 1 && y.modifiers.front().amount == 100, id);
            } else if (type == MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT")) {
                check(!y.modifiers.empty() && std::ranges::all_of(y.modifiers,
                      [](const auto& item) { return item.amount == 50; }), id);
            } else if (type == MakeHash("EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE")) {
                check(std::ranges::all_of(y.effects, [](const auto& item) { return item.change == 1; }), id);
            } else if (type == MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_POPULATION")) {
                const int amount = row->GetId() == "COMMUNISM_PRODUCTIVE_PEOPLE" ? 153 :
                                   row->GetId() == "THEOCRACY_RELIGIOUS_PEOPLE" ? 128 : 256;
                check(std::ranges::count(y.effects, amount, &CityYieldEffects::extra_per_population_q8) == 1, id);
            } else if (type == MakeHash("EFFECT_ADJUST_WONDER_YIELD_CHANGE")) {
                check(y.wonder_changes.size() == 1 && y.wonder_changes.front().amount == 4, id);
            } else {
                const auto& mirrors = live.site.instance.AdjacencyMirrors();
                check(mirrors.size() == 1 && int(mirrors.front().m_eYieldToMirror) >= 0 &&
                      int(mirrors.front().m_eYieldToGrant) >= 0 && mirrors.front().m_iMirrorCount == 1, id);
            }
            check(product->remove(subject, 0) && y.adjustments.empty() && y.city_states.empty() &&
                  y.modifiers.empty() && live.site.instance.AdjacencyMirrors().empty() &&
                  std::ranges::all_of(y.effects, [](const auto& item) {
                      return !item.change && !item.extra_per_population_q8;
                  }) && std::ranges::all_of(y.wonder_changes, [](const auto& item) { return !item.amount; }), id);
        }
        auto attached = system.AttachModifier(city, "FEED_THE_WORLD_SHRINE_FOOD3_MODIFIER", true);
        check(!attached.code && attached.modifier && y.adjustments.size() == 1 &&
              y.adjustments.front().amount == 3, "stock shrine food modifier");
        system.ClearModifier(attached.modifier);
        attached.modifier.reset();
        check(y.adjustments.empty(), "stock shrine effect removed");
        check(f.gameplay.GetCallCount() == calls, "stock yield effects consume no gameplay random draws");
    }
    context.ShutdownGame();
    context.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2) stock(argv[1]);
        registered_yields();
        changes();
        city_bonuses();
        terrain_bonuses();
        resources();
        buildings();
        building_bonuses();
        districts();
        regional();
        appeal_bonus();
        native_city_yields();
        city_pairs();
        district_pairs();
        player_pairs();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
