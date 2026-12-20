#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/DistrictYields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "PlotRows.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Trade.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;
namespace py = Simulation::PlotYield;
using Index = CityYields::Index;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};
constexpr Index food = types.food, production = types.production, gold = types.gold;
constexpr Index science = types.science, culture = types.culture, faith = types.faith;
constexpr auto building_kind = 0xd8a30267u, unit_kind = 0x15d11e18u, district_kind = 0x080d3734u;

void Check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{types};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player player;
    City city{3, 0};
    GameCore::City::Citizens citizens;
    GameCore::City::Buildings owned;
    GameCore::City::BuildQueue queue;
    py::CityState state{{0, 9}, 502, &owned};
    CityYields yields{city, citizens, queue, rules, state};

    Fixture() {
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        rules.players.slots[0] = {0, &player};
        owned.entries.resize(2);
        yields.buildings.resize(2);
    }
};

GameCore::City::YieldPerTerrainType terrainRow(Index terrain, Index yield, Index raw) {
    GameCore::City::YieldPerTerrainType row;
    row.m_eTerrainType = GameCore::TerrainTypes(terrain);
    row.m_eYieldType = GameCore::YieldTypes(yield);
    row.m_xAmount.SetRaw(raw);
    return row;
}

void CheckTerrainRows() {
    using GameCore::City::YieldPerTerrainType;
    YieldPerTerrainType assigned;
    Check(assigned.m_xAmount.IsZero(), "zero default fixed point");
    const auto original = terrainRow(7, production, -257);
    const auto intact = [](const YieldPerTerrainType& row) {
        return row.Matches(GameCore::TerrainTypes(7), GameCore::YieldTypes(production), GameCore::FixedPoint::FromRaw(-257));
    };
    YieldPerTerrainType copy(original);
    Check(intact(copy) && &(assigned = copy) == &assigned && intact(assigned), "copy both selectors and raw Q8");
    YieldPerTerrainType moved(std::move(copy));
    Check(intact(moved) && intact(copy), "move constructor copies the fixed point");
    assigned = terrainRow(-1, gold, 0);
    Check(&(assigned = std::move(moved)) == &assigned && intact(assigned) && intact(moved),
        "move assignment leaves raw Q8 and selectors in the source");
}

void CheckTiles() {
    Fixture f;
    f.defs.terrains = PlotRows::terrains({{111}});
    f.defs.terrain_changes = {{111, {py::production, 2}}};
    f.defs.improvements = {{0x1001}, {0x1002}};
    f.state.plots = {502, -1, 501, 500, 499};
    f.citizens.plots = {{1, 0}, {2, 1}, {1, 2}, {0, 0}, {-1, 0}};
    for (auto i : {499, 500, 501, 502, 503}) f.rules.plots[i].terrain = 0;
    auto& y = f.yields;
    Check(y.GetPlotWorkers(*f.map.GetPlot(501)) == 3 && y.GetPlotWorkers(*f.map.GetPlot(503)) == 0,
        "worker lookup uses city index and includes forced workers");
    f.rules.plots[503].improvement = 0;
    f.rules.plots[500].improvement = 1;
    y.outside_improvements = {-1, 0};
    y.improvement_plots = {-1, 503, 500, 501};
    Check(y.GetYieldFromTiles(production) == 8 * 256, "positive workers and present plots only");
    y.capital = true;
    Check(y.GetYieldFromTiles(production) == 10 * 256, "capital adds matching improvement plots once");
    GameCore::Player::Improvements player;
    y.improvements = &player;
    Check(y.GetYieldFromTiles(production) == 8 * 256, "live player supersedes supplied improvement list");
    player.AddImprovement(503);
    Check(y.GetYieldFromTiles(production) == 10 * 256, "capital follows builder additions");
    player.Reset();
    Check(y.GetYieldFromTiles(production) == 8 * 256, "player reset detaches outside improvements");
    player.AddImprovement(503);
    f.rules.plots[503].improvement = -1;
    Check(y.GetYieldFromTiles(production) == 8 * 256, "improvement was removed");
    y.working_cities = {{499, 9}, {500, 9}, {501, 9}, {502, 7}};
    y.terrain_yields = {terrainRow(0, production, 128), terrainRow(0, production, -1),
        terrainRow(0, food, 512), terrainRow(-1, production, 999)};
    Check(y.CalculateYieldPerTerrainType(production) == 0
        && y.CalculateYieldPerTerrainType(food) == 6, "per-row floor, working city independent of workers");
}

void CheckPopulation() {
    Fixture f;
    auto& y = f.yields;
    Check(y.GetYieldFromPopulation(science) == 384 && y.GetYieldFromPopulation(culture) == 230,
        "three citizens multiply before percentage division");
    y.effects[culture].extra_per_population_q8 = -1;
    y.effects[production].extra_per_population_q8 = 64;
    Check(y.GetYieldFromPopulation(culture) == 227 && y.GetYieldFromPopulation(production) == 192,
        "fractional bonuses for all citizens");
    f.citizens.unassigned = -1;
    y.gold_per_citizen = -2;
    Check(y.GetYieldFromPopulation(gold) == 0 && y.GetGoldFromCitizens() == 0,
        "nonpositive unassigned and gold effect");
    f.citizens.unassigned = 1;
    y.gold_per_citizen = 2;
    Check(y.GetYieldFromPopulation(gold) == 128 && y.GetGoldFromCitizens() == 1536
        && y.CalculateYield(gold).Value() == 1664, "two distinct gold components");
}

void CheckBuildings() {
    Fixture f;
    auto& y = f.yields;
    auto& def = y.buildings[1];
    def.changes = {{-1, 22}, {production, 2}, {production, 1}, {food, 4}};
    def.powered = {{production, 1}, {production, 2}, {-1, 15}, {gold, 17}};
    def.per_era = {{production, 1}, {production, 2}, {gold, 9}};
    y.effects[production].powered_row_bonus = 1;
    Check(y.CalculateYieldFromBuildingType(1, production, false) == 3 * 256
        && y.CalculateYieldFromBuildingType(1, production, true) == 8 * 256,
        "powered bonus applies for each matching row");
    py::DistrictState campus{1, true};
    def.prerequisite = &campus;
    def.copies = {DistrictCopy{culture, production}, DistrictCopy{science, production}, std::nullopt};
    y.district_yield = [&](const py::DistrictState& district, Index yield) {
        Check(&district == &campus && yield == science, "use last non-null district copy");
        return 3;
    };
    def.wonder = true;
    y.wonder_changes = {{food, 5}, {production, 1}, {production, 2}};
    y.adjustments = {{0, gold, 1}, {0, production, 2}, {1, production, 8}};
    y.city_states = {{0, production, 2}, {1, production, 9}};
    y.build_building[0] = 1;
    Check(y.FindYieldChange(1, production) == &y.adjustments[1] && !y.FindYieldChange(1, culture)
        && y.FindYieldChangeCityStates(1, production) == &y.city_states[0]
        && !y.FindYieldChangeCityStates(1, culture), "first applicable direct or replacement rows");
    Check(y.GetYieldChange(1, production) == 6 && y.GetYieldChange(1, food) == 5
        && y.GetYieldChangeCityStates(1, production) == 2, "first replacement and wonder matches");
    def.replaces = {0, 1};
    y.modifiers = {{1, production, 75}, {0, production, -25}, {0, production, 50}};
    Check(y.FindYieldModifier(1, production) == &y.modifiers[0] && !y.FindYieldModifier(1, food),
        "raw modifier lookup uses exact type");
    Check(y.GetGenericEquivalent(0) == 0 && y.GetGenericEquivalent(1) == 0
        && y.GetYieldModifier(1, production) == -25 && y.GetYieldModifier(1, food) == 0,
        "first generic definition and modifier");
    y.features = {{5, production, 3}, {5, production, -1}, {3, production, 7}, {5, food, 1}};
    f.rules.plots[502].feature = 5;
    Check(y.GetYieldChangeFromFeature(5, production) == 2, "all feature rows");
    Check(y.CalculateYieldFromOwnedBuilding(1, production) == 0, "building absent");
    f.owned.entries[1] = {502, 1, false};
    Check(y.ApplyYieldModifiers(3 * 256 + 1, 1, production) == 2624,
        "adjustment and feature before percent, final city state addition");
    y.game_era = 3;
    y.fully_powered = true;
    Check(y.CalculateYieldFromOwnedBuilding(1, production) == 4736
        && y.GetYieldFromBuildings(production) == 4736, "two elapsed eras before modifier");
    y.game_era = 0;
    Check(y.CalculateYieldFromOwnedBuilding(1, production) == 3584, "future era is not a deduction");
    f.owned.entries[1].pillaged = true;
    Check(y.CalculateYieldFromBuildings(production).Value() == 0, "pillaged building skipped");
    f.owned.entries[0] = {502, 0, false};
    y.buildings[0].changes = {{food, 6}};
    def.valid = false;
    Check(y.CalculateYieldFromBuildingType(1, food, true) == 0
        && y.CalculateYieldFromBuildings(food).Value() == 0, "missing definition discards prior sum");
}

void CheckRegional() {
    Fixture f;
    auto& y = f.yields;
    f.owned.entries[0] = {502, 0, false};
    GameCore::City::Buildings other{{{504, 0, false}, {505, 0, false}}};
    f.rules.cities = {f.state, {{1, 3}, 502, &other}, {{0, 8}, 504, &other}};
    y.other_power[8] = true;
    auto& local = y.buildings[0];
    local.regional_range = 1;
    local.changes = {{production, 2}};
    local.per_era = {{production, 100}};
    local.powered = {{production, 2}};
    y.game_era = 3;
    y.effects[production].powered_row_bonus = 1;
    y.adjustments = {{0, production, 1}};
    y.regional_districts[502] = {0, {{production, 1}}};
    Index total = 999;
    Check(y.CalculateRegionalYield(0, production, total) == 1024 && total == 1024,
        "local regional excludes era and remote out of range");
    Check(y.CalculateYieldFromOwnedBuilding(0, production) == 304 * 256,
        "direct owned query includes both age and district bonus");
    y.regional_districts[504] = {1, {{production, 1}}};
    Check(y.CalculateRegionalYield(0, production, total) == 1536 && total == 2560,
        "extended radius inclusive, remote power, recipient row bonus and local adjustments only");
    auto& replacement = y.buildings[1];
    replacement.regional_range = 3;
    replacement.changes = {{production, 6}};
    replacement.cost = 30;
    replacement.mutually_exclusive = {0};
    local.mutually_exclusive = {-1, 0, 1};
    Check(!y.IsAllowIncomingRegionalStacking(-1) && !y.IsAllowIncomingRegionalStacking(6)
        && !y.IsAllowIncomingRegionalStacking(production)
        && y.CalculateYieldFromBuildings(production).Value() == 1536, "exclusive tie takes higher cost");
    local.cost = 30;
    Check(y.GetYieldFromBuildings(production) == 1536, "equal cost takes higher index");
    replacement.changes = {{production, 7}};
    Check(y.GetYieldFromBuildings(production) == 1792, "higher yield wins");
    y.effects[production].regional_stacking = 1;
    Check(y.IsAllowIncomingRegionalStacking(production) && y.GetYieldFromBuildings(production) == 4352,
        "stacking uses all in-range copies including mutually exclusive types");
    other.entries[0].pillaged = true;
    Check(y.GetYieldFromBuildings(production) == 2816, "pillaged remote copy excluded");
}

void CheckDistricts() {
    Fixture f;
    py::DistrictState district{2, true};
    f.state.districts = {&district};
    auto& plot = f.rules.plots[502];
    plot.owner = 0;
    plot.appeal = 4;
    DistrictYields d{f.rules, district, *f.map.GetPlot(502)};
    d.ChangeYieldChange(production, 1);
    d.ChangeYieldChange(gold, 8);
    d.appeal = {{production, 1, 2}, {production, 4, 1}, {production, 5, 2}, {gold, 0, 3}};
    d.ChangeBaseYieldChange(production, -1);
    d.ChangeBaseYieldChange(gold, -1);
    d.ChangeAdjacencyYieldModifier(production, 50);
    d.ChangeAdjacencyYieldModifier(gold, -25);
    d.AddYieldAdjacencyBonusMirror(gold, production);
    d.AddYieldAdjacencyBonusMirror(production, gold);
    f.defs.districts.resize(3);
    f.defs.districts[2].adjacency = {0, 1};
    f.defs.adjacency = {{"Quarry", {production, 1}}, {"River", {gold, 2}}};
    f.defs.adjacency[0].improvement = 0;
    f.defs.adjacency[1].river = true;
    f.rules.plots[501].improvement = 0;
    plot.river = true;
    f.yields.district_yield = [&](const py::DistrictState&, Index yield) { return d.GetYield(yield); };
    Check(d.GetAppealYield(production) == 3, "all qualifying appeal bands including equality");
    Check(d.GetAdjacencyYield(production, false) == 3 && d.GetAdjacencyYield(production, true) == 4,
        "whole percent adjustment applies after appeal");
    Check(d.GetBaseYield(production) == 4 && d.GetYield(production) == 8
        && f.yields.GetProductionYield() == 2048, "mirrors only source adjacency and not its base");
    district.pillaged = true;
    f.defs.adjacency.clear(); // Any map query would now fail on a dangling row.
    Check(d.GetBaseYield(production) == 0 && d.GetAdjacencyYield(production, true) == 0
        && f.yields.GetProductionYield() == 0, "pillaged district skips map query");
}

void CheckBase() {
    Fixture f;
    auto& y = f.yields;
    auto& row = y.effects[production];
    py::DistrictState district{0, true}, incomplete{1, false};
    f.state.districts = {nullptr, &incomplete, &district};
    y.district_yield = [&](const py::DistrictState& instance, Index yield) {
        Check(&instance == &district, "only completed districts");
        return yield == production ? 3 : 0;
    };
    row.per_district = 2;
    y.district_count = 3;
    Check(y.CalculateYieldFromDistricts(production).Value() == 9 * 256, "extra times district count");
    row.per_district = -1;
    Check(y.CalculateYieldFromDistricts(production).Value() == 3 * 256, "no negative per district");
    GameCore::City::Trade trade{f.state.key};
    trade.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(11));
    trade.ChangeNumForeignRoutesPassingThrough(3);
    y.trade = &trade;
    Check(y.GetYieldFromOutgoingTradeRoutes(production) == 0
        && y.GetYieldFromIncomingTradeRoutes(production) == 0
        && y.GetYieldFromForeignRoutesPassingThrough(production) == 33
        && y.GetYieldFromForeignRoutesPassingThrough(-1) == 0, "no route manager and passing count");
    GameCore::Trade::Manager routes{f.map};
    const WorkerCityID other{1, 8};
    routes.cities = {{f.state.key, 502}, {other, 501}};
    for (int id : {0, 1}) {
        auto& player = routes.players[id];
        player.Initialize(id, true, {routes.yield_count, 10, 9});
        player.met.insert(1 - id);
        player.capacity = 1;
        player.units = {{{id, 1}, routes.cities[id].plot}};
        player.revealed = {501, 502};
    }
    routes.base_range = 8;
    Check(routes.StartRoute(routes.players[0].units.front(), f.state.key, other, -1) &&
          routes.StartRoute(routes.players[1].units.front(), other, f.state.key, -1), "two active routes");
    routes.graph.EditEdge(0)->route.AdjustOriginYieldAmount(production, 77);
    routes.graph.EditEdge(1)->route.AdjustOriginYieldAmount(production, -8);
    routes.cities[0].m_iNumForeignRoutesPassingThrough = 3;
    routes.cities[0].ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(11));
    routes.Bind(y);
    Check(y.GetYieldFromOutgoingTradeRoutes(production) == 77 &&
          y.GetYieldFromIncomingTradeRoutes(production) == -8, "outgoing and incoming amounts");
    routes.cities[0].ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(-1));
    Check(y.GetYieldFromMajorTradePartners(production) == 0, "nonpositive partner bonus");
    routes.cities[0].ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(201));
    Check(y.GetYieldFromMajorTradePartners(production) == 200, "fractional partner bonus");
    y.local_resources = {0, -1, 1, 3};
    row.per_resource_count = 2;
    row.per_resource_type = 3;
    Check(y.GetCalculatedResourceYieldByCount(production) == 20
        && y.GetCalculatedYieldByNumberOfResources(production) == 6,
        "separate squared count and distinct positive resource bonuses");
    Check(y.GetCalculatedResourceYieldByCount(-1) == 0 && y.GetCalculatedYieldByNumberOfResources(-1) == 0,
        "invalid resource yield");
    row.great_works = 1;
    row.change = -2;
    row.project_q8 = 7;
    y.project = 123;
    Check(y.CalculateYield(production, 0u).base.Value() == 28 * 256 + 309,
        "ordered whole and fractional base sources");
    routes.graph.EditEdge(0)->route.AdjustOriginYieldAmount(production, 1);
    Check(y.CalculateYield(production, 0u).base.Value() == 28 * 256 + 310, "live outgoing yield change");
    y.effects[faith].project_q8 = -1;
    Check(y.CalculateYield(faith).Value() == 0, "negative project yields ignored");
    y.ClearProjectYields();
    Check(y.project == 0xffffffffu && row.project_q8 == 0 && y.effects[faith].project_q8 == 0,
        "project reset clears all yield indices");
}

void CheckHappinessModifiers() {
    Fixture f;
    auto& y = f.yields;
    const auto happy = Happiness::Happy;
    y.AddCityHappinessModifier(happy, production, 1, 0, -2);
    y.AddCityHappinessModifier(happy, production, 1, -1, 0);
    Check(y.happiness_modifiers.empty(), "at least one amount must be positive");
    for (const auto& key : {HappinessYield{happy, food, 2, 4, 3},
                            HappinessYield{Happiness::Content, gold, 2, 4, 3},
                            HappinessYield{Happiness::Content, food, 2, 5, 3}}) {
        y.happiness_modifiers.clear();
        y.AddCityHappinessModifier(Happiness::Content, production, 1, 4, -1);
        y.AddCityHappinessModifier(Happiness::Content, production, 2, -3, 8);
        y.AddCityHappinessModifier(Happiness::Content, production, 3, 7, 0);
        y.AddCityHappinessModifier(key.happiness, key.yield, key.person_class, key.percent, key.points);
        y.AddCityHappinessModifier(Happiness::Content, production, 6, 4, 2);
        y.RemoveCityHappinessModifier(Happiness::Content, production, 6, 4, 2);
        Check(y.happiness_modifiers.size() == 5 && y.happiness_modifiers[1].points == 8,
            "nonnegative removal keeps mixed and duplicate rows");
        y.RemoveCityHappinessModifier(happy, gold, 5, -3, 0);
        Check(y.happiness_modifiers.size() == 1 && y.happiness_modifiers.front().person_class == 1 &&
              y.GetCityHappinessYieldModifier(Happiness::Content, production) == 1024,
            "amount matches drop one row, a level, yield or class match drops the tail");
        y.RemoveCityHappinessModifier(happy, food, 1, 0, -1);
        Check(y.happiness_modifiers.empty(), "negative points also enable removal");
    }
}

void CheckModifiers() {
    Fixture f;
    auto& y = f.yields;
    y.happiness = Happiness::Happy;
    y.happiness_modifiers = {{Happiness::Happy, production, 5}, {Happiness::Happy, production, -1},
        {Happiness::Happy, food, 10}, {Happiness::Content, production, 3}};
    Check(y.GetCityHappinessYieldModifier(y.happiness, production) == 1024
        && y.GetHappinessNonFoodYieldModifier(y.happiness, production) == 14 * 256
        && y.GetHappinessNonFoodYieldModifier(Happiness::Unrest, production) == -30 * 256
        && y.GetHappinessNonFoodYieldModifier(Happiness::None, production) == 0,
        "happiness level and matching effect rows");
    y.fully_powered = true;
    Check(y.GetPowerYieldModifier(production) == 0, "stock power modifier");
    y.loyalty_q8 = 75 * 256 + 255;
    auto& row = y.effects[production];
    row.change = 8;
    row.modifier_percent = 9;
    row.diplomatic_percent = -3;
    row.per_title_percent_q8 = 128;
    row.follower_percent = 2;
    y.established_governor_titles = 3;
    GameCore::City::Religion religion;
    religion.majority = 1;
    religion.entries = {{GameCore::ReligionTypes(0), 5, {}, false}, {GameCore::ReligionTypes(1), 2, {}, false}};
    y.religion = &religion;
    GameCore::Player::Religion founder{0};
    founder.AddReligiousBuildingModifier(production, 5, true);
    founder.AddReligiousBuildingModifier(production, 2, false);
    founder.AddReligiousBuildingModifier(gold, 15, false);
    WorshipYields worship{0, 0, founder.Values().worship_modifiers};
    Check(worship.GetReligiousBuildingYieldMultiplier(production, true) == 7
        && worship.GetReligiousBuildingYieldMultiplier(production, false) == 2, "founder-only bonuses");
    y.worship = [&](Index type) {
        Check(type == 1, "pass majority to worship provider");
        return worship;
    };
    Check(y.CalculateYield(production).modifier.Value() == 128, "followers apply without worship building");
    f.owned.entries[0] = {502, 0, true};
    Check(y.CalculateYield(production).Value() == 2201, "worship checks presence even if pillaged");
    worship.founder = 1;
    y.established_governor_titles.reset();
    Check(y.CalculateYield(production).modifier.Value() == 256, "foreign religion without governor");
    y.loyalty_q8 = 25 * 256;
    y.happiness = Happiness::Revolt;
    Check(y.CalculateYield(production).modifier.Value() == -100 * 256 && y.CalculateYield(production).Value() == 0,
        "sum is clamped to minus one hundred percent");
    y.effects[food].change = 2;
    Check(y.CalculateYield(food).Value() == 512, "food skips loyalty and happiness");
}

void CheckFaith() {
    Fixture f;
    auto& y = f.yields;
    y.effects[faith].change = 3;
    y.effects[faith].modifier_percent = 10;
    y.effects[faith].from_faith_percent = 100;
    y.effects[food].from_faith_percent = 33;
    Check(y.GetYieldOffsetFromFaith(faith) == 0 && y.GetYieldOffsetFromFaith(food) == 278
        && y.CalculateYield(food).Value() == 278, "faith conversion takes final Q8 and prevents recursion");
    y.effects[faith].change = -3;
    Check(y.GetYieldOffsetFromFaith(food) == -278 && y.CalculateYield(food).Value() == 0,
        "negative faith offset not added");
    y.effects[food].from_faith_percent = -33;
    Check(y.GetYieldOffsetFromFaith(food) == 0, "negative faith conversion ignored");
}

void CheckProduction() {
    Fixture f;
    auto& y = f.yields;
    f.city.m_iProductionBuildingChanges = 2;
    f.city.m_iProductionUnitChanges = 3;
    f.city.m_iProductionDistrictChanges = 4;
    f.queue.building_q8 = 288;
    f.queue.city_unit_q8 = 224;
    Simulation::GameAttribute a;
    a.base.total_q8 = 1;
    y.AddProductionSpecificYield(a, food, unit_kind);
    y.AddProductionSpecificYield(a, production, 0u);
    Check(a.Value() == 1, "non-production yield and unrecognized kind are inert");
    y.AddProductionSpecificYield(a, production, building_kind);
    Check(a.base.Value() == 513 && a.modifier.Value() == 13 * 256, "positive half rounds up");
    const auto unit = y.CalculateProductionSpecificYield(production, unit_kind);
    const auto district = y.CalculateProductionSpecificYield(production, district_kind);
    Check(unit.modifier.Value() == -12 * 256 && unit.base.Value() == 768
        && district.Value() == 1024, "negative half rounds toward positive infinity and identity stays flat");
    y.effects[production].change = 8;
    y.effects[production].modifier_percent = 25;
    f.queue.entries = {{{ProductionKind::building, 0}}};
    Check(y.CalculateYield(production).Value() == 3532 && y.CalculateYield(production, 0u).Value() == 2560,
        "queue kind and independent general modifier for overflow base");
    Check(y.GetYield(production, unit_kind) == 3182 && y.GetProductionYield(unit_kind) == 3182,
        "explicit kind overrides queue");
    y.locked = true;
    y.OnGameStateLocked(true);
    Check(y.GetYield(-1) == 0 && y.GetYield(500) == 0 && !y.cache[production], "invalid index skipped");
    Check(y.GetYield(static_cast<Index>(py::production)) == 3532 && y.cache[production] == 3532,
        "hash resolves to a cached yield index");
    f.queue.entries.clear();
    Check(y.GetProductionYield() == 3532 && y.GetYield(production, 0u) == 2560,
        "cache hit and explicit-kind bypass");
    y.locked = false;
    y.OnGameStateLocked(false);
    Check(y.GetYield(production) == 2560 && y.cache[production] == 3532, "unlock bypasses without reset");
    y.OnGameStateLocked(true);
    Check(!y.cache[production], "entering lock invalidates cache");
}

void CheckGranary() {
    Fixture f;
    auto& y = f.yields;
    f.city = {1, 3839};
    f.defs.terrains = PlotRows::terrains({{111}, {112}});
    f.defs.terrain_changes = {{111, {py::food, 1}}, {112, {py::food, 2}}, {112, {py::production, 1}}};
    f.defs.districts = {{py::city_center}};
    py::DistrictState center{0, true};
    f.state.plots = {502, 503, 501};
    WorkerPlot plots[3]{};
    for (Index i = 0; i < 3; ++i) {
        auto& plot = f.rules.plots[f.state.plots[i]];
        plot.owner = 0;
        plot.city_id = 9;
        plot.terrain = i == 0 ? 0 : 1;
        plots[i].owner = 0;
        plots[i].location = f.map.GetPlotXY(f.state.plots[i]);
    }
    f.rules.plots[502].district = &center;
    f.owned.entries[0] = {502, 0, false};
    y.buildings[0].changes = {{production, 2}, {culture, 1}, {gold, 5}, {science, 2}};
    y.buildings[1].changes = {{food, 1}};
    f.citizens.plots.resize(3);
    constexpr Economic standard{100};
    const WorkerYield available[]{{0}, {1}, {2}, {3}, {4}, {5}};
    const WorkerInputs workers{.city = f.state.key, .plots = plots, .yields = available,
        .food_surplus_q8 = [&] {
            return GameCore::City::Growth::GetFoodSurplus(f.city, y.GetYield(food), standard);
        }, .yield_rules = &f.rules};
    f.citizens.DoFoundCity(f.city, workers);
    Check(y.GetYield(food) == 1024 && y.GetProductionYield() == 1024, "Palace and first citizen");
    f.owned.entries[1] = {502, 0, false};
    Check(y.GetYield(food) == 1280 && y.GetProductionYield() == 1024, "Granary adds food only");
    const PopulationEffects effects{f.citizens, workers};
    GameCore::City::Growth::DoCityGrowth(f.city, {y.GetYield(food), 8, 2}, standard, &effects);
    Check(f.city.population == 2 && f.city.growth.GetFood() == 767
        && y.GetYield(food) == 1792 && y.GetProductionYield() == 1280,
        "live second worker adds food and a fifth production");
    GameCore::City::Growth::DoCityGrowth(f.city, {y.GetYield(food), 8, 2}, standard, &effects);
    Check(f.city.growth.GetFood() == 1535, "next growth step");
}
} // namespace

int main() {
    try {
        CheckTerrainRows();
        CheckTiles();
        CheckPopulation();
        CheckBuildings();
        CheckRegional();
        CheckDistricts();
        CheckBase();
        CheckHappinessModifiers();
        CheckModifiers();
        CheckFaith();
        CheckProduction();
        CheckGranary();
    } catch (const std::exception& exception) {
        std::cerr << exception.what() << '\n';
        return 1;
    }
}
