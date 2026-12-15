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
#include "Simulation/Modifiers/AmountEffects.hpp"
#include <ranges>

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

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
    GameCore::Map::IInstance map{10, 8, true, false};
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

    GameEffects::Effects::AdjustCityAllYieldsChange all;
    events.clear();
    check(all.Initialize({.amount_q8 = -257}) && all.amount == -2 && all.Apply(c)
          && events == std::vector<Id>{0, 1, 2, 3, 4, 5} && y.GetYield(food) == -512,
          "all yield definitions in order");
    events.clear();
    check(all.Remove(c) && events == std::vector<Id>{0, 1, 2, 3, 4, 5}
          && y.GetYield(food) == 0 && y.effects[faith].change == 0, "all yields removed");
    events.clear();
    const std::array indices{gold, -1, production, gold};
    check(all.Apply(c, indices) && y.GetYield(gold) == -1024 && all.Remove(c, indices)
          && events == std::vector<Id>{gold, production, gold, gold, production, gold},
          "skip invalid indices and retain repeated collection entries");
    f.defs.yields.clear();
    events.clear();
    check(all.Apply(c) && all.Remove(c) && events.empty(), "empty definition collection");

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

    GameEffects::Effects::AdjustCityYieldPerPopulation population;
    check(population.Initialize({production, -65}) && population.Apply(c)
          && y.GetYield(production) == -195 && population.Remove(c)
          && !c.GetExtraYieldPerPopulation(production), "fractional population bonus");
    check(population.Initialize({food, 0x1000001}) && population.Apply(c)
          && c.GetExtraYieldPerPopulation(food) == 0x1000000 && population.Remove(c)
          && !c.GetExtraYieldPerPopulation(food), "population amount passes through single precision");
    check(population.Initialize({food, std::numeric_limits<Id>::max()}) && population.Apply(c)
          && c.GetExtraYieldPerPopulation(food) == std::numeric_limits<Id>::min()
          && population.Remove(c) && !c.GetExtraYieldPerPopulation(food), "signed Q8 wraps");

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
    GameEffects::Effects::AdjustCityYieldPerTerrainType bonus;
    check(bonus.Initialize({.yield = food, .amount_q8 = 128, .terrain = 5})
          && bonus.Apply(c) && bonus.Apply(c) && y.CalculateYieldPerTerrainType(food) == 2,
          "fractional terrain rows stack");
    y.AddYieldPerTerrainType(5, food, 129);
    y.AddYieldPerTerrainType(5, gold, 128);
    y.AddYieldPerTerrainType(4, food, 128);
    const auto first = y.terrain_yields[0];
    check(first.Matches(y.terrain_yields[1]) && !first.Matches(y.terrain_yields[2])
          && !first.Matches(y.terrain_yields[3]) && !first.Matches(y.terrain_yields[4]),
          "terrain predicate includes raw Q8 amount");
    check(bonus.Remove(c) && y.terrain_yields.size() == 3 && y.terrain_yields[0].amount_q8 == 129
          && y.CalculateYieldPerTerrainType(food) == 1, "remove every exact match in stable order");
    y.RemoveYieldPerTerrainType(5, gold, 128);
    check(y.terrain_yields.size() == 2 && y.terrain_yields[1].terrain == 4, "direct terrain removal");

    Test::YieldEffectFixture args;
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
    GameEffects::Effects::AdjustResourceYieldByCount count;
    GameEffects::Effects::AdjustYieldByNumberOfResources kinds;
    check(count.Initialize({gold, 511}) && count.Apply(c) && y.GetYield(gold) == 5 * 256,
          "count bonus weights repeated resources");
    check(kinds.Initialize({gold, 512}) && kinds.Apply(c) && y.GetYield(gold) == 9 * 256,
          "number bonus counts distinct resources");
    check(count.Remove(c) && y.GetYield(gold) == 4 * 256 && kinds.Remove(c) && !y.GetYield(gold),
          "independent resource removals");
}

void buildings() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    std::array<BuildingDefinition, 4> definitions{};
    definitions[0].rules.prerequisite_district = 3;
    definitions[1].rules.prerequisite_district = 4;
    definitions[2].rules.prerequisite_district = 3;
    PlayerBuildingProduction owner{{1, 1, -1, 3}};
    BuildingProduction production_rules{definitions};
    production_rules.player = &owner;
    c.queue.effects.buildings = &production_rules;
    c.buildings.entries[1] = {22, 0, false};
    y.buildings[1].changes = {{production, 2}};
    y.buildings[1].replaces = {0};

    GameEffects::Effects::AdjustBuildingYieldModifier percent;
    check(!percent.Initialize({.building = 1}) && !percent.Initialize({.yield = production})
          && percent.Initialize({production, 50 * 256 + 12, 0}) && percent.Apply(c)
          && y.GetYield(production) == 3 * 256, "require both indices and use generic building");
    GameEffects::Effects::AdjustBuildingYieldChange flat;
    check(flat.Initialize({production, 767, 0}) && flat.Apply(c) && flat.building == 1
          && y.GetYield(production) == 6 * 256, "owner replacement before local adjustment");
    GameEffects::Effects::AdjustBuildingYieldChange envoy;
    check(envoy.Initialize({.yield = production, .amount_q8 = 2 * 256, .building = 0,
                            .city_states_only = true}) && envoy.Apply(c) && envoy.building == 1
          && y.GetYield(production) == 8 * 256, "city-state component after percentage");
    check(envoy.Remove(c) && y.city_states.empty() && flat.Remove(c) && y.adjustments.empty()
          && percent.Remove(c) && y.modifiers.empty() && y.GetYield(production) == 2 * 256,
          "separate components reversed");
    check(flat.Initialize({production, 256, 2}) && flat.Apply(c) && flat.building == -1
          && flat.Remove(c) && y.adjustments.empty(), "unavailable replacement is a successful no-op");
    check(flat.Initialize({production, 256, 0}) && flat.Apply(c), "resolve once on apply");
    owner.build_buildings[1] = 3;
    check(flat.Remove(c) && flat.building == 3 && y.GetYieldChange(1, production) == 1
          && y.GetYieldChange(3, production) == -1, "remove resolves the retained type again");

    GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict group;
    check(!group.Initialize({.district = 3}) && !group.Initialize({.yield = food})
          && group.Initialize({.yield = food, .amount_q8 = -257, .district = 3}) && group.Apply(c)
          && y.modifiers.size() == 2 && y.modifiers[0].building == 0 && y.modifiers[1].building == 2
          && y.modifiers[1].amount == -2, "visit matching prerequisites including unowned definitions");
    check(group.Remove(c) && y.modifiers.empty(), "group removal rechecks definition prerequisites");
    const std::array indices{-1, 0, 3, 2};
    check(group.Apply(c, indices) && y.modifiers.size() == 1 && y.modifiers.front().building == 3
          && group.Remove(c, indices) && y.modifiers.empty(), "skip unresolved building indices");
}

void building_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.buildings.entries[0] = {22, 0, false};
    y.buildings[0].wonder = true;
    y.buildings[0].powered = {{gold, 1}, {gold, 2}};
    GameEffects::Effects::AdjustWonderYieldChange wonder;
    check(wonder.Initialize({gold, 511}) && wonder.Apply(c) && y.GetYield(gold) == 256
          && wonder.Remove(c) && !y.GetYield(gold) && y.wonder_changes.size() == 1,
          "wonder amount returns to zero and keeps its row");

    Test::YieldEffectFixture args;
    auto powered = args.Create<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>("YIELD_GOLD", "2");
    check(powered->Apply(&c) && !y.GetYield(gold),
          "unpowered rows contribute nothing");
    y.fully_powered = true;
    check(y.GetYield(gold) == 7 * 256 && powered->Remove(&c) && y.GetYield(gold) == 3 * 256,
          "powered bonus paid for each row");

    GameEffects::Effects::CityAdjustBuildingFeatureYieldChange feature;
    f.rules.plots[22].feature = 1;
    y.ChangeYieldChangeFromFeature(-1, food, 4);
    y.ChangeYieldChangeFromFeature(1, -1, 4);
    y.ChangeYieldChangeFromFeature(1, food, 0);
    check(y.features.size() == 1 && !y.features[0].amount, "feature append requires both references");
    check(feature.Initialize({.yield = food, .amount_q8 = 513, .feature = 1})
          && feature.Apply(c) && y.GetYield(food) == 512 && feature.Remove(c)
          && y.GetYield(food) == 512 && y.features.size() == 2,
          "negative feature delta discards the temporary copy");
    check(feature.Initialize({.yield = food, .amount_q8 = -1, .feature = 1})
          && feature.Apply(c) && y.features.size() == 2 && feature.Remove(c)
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
    auto& rates = site.yields;
    c.plot_state.districts.push_back(&state);
    Test::YieldEffectFixture args;
    auto base = args.Create<GameEffects::Effects::AdjustDistrictBaseYieldChange>("YIELD_PRODUCTION", "4.25");
    auto flat = args.Create<GameEffects::Effects::AdjustDistrictYieldChange>("YIELD_PRODUCTION", "-0.25");
    auto percent = args.Create<GameEffects::Effects::AdjustDistrictYieldModifier>("YIELD_PRODUCTION", "50");
    GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus mirror;
    check(base->Apply(&site.instance) && flat->Apply(&site.instance) && percent->Apply(&site.instance)
          && y.GetYield(production) == 5 * 256, "percentage excludes ordinary district changes");
    check(mirror.Initialize({.yield_to_mirror = production, .yield_to_grant = gold})
          && mirror.Apply(rates) && mirror.Apply(rates) && rates.mirrors[0].count == 2
          && y.GetYield(gold) == 6 * 256, "mirror grants only the modified adjacency once");
    state.pillaged = true;
    check(!y.GetYield(production) && !y.GetYield(gold), "pillage suppresses both district paths");
    state.pillaged = false;
    check(mirror.Remove(rates) && y.GetYield(gold) == 6 * 256 && mirror.Remove(rates)
          && !y.GetYield(gold) && percent->Remove(&site.instance) && y.GetYield(production) == 3 * 256
          && base->Remove(&site.instance) && y.GetYield(production) == -256
          && flat->Remove(&site.instance) && !y.GetYield(production), "independent reversals");
    base = args.Create<GameEffects::Effects::AdjustDistrictBaseYieldChange>("UNKNOWN", "1");
    check(base->Apply(&site.instance) && rates.GetBaseYieldChange(7) == 1
          && base->Remove(&site.instance) && !rates.GetBaseYieldChange(-1), "missing district yield uses fallback");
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
    GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking stack;
    check(extra->Apply(&site.instance)
          && y.GetYield(production) == 3 * 256, "incoming regional bonus uses source district");
    check(stack.Initialize({production, 0}) && stack.Apply(c) && stack.Apply(c)
          && y.GetYield(production) == 5 * 256 && stack.Remove(c) && y.IsAllowIncomingRegionalStacking(production)
          && stack.Remove(c) && y.GetYield(production) == 3 * 256, "counted stacking on receiving city");
    check(extra->Remove(&site.instance) && y.GetYield(production) == 2 * 256, "regional removal");
}

void appeal_bonus() {
    Fixture f;
    auto& r = f.rules;
    f.defs.districts.resize(1);
    r.players.slots[0] = {0, &f.player};
    r.cities.push_back(f.city.plot_state);
    auto& city = r.cities.front();
    auto& plot = r.plots[22];
    plot.owner = 0;
    plot.city_id = city.key.id;
    plot.SetAppeal(3);
    GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal bonus;
    check(bonus.Initialize({.yield = science, .district = 0, .required_appeal_q8 = 3 * 256 + 1,
                            .tiles_required_q8 = 513, .yield_change_q8 = 5 * 256, .description = "LOC_APPEAL_DESCRIPTION"})
          && bonus.description == "LOC_APPEAL_DESCRIPTION"
          && bonus.Apply(city) && r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)) == 2,
          "appeal threshold inclusive and divisor applied");
    plot.SetAppeal(2);
    check(!r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)), "low appeal skips the grant");
    city.AddDynamicAdjacencyBonus(0, -1, -1, false, 3, false, science, 1, 10);
    check(bonus.Remove(city) && city.dynamic_adjacency.empty(), "removal ignores divisor and amount");
    check(bonus.Initialize({.district = 0, .required_appeal_q8 = -1}) && bonus.Apply(city)
          && bonus.Remove(city) && bonus.Initialize({}) && bonus.description.empty() && bonus.tiles == 1 && bonus.Apply(city)
          && bonus.Remove(city) && city.dynamic_adjacency.empty(), "negative threshold or missing district");
}
} // namespace

int main() {
    try {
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

// XP2 test 0x2575c70 AdjustBuildingYieldChange::AdjustBuildingYieldChange

// XP2 test 0x246f6e0 AdjustBuildingYieldModifier::AdjustBuildingYieldModifier

// XP2 test 0x25761d0 AdjustBuildingYieldModifiersForDistrict::AdjustBuildingYieldModifiersForDistrict

// XP2 test 0x2576c90 AdjustCityAllYieldsChange::AdjustCityAllYieldsChange

// XP2 test 0x2577750 AdjustCityAllowedIncomingRegionalStacking::AdjustCityAllowedIncomingRegionalStacking




// XP2 test 0x257f8d0 AdjustCityYieldPerPopulation::AdjustCityYieldPerPopulation


// XP2 test 0x247f2d0 AdjustCityYieldPerTerrainType::AdjustCityYieldPerTerrainType



// XP2 test 0x2485430 AdjustDistrictYieldBasedOnAdjacencyBonus::AdjustDistrictYieldBasedOnAdjacencyBonus

// XP2 test 0x2582490 AdjustDistrictYieldBasedOnAppeal::AdjustDistrictYieldBasedOnAppeal





// XP2 test 0x24aa9c0 AdjustResourceYieldByCount::AdjustResourceYieldByCount

// XP2 test 0x24ce120 AdjustWonderYieldChange::AdjustWonderYieldChange

// XP2 test 0x24ce680 AdjustYieldByNumberOfResources::AdjustYieldByNumberOfResources

// XP2 test 0x24d1a50 CityAdjustBuildingFeatureYieldChange::CityAdjustBuildingFeatureYieldChange
