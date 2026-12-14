#include "c6/production_modifiers/production_modifiers.hpp"

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/city_yield.hpp"
#include "c6/production_commands/production_commands.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/found_city/found_city_effects.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::production_modifiers;

void Check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture {
    CityBuildQueue queue{};
    Map map{44, 26, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules world{map, defs};
    plot_yield::Player player{};
    City city{3, 0};
    CityCitizens citizens{};
    CityBuildings owned{};
    plot_yield::CityState state{{0, 9}, 502, &owned};
    CityYields yields{city, citizens, queue, world, state};
    std::array<ZoningDefinition, 3> zones{};
    PlayerDistrictProduction district_player{zones, {10, 12, 63}};
    DistrictProduction districts{district_player, world, {}, 502};
    std::array<ProjectDefinition, 3> projects{};
    ProjectStats stats{{0, 0, 0}};
    ProjectProduction work{projects, stats};
    std::array<BuildingDefinition, 4> buildings{};
    PlayerBuildingProduction building_player{};
    BuildingProduction construction{buildings};
    std::array<TrainingDefinition, 5> units{};
    PlayerUnitProduction unit_player{};
    UnitTraining training{units, unit_player, &city};
    initialization::Configuration config{};

    Fixture() {
        config.eras = {{101, 4}, {102, 7}, {103, 5}, {104, 7}};
        config.start_era = 0;
        defs.yields = {{plot_yield::food}, {plot_yield::production}};
        world.players.slots[0] = {0, &player};
        queue.effects.districts = &districts;
        queue.effects.projects = &work;
        queue.effects.buildings = &construction;
        queue.effects.units = &training;
        construction.player = &building_player;
        building_player.build_buildings = {2, 1, 2, -1};
        unit_player.build_units = {1, 1, -1, 3, 4};
        unit_player.entries.resize(5);
        unit_player.build_disabled = std::vector<bool>(5);
        queue.unit_modifiers.resize(5);
        queue.building_multipliers_q8.assign(4, 256);
        queue.district_multipliers_q8.assign(3, 256);
        queue.project_multipliers_q8.assign(3, 256);
        queue.district_feature_multipliers_q8.assign(2, 256);
        queue.wonder_feature_multipliers_q8.assign(2, 256);
        queue.buildings_q8.resize(4);
        queue.projects_q8.resize(3);
        queue.districts_q8.resize(3);
        queue.construction_plots.assign(4, -1);
        queue.zoning_plots.assign(3, -1);
    }
};

void CheckQueue() {
    CityBuildQueue q;
    const auto& view = q;
    q.pending_front = true;
    q.overflow_q8 = 1;
    Check(q.IsEmpty() && view.IsEmpty() && &q.GetQueue() == &view.GetQueue(), "queue view shares storage");
    q.GetQueue().push_back({{ProductionKind::building, -1}});
    Check(!view.IsEmpty() && !q.IsEmpty() && &view.GetQueue().front() == q.Front(),
        "invalid index still occupies the queue");
    q.GetQueue().clear();
    Check(view.IsEmpty() && q.pending_front && q.overflow_q8 == 1, "raw queue view bypasses front effects");
}

void CheckFactors() {
    Fixture f;
    auto& q = f.queue;
    q.ChangeBuildingProductionModifier(1, 10);
    q.ChangeBuildingProductionModifier(1, -10);
    q.ChangeDistrictProductionModifier(1, 25);
    q.ChangeProjectProductionModifier(-1, 50);
    q.ChangeProjectProductionModifier(2, -10);
    Check(q.GetBuildingProductionMultiplier(1) == 255 && q.GetBuildingProductionMultiplier(0) == 256 &&
        q.GetDistrictProductionMultiplier(1) == 320 && q.project_multipliers_q8 == std::vector{256, 256, 230},
        "each signed percent converted separately, project sentinel skipped");
    q.ChangeDistrictProductionModifier(-25);
    q.ChangeCityUnitProductionModifier(50);
    q.ChangeBuildingProductionModifier(25);
    q.ChangeBuildingNonWonderProductionModifier(50);
    Check(q.GetDistrictProductionModifier() == 192 && q.GetCityUnitProductionModifier() == 384 &&
        q.GetBuildingProductionModifier() == 320 && q.GetBuildingNonWonderProductionModifier() == 384,
        "global factors remain distinct from each other and indexed factors");
    q.ChangeRiverDistrictProductionModifier(-10);
    q.ChangeRiverWonderProductionModifier(50);
    q.ChangeWonderProductionModifier(10);
    q.ChangeAdjacentCityRiverBuildingProductionModifier(25);
    q.ChangeAdjacentCityRiverDistrictProductionModifier(50);
    q.ChangeDistrictAdjacentNaturalWonderProductionModifier(10, 1);
    Check(q.river_district_q8 == 230 && q.river_wonder_q8 == 384 && q.wonder_q8 == 281 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplier() == 320 &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 384 &&
        q.district_feature_multipliers_q8 == std::vector{256, 281}, "plot factors have independent storage");
    f.unit_player.ChangeProductionModifier(2, -10);
    Check(q.GetUnitProductionMultiplier(2) == 230, "city reads player change");
    q.building_q8 = std::numeric_limits<int>::max();
    q.ChangeBuildingProductionModifier(1);
    Check(q.GetBuildingProductionModifier() == std::numeric_limits<int>::min() + 1, "Q8 addition wraps");
}

void CheckCityYields() {
    Fixture f;
    auto& y = f.yields;
    auto& q = f.queue;
    y.ChangeBuildingProductionBonus(1);
    y.ChangeUnitProductionBonus(2);
    y.ChangeDistrictProductionBonus(3);
    Check(y.GetBuildingProductionBonus() == 1 && y.GetUnitProductionBonus() == 2 &&
        y.GetDistrictProductionBonus() == 3, "separate flat city bonuses");
    AdjustCityProductionBuilding building;
    AdjustCityProductionDistrict district;
    AdjustCityProductionUnit unit;
    const Arguments flat{.amount_q8 = 2 * 256 + 255};
    Check(building.Initialize(flat) && district.Initialize(flat) && unit.Initialize(flat) &&
        building.Apply(nullptr) && district.Apply(nullptr) && unit.Apply(nullptr) &&
        building.Apply(&y) && district.Apply(&y) && unit.Apply(&y) &&
        y.GetBuildingProductionBonus() == 3 && y.GetDistrictProductionBonus() == 5 &&
        y.GetUnitProductionBonus() == 4, "null city succeeds, fractional flat bonus discarded");
    AdjustAllBuildingProductionModifier buildings;
    AdjustAllUnitProductionModifier units;
    AdjustAllDistrictProductionModifier districts;
    Check(buildings.Initialize({.amount_q8 = 50 * 256}) && buildings.is_wonder && buildings.Apply(q) &&
        units.Initialize({.amount_q8 = 25 * 256}) && units.Apply(q) &&
        districts.Initialize({.amount_q8 = -24 * 256 - 1}) && districts.Apply(q), "category bonuses");
    const auto b = y.CalculateProductionSpecificYield(1, 0xd8a30267u);
    const auto u = y.CalculateProductionSpecificYield(1, 0x15d11e18u);
    const auto d = y.CalculateProductionSpecificYield(1, 0x080d3734u);
    Check(b.base.Value() == 768 && b.modifier.Value() == 50 * 256 &&
        u.base.Value() == 1024 && u.modifier.Value() == 25 * 256 &&
        d.base.Value() == 1280 && d.modifier.Value() == -25 * 256 &&
        y.CalculateProductionSpecificYield(1, 0).Value() == 0, "queue-driven production excludes generic carry");
    Check(buildings.Remove(q) && units.Remove(q) && districts.Remove(q) && q.building_q8 == 256 &&
        q.city_unit_q8 == 256 && q.district_q8 == 256, "remove city factors");
    Check(buildings.Initialize({.amount_q8 = 25 * 256, .is_wonder = false}) && buildings.Apply(q) &&
        q.non_wonder_q8 == 320 && q.building_q8 == 256 && buildings.Remove(q) && q.non_wonder_q8 == 256,
        "IsWonder false only changes the non-wonder multiplier");
    Check(building.Remove(nullptr) && district.Remove(nullptr) && unit.Remove(nullptr) &&
        building.Remove(&y) && district.Remove(&y) && unit.Remove(&y) &&
        y.GetBuildingProductionBonus() == 1 && y.GetDistrictProductionBonus() == 3 &&
        y.GetUnitProductionBonus() == 2, "remove flat bonuses");
    y.ChangeUnitProductionBonus(std::numeric_limits<int>::max());
    Check(y.GetUnitProductionBonus() == std::numeric_limits<int>::min() + 1, "flat bonus wraps");
}

void CheckPlotEffects() {
    Fixture f;
    auto& q = f.queue;
    AdjustRiverDistrictProduction river;
    AdjustRiverWonderProduction river_wonder;
    AdjustWonderProduction wonder;
    AdjustAdjacentCityRiverBuildingProduction crossing;
    AdjustAdjacentCityRiverDistrictProduction district_crossing;
    AdjustCityStrategicResourceRequirementModifier resources;
    const Arguments quarter{.amount_q8 = 25 * 256 + 1};
    Check(river.Initialize(quarter) && river.Apply(q) && q.river_district_q8 == 320 &&
        river_wonder.Initialize(quarter) && river_wonder.Apply(q) && q.river_wonder_q8 == 320 &&
        wonder.Initialize(quarter) && wonder.Apply(q) && q.wonder_q8 == 320 &&
        resources.Initialize(quarter) && resources.Apply(q) && q.strategic_resource_modifier_q8 == 64,
        "river, wonder and resource targets");
    Check(crossing.Initialize(quarter) && crossing.Apply(q) &&
        district_crossing.Initialize(quarter) && district_crossing.Apply(q) &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 320 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplier() == 320, "two city edge factors");
    int calls = 0;
    f.districts.river_crossing = [&](int direction) {
        ++calls;
        return direction == f.map.GetDirectionToPlot(502, 503);
    };
    q.SetConstructionPlot(1, 504);
    q.SetConstructionPlot(2, 501);
    q.SetConstructionPlot(3, 503);
    Check(q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(0) == 256 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(1) == 256 && calls == 0 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(2) == 256 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(3) == 320 && calls == 2,
        "building location must be adjacent and across the correct city edge");
    q.ChangeBuildingProductionModifier(3, 50);
    q.ChangeBuildingNonWonderProductionModifier(25);
    const ProductionItem item{ProductionKind::building, 3};
    Check(q.GetTurnsLeft(item, {.cost = 7}, 256) == 3, "estimate includes building, non-wonder and edge factors");
    ProgressUpdateParameters update;
    update.amount_q8 = 256;
    q.UpdateBuildingProgress({item}, {}, update, nullptr);
    Check(update.multiplier_q8 == 600 && q.buildings_q8[3] == 600, "building progress uses the live factors");
    update = {};
    update.amount_q8 = 256;
    q.UpdateBuildingProgress({item}, {.wonder = true}, update, nullptr);
    Check(update.amount_q8 == 480 && q.buildings_q8[3] == 1080, "wonder skips ordinary edge and non-wonder bonuses");
    Check(crossing.Remove(q) && district_crossing.Remove(q) &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(3) == 256 && calls == 4 &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 256, "neutral factor bypasses crossing queries");
    Check(river.Remove(q) && river_wonder.Remove(q) && wonder.Remove(q) && resources.Remove(q) &&
        q.river_district_q8 == 256 && q.river_wonder_q8 == 256 && q.wonder_q8 == 256 &&
        q.strategic_resource_modifier_q8 == 0, "remove river, wonder and resource targets");
}

void CheckRecordedGranaryFactors() {
    // Linux Granary round one. The archived catalog has 31 features and
    // the two Ikkil arguments both supply 50 percent for feature 27.
    CityBuildQueue q;
    q.Reset({109, 116, 28, 34, 31});
    const Arguments ikkil{.amount_q8 = 50 * 256, .feature = 27};
    AdjustDistrictAdjacentNaturalWonderProduction district;
    AdjustWonderAdjacentNaturalWonderProduction wonder;
    Check(district.Initialize(ikkil) && district.Apply(q) && wonder.Initialize(ikkil) && wonder.Apply(q),
        "apply both recorded feature effects");
    const std::array factors{q.wonder_q8, q.river_district_q8, q.river_wonder_q8,
        q.GetBuildingProductionModifier(), q.GetBuildingNonWonderProductionModifier(),
        q.GetCityUnitProductionModifier(), q.GetDistrictProductionModifier(),
        q.GetAdjacentCityRiverBuildingProductionMultiplier(), q.GetAdjacentCityRiverDistrictProductionMultiplier()};
    Check(q.IsEmpty() && factors == std::array{256, 256, 256, 256, 256, 256, 256, 256, 256},
        "archived empty queue and nine scalar multipliers");
    std::vector<int> expected(31, 256);
    expected[27] = 384;
    Check(q.district_feature_multipliers_q8 == expected && q.wonder_feature_multipliers_q8 == expected,
        "all 62 archived feature multipliers");
}

void CheckActivation() {
    Fixture f;
    auto& q = f.queue;
    auto& y = f.yields;
    const std::array types{1};
    AdjustBuildingProduction indexed;
    AdjustCityProductionBuilding flat;
    AdjustAllBuildingProductionModifier category;
    Check(indexed.Initialize({.amount_q8 = 25 * 256, .buildings = types}) && indexed.Apply(q) &&
        flat.Initialize({.amount_q8 = 2 * 256}) && flat.Apply(&y) &&
        category.Initialize({.amount_q8 = 50 * 256}) && category.Apply(q), "install three production effects");
    q.effects.buildings = nullptr; // Prevalidated order with a resolved cost.
    q.entries = {{{ProductionKind::building, 1}}};
    y.effects[1].change = 2;
    const BuildYields rates{[&](auto kind) { return y.CalculateYield(1, kind); }, [&] { y.ClearProjectYields(); }};
    Check(y.GetProductionYield(0) == 512 && y.GetProductionYield() == 1536 &&
        !q.DoTurnActivate({30}, rates) && q.GetCurrentBuildProgress() == 1920 && q.overflow_q8 == 0,
        "category modifies selected yield once, building factor scales queue progress");
    q.effects.buildings = &f.construction;
    Check(indexed.Remove(q) && flat.Remove(&y) && category.Remove(q),
        "remove the three effects");
    q.effects.buildings = nullptr;
    Check(!q.DoTurnActivate({30}, rates) && q.GetCurrentBuildProgress() == 2432,
        "unmodified second activation preserves prior progress");
}

void CheckFeatures() {
    Fixture f;
    auto& q = f.queue;
    AdjustDistrictAdjacentNaturalWonderProduction districts;
    AdjustWonderAdjacentNaturalWonderProduction wonders;
    Check(districts.Initialize({.amount_q8 = 256}) && districts.Apply(q) && districts.Remove(q) &&
        wonders.Initialize({.amount_q8 = 256}) && wonders.Apply(q) && wonders.Remove(q),
        "absent features succeed without indexing");
    const Arguments args{.amount_q8 = 50 * 256, .feature = 1};
    q.SetZoningPlot(0, 503);
    f.world.plots[502].feature = f.world.plots[504].feature = 1;
    Check(districts.Initialize(args) && districts.Apply(q) && q.IsZoningPlotValidAdjacentNaturalWonder(0) == 576 &&
        wonders.Initialize(args) && wonders.Apply(q) && q.wonder_feature_multipliers_q8 == std::vector{256, 384},
        "each qualifying feature contributes on its own plot");
    Check(districts.Remove(q) && wonders.Remove(q) && q.IsZoningPlotValidAdjacentNaturalWonder(0) == 256 &&
        q.wonder_feature_multipliers_q8[1] == 256, "remove both feature effects");
}

void CheckDistricts() {
    Fixture f;
    auto& q = f.queue;
    f.zones[1].requires_population = true;
    f.zones[2].present = false;
    AdjustAllDistrictsProduction all;
    Check(all.Initialize({.amount_q8 = 25 * 256}) && all.Apply(q) &&
        q.district_multipliers_q8 == std::vector{320, 320, 256} && all.Remove(q) &&
        q.district_multipliers_q8 == std::vector{256, 256, 256}, "ordinary district scan skips absent rows");
    Check(all.Initialize({.amount_q8 = 25 * 256, .not_specialty = true}) && all.Apply(q) &&
        q.district_multipliers_q8 == std::vector{320, 256, 256} && all.Remove(q) &&
        q.district_multipliers_q8 == std::vector{320, 192, 256}, "NotSpecialty reverses population test on removal");
    AdjustDistrictProduction single;
    std::array replacements{1, 0, -1};
    f.district_player.build_districts = replacements;
    Check(single.Initialize({.amount_q8 = 25 * 256, .district = 0}) && single.Apply(q) && single.district == 1 &&
        q.district_multipliers_q8 == std::vector{320, 256, 256} && single.Remove(q) && single.district == 0 &&
        q.district_multipliers_q8 == std::vector{256, 256, 256}, "replacement mutates target on each invocation");
    replacements[0] = -1;
    Check(single.Apply(q) && single.district == -1 && single.Remove(q) && q.district_multipliers_q8[0] == 256,
        "unbuildable district becomes a persistent sentinel");
}

void CheckProjects() {
    Fixture f;
    auto& q = f.queue;
    f.projects[1].space_race = true;
    f.projects[2].space_race = true;
    f.projects[2].present = false;
    f.projects[1].create_building = 2;
    q.ChangeBuildingProductionModifier(2, 25);
    AdjustAllProjectsProduction all;
    AdjustSpaceRaceProjectsProduction space;
    AdjustProjectProduction single;
    Check(single.Initialize({}) && single.Apply(q) && single.Remove(q), "no specific project is a no-op");
    Check(all.Initialize({.amount_q8 = 25 * 256}) && all.Apply(q) &&
        q.project_multipliers_q8 == std::vector{320, 320, 256} &&
        space.Initialize({.amount_q8 = 50 * 256}) && space.Apply(q) &&
        q.project_multipliers_q8 == std::vector{320, 448, 256} &&
        single.Initialize({.amount_q8 = -25 * 256, .project = 1}) && single.Apply(q) &&
        q.GetProjectProductionMultiplier(1) == 480, "only present space projects stack with granted building");
    Check(single.Remove(q) && space.Remove(q) && all.Remove(q) &&
        q.project_multipliers_q8 == std::vector{256, 256, 256}, "remove three project effects");
}

void CheckBuildings() {
    Fixture f;
    auto& q = f.queue;
    f.buildings[0].rules.prerequisite_district = f.buildings[2].rules.prerequisite_district = 1;
    const std::array types{0, 1, 3, -1};
    const std::array zones{1, -1, 1};
    AdjustBuildingProduction effect;
    Check(effect.Initialize({.amount_q8 = 25 * 256, .buildings = types, .districts = zones}) &&
        effect.Apply(q) && q.building_multipliers_q8 == std::vector{384, 320, 448, 256},
        "district scans retain duplicates, only explicit building types use replacements");
    f.building_player.build_buildings[0] = 0;
    Check(effect.Remove(q) && q.building_multipliers_q8 == std::vector{192, 256, 320, 256},
        "removal repeats scans with current replacements");
    const std::array<int, 34> many{};
    Check(effect.Initialize({.buildings = many}) && effect.buildings.size() == 32 && effect.districts.empty(),
        "initialization replaces both lists and bounds each at 32");
    AdjustDistrictBuildingProduction modifier;
    Check(modifier.Initialize({}) && modifier.Apply(q) && modifier.Remove(q) &&
        modifier.Initialize({.amount_q8 = 10 * 256, .district = 1}) && modifier.Apply(q) && modifier.Apply(q) &&
        q.GetTotalDistrictBuildingModifier(1) == 306 && modifier.Remove(q) && q.GetTotalDistrictBuildingModifier(1) == 281,
        "district building effect removes one matching record without negating amount");
}

void CheckEras() {
    Fixture f;
    auto& q = f.queue;
    auto& config = f.config;
    f.buildings[0].rules.wonder = f.buildings[1].rules.wonder = f.buildings[2].rules.wonder = true;
    f.buildings[0].civic_era = 0;
    f.buildings[0].tech_era = 1;
    f.buildings[1].civic_era = 2;
    f.buildings[1].tech_era = 3;
    f.buildings[3].tech_era = 2;
    AdjustWonderEraProduction wonders;
    Check(wonders.Initialize({.amount_q8 = 25 * 256, .is_wonder = true, .start_era = 2, .end_era = 1}) &&
        wonders.Apply(q, config) && q.building_multipliers_q8 == std::vector{256, 320, 320, 256} &&
        wonders.Remove(q, config) && q.building_multipliers_q8 == std::vector{256, 256, 256, 256},
        "inclusive chronology range checks both prerequisites, no prerequisite qualifies");
    Check(wonders.Initialize({.amount_q8 = 25 * 256}) && !wonders.is_wonder && wonders.Apply(q, config) &&
        q.building_multipliers_q8 == std::vector{320, 320, 320, 320}, "default range includes ordinary buildings");
    auto& row = f.units[0];
    Check(GetEra(nullptr, config) == -1 && GetEra(&row, config, false) == -1 &&
        GetEra(&row, config) == 4, "without prerequisites the start chronology is returned");
    row.tech_era = 1;
    row.civic_era = 3;
    Check(GetEra(&row, config) == 1, "tech takes a chronology tie");
    row.tech_era = 2;
    Check(GetEra(&row, config, false) == 3, "later civic returns its collection index without a context");
    row.civic_era = -1;
    config.eras[2].chronology = std::numeric_limits<int>::min();
    Check(GetEra(&row, config) == 4, "minimum tech chronology leaves the start fallback");
}

void CheckUnitFilters() {
    Fixture f;
    auto& q = f.queue;
    auto& rows = f.units;
    rows[0].domain_name = rows[1].domain_name = "DOMAIN_LAND";
    rows[2].domain_name = "domain_land";
    rows[3].domain_name = "DOMAIN_SEA";
    AdjustUnitDomainProduction domain;
    AdjustCityCorpsArmyProduction discount;
    const Arguments args{.amount_q8 = 25 * 256, .domain = "DOMAIN_LAND", .unit_domain = "DOMAIN_SEA"};
    Check(domain.Initialize(args) && domain.Apply(q) && discount.Initialize(args) && discount.Apply(q) &&
        q.GetUnitProductionMultiplier(0) == 320 && q.GetUnitProductionMultiplier(1) == 320 &&
        q.GetUnitProductionMultiplier(2) == 256 && q.GetUnitProductionMultiplier(3) == 256 &&
        q.unit_modifiers[3].formation_discount_q8 == 64 && q.unit_modifiers[0].formation_discount_q8 == 0,
        "Domain and UnitDomain use distinct case-sensitive strings");
    Check(domain.Remove(q) && discount.Remove(q) && q.unit_modifiers[3].formation_discount_q8 == 0 &&
        q.GetUnitProductionMultiplier(0) == 256, "domain removals use the same filters");
    rows[0].formation_class = rows[1].formation_class = rows[2].formation_class = 0;
    rows[3].formation_class = 2;
    rows[0].promotion_class = rows[3].promotion_class = "A";
    rows[1].promotion_class = "B";
    rows[0].tech_era = rows[3].tech_era = 1;
    rows[0].civic_era = 0;
    AdjustCityAllMilitaryUnitsProduction military;
    Check(military.Initialize({.amount_q8 = 50 * 256, .start_era = 2, .promotion_class = "A"}) &&
        military.Apply(q, f.config) && q.GetUnitProductionMultiplier(0) == 256 &&
        q.GetUnitProductionMultiplier(1) == 256 && q.GetUnitProductionMultiplier(2) == 384 &&
        q.GetUnitProductionMultiplier(3) == 256 && q.GetUnitProductionMultiplier(4) == 256 &&
        military.Remove(q, f.config) && q.GetUnitProductionMultiplier(2) == 256,
        "military requires a noncivilian class, null promotion bypasses string filter");
    Check(military.Initialize({.amount_q8 = 25 * 256}) && military.Apply(q, f.config) &&
        q.GetUnitProductionMultiplier(0) == 320 && q.GetUnitProductionMultiplier(1) == 320 &&
        military.Remove(q, f.config), "default promotion sentinel allows different classes");
    AdjustUnitTagEraProduction tagged;
    rows[3].tech_era = 2;
    Check(tagged.Initialize({.amount_q8 = 25 * 256, .era = 1, .unit_promotion_class = "A"}) &&
        tagged.Apply(q, f.config) && q.GetUnitProductionMultiplier(0) == 320 &&
        q.GetUnitProductionMultiplier(3) == 256 && tagged.Remove(q, f.config) &&
        q.GetUnitProductionMultiplier(0) == 256, "tagged units require matching computed era");
    Check(tagged.Initialize({.amount_q8 = 25 * 256, .unit_promotion_class = "A"}) &&
        tagged.Apply(q, f.config) && q.GetUnitProductionMultiplier(3) == 320 &&
        q.GetUnitProductionMultiplier(2) == 256, "omitted era still requires a non-null matching class");
}

void CheckUnitTargets() {
    Fixture f;
    auto& q = f.queue;
    AdjustUnitProduction effect;
    const std::array types{0, 1, 2, 3};
    const std::array amounts{25 * 256 + 255, -49 * 256 - 1};
    Check(effect.Initialize({.units = types}) && !effect.Apply(q) && !effect.Remove(q) &&
        !effect.Apply(f.training) && !effect.Remove(f.training), "an empty amounts list fails for either target");
    Check(effect.Initialize({.units = types, .amounts_q8 = amounts}) &&
        effect.amounts == std::vector{25, -50} && effect.Apply(q) &&
        q.GetUnitProductionMultiplier(1) == 192 && q.GetUnitProductionMultiplier(2) == 256 &&
        q.GetUnitProductionMultiplier(3) == 320 && effect.Remove(q) && q.GetUnitProductionMultiplier(1) == 256,
        "city uses replacements and first amount after the end of the amount list");
    Check(effect.Apply(f.training) && f.unit_player.GetUnitProductionMultiplier(1) == 192 &&
        q.GetUnitProductionMultiplier(3) == 320 && effect.Remove(f.training) &&
        f.unit_player.GetUnitProductionMultiplier(3) == 256, "player path affects the shared multiplier");
    UnitTarget both{&q, &f.training};
    UnitTarget invalid{nullptr, &f.training};
    UnitTarget player{std::nullopt, &f.training};
    Check(!effect.Apply(UnitTarget{}) && !effect.Remove(UnitTarget{}) &&
        !effect.Apply(invalid) && !effect.Remove(invalid), "present null city prevents player fallback");
    Check(effect.Apply(both) && q.unit_modifiers[1].production_q8 == -64 &&
        f.unit_player.GetUnitProductionMultiplier(1) == 256 && effect.Remove(both) &&
        effect.Apply(player) && f.unit_player.GetUnitProductionMultiplier(1) == 192 && effect.Remove(player),
        "interface dispatch checks city first");
    effect.AttachModifier(5);
    effect.BeforeUpdate(6);
    effect.AfterUpdate(7);
    effect.DetachModifier(8);
    Check(effect.SupportsRemove() && effect.units == std::vector{0, 1, 2, 3} &&
          effect.amounts == std::vector{25, -50}, "lifecycle calls preserve targeting and amounts");
    Check(effect.Initialize({.amounts_q8 = amounts}) && effect.Apply(q) && effect.Remove(f.training),
        "no unit types is a successful no-op");
}

void CheckTagRepository() {
    TagRepository tags{{"A", "B", "C"}, {"AIR", "LAND", "SEA"},
        {{1, 2}, {5, 0}, {5, 1}, {UINT32_MAX, 1}}, {{0, 1}, {0, 2}, {1, 0}}};
    std::uint32_t index = 30;
    Check(!tags.GetTypeIndex("a", index) && index == 30 && tags.GetTypeIndex("B", index) && index == 1,
        "type names are case sensitive and missing types leave the output untouched");
    Check(tags.GetTypeIndex(5u, index) && index == 0 && !tags.GetTypeIndex(4u, index) && index == 0 &&
        tags.GetTypeIndex(UINT32_MAX, index) && index == 1, "unsigned hashes use the first match");
    Check(!tags.GetTagIndex("air", index) && index == 1 && tags.GetTagIndex("SEA", index) && index == 2 &&
        tags.GetTagLookupId("AIR", index) && index == 0 && !tags.GetTagLookupId("ROAD", index) && !index,
        "tag lookup uses the sorted tag position");
    const auto range = tags.GetTypeTagRange(0);
    Check(range.size() == 2 && range[0].second == 1 && range[1].second == 2 &&
        tags.GetTypeTagRange(2).empty(), "range includes the whole group and stops at the next type");
    Check(tags.HasTag(5u, 2u) && !tags.HasTag(5u, 0u) && !tags.HasTag(1u, 1u) &&
        tags.HasTag(5u, "LAND") && !tags.HasTag(7u, "LAND") &&
        tags.HasTag(UINT32_MAX, std::string{"AIR"}) && !tags.HasTag(5u, std::string{"road"}),
        "hash overloads resolve names, missing tags and empty ranges");
    Check(tags.HasTag("A", 2u) && !tags.HasTag("A", 0u) && !tags.HasTag("D", 1u) &&
        tags.HasTag("B", "AIR") && !tags.HasTag("B", "LAND") &&
        tags.HasTag("A", std::string{"SEA"}) && !tags.HasTag("A", std::string{}),
        "name overloads search only the named type");
}

void CheckExtraUnitCopy() {
    Fixture f;
    auto& q = f.queue;
    auto& player = f.unit_player;
    player.ChangeExtraUnitCopy(0, std::numeric_limits<int>::max());
    player.ChangeExtraUnitCopy(0, 1);
    Check(q.GetExtraUnitCopy(0) == std::numeric_limits<int>::min(), "player copies wrap");
    player.ChangeExtraUnitCopy(0, std::numeric_limits<int>::min());
    AdjustExtraUnitCopy copy;
    Check(copy.Initialize({}) && copy.unit == -1 && copy.amount == 0 && copy.Apply(q) && copy.Remove(q),
        "missing UnitType is ignored by the bounded city mutation");
    Check(copy.Initialize({.amount_q8 = 511, .unit = 0}) && copy.amount == 1, "copy count uses whole Q8");
    copy.AttachModifier(9);
    copy.BeforeUpdate(9);
    copy.AfterUpdate(9);
    copy.DetachModifier(9);
    Check(copy.SupportsRemove() && copy.Apply(q) && copy.Apply(f.training) &&
        q.GetExtraUnitCopy(0) == 2 && !q.GetExtraUnitCopy(1) && player.GetExtraUnitCopy(0) == 1 &&
        copy.Remove(q) && copy.Remove(f.training) && !q.GetExtraUnitCopy(0),
        "city and player stack on the original type despite the replacement map");
    const UnitTarget both{&q, &f.training}, invalid{nullptr, &f.training}, owner{{}, &f.training};
    Check(!copy.Apply(UnitTarget{}) && !copy.Remove(UnitTarget{}) && !copy.Apply(invalid) && !copy.Remove(invalid) &&
        copy.Apply(both) && !player.GetExtraUnitCopy(0) && copy.Remove(both) &&
        copy.Apply(owner) && player.GetExtraUnitCopy(0) == 1 && copy.Remove(owner), "dispatch and null city");
    Check(copy.Initialize({.amount_q8 = -1, .unit = 1}) && copy.Apply(q) && q.GetExtraUnitCopy(1) == -1 &&
        copy.Remove(q) && !q.GetExtraUnitCopy(1), "negative fractional copies use arithmetic shift");
}

void CheckExtraUnitCopyTag() {
    Fixture f;
    auto& q = f.queue;
    auto& p = f.unit_player;
    // Intentionally mismatch the last two hashes and names to distinguish both native lookups.
    TagRepository tags{{"UNIT_HORSEMAN", "UNIT_OTHER"}, {"CLASS_LIGHT_CAVALRY"},
        {{10, 1}, {1462612590, 0}}, {{0, 0}}};
    f.training.tags = &tags;
    f.units[0].type = f.units[1].type = "UNIT_HORSEMAN";
    f.units[2].type = "UNIT_OTHER";
    f.units[0].hash = f.units[2].hash = 1462612590;
    f.units[1].hash = 10;
    q.ChangeExtraUnitCopyTag("CLASS_LIGHT_CAVALRY", 2);
    p.ChangeExtraUnitCopyTag("CLASS_LIGHT_CAVALRY", -2, f.units, tags);
    Check(!q.GetExtraUnitCopy(0) && q.GetExtraUnitCopy(1) == 2 && q.GetExtraUnitCopy(2) == -2,
        "city uses type names and player uses type hashes");
    AdjustExtraUnitCopyTag copy;
    Check(copy.Initialize({}) && copy.tag.empty() && !copy.amount && copy.Apply(q) && copy.Remove(f.training),
        "default empty tag");
    Check(copy.Initialize({.amount_q8 = 256, .tag = "CLASS_LIGHT_CAVALRY"}), "light cavalry argument");
    copy.AttachModifier(4);
    copy.BeforeUpdate(4);
    copy.AfterUpdate(4);
    copy.DetachModifier(4);
    Check(copy.SupportsRemove() && copy.Apply(q) && copy.Apply(f.training) && q.GetExtraUnitCopy(0) == 2 &&
        q.GetExtraUnitCopy(1) == 3 && q.GetExtraUnitCopy(2) == -1 && !q.GetExtraUnitCopy(3) &&
        copy.Remove(f.training) && copy.Remove(q) && !q.GetExtraUnitCopy(0), "all matching definitions change");
    const UnitTarget both{&q, &f.training}, invalid{nullptr, &f.training}, owner{{}, &f.training};
    Check(!copy.Apply(UnitTarget{}) && !copy.Remove(UnitTarget{}) && !copy.Apply(invalid) && !copy.Remove(invalid) &&
        copy.Apply(both) && q.GetExtraUnitCopy(1) == 3 && copy.Remove(both) &&
        copy.Apply(owner) && q.GetExtraUnitCopy(2) == -1 && copy.Remove(owner), "tag dispatch and null city");
    tags.type_tags.clear();
    Check(copy.Remove(q) && q.GetExtraUnitCopy(1) == 2, "removal searches the current tag repository");
}

struct BuildingFixture : test::ConstructionFixture {
    wonders::Construction sites{world, city};
    BuildingStats stats{};
    BuildingWork work{};
    std::vector<BuildingCompletion> completions{};
    std::vector<BuildingDefinition> rows;
    BuildingProduction production;
    std::vector<int> created{};
    const int center = map.GetPlotIndex(city.identity.location);

    explicit BuildingFixture(std::initializer_list<int> costs) : rows(costs.size()), production{rows} {
        city.buildings.entries.resize(rows.size());
        queue.construction_plots.assign(rows.size(), -1);
        queue.buildings_q8.resize(rows.size());
        stats.counts.resize(rows.size());
        production.city = &city;
        production.game = &cities;
        queue.effects.buildings = &production;
        work.game_constructed = [&](int building, int, bool) { created.push_back(building); };
        completions.reserve(rows.size());
        for (int cost : costs) {
            auto& row = rows.at(completions.size());
            row.rules.cost = 200 - cost;
            completions.push_back({.buildings = city.buildings, .game_era = 4, .stats = &stats,
                .definition_cost = cost, .work = &work});
            row.completion = &completions.back();
        }
    }
};

void CheckCompletionYields() {
    BuildingFixture f{50};
    CompletionYields rates{{0, 0}, {0, 0}};
    auto& completion = f.completions[0];
    completion.completion_yields = &rates;
    f.sites.yield_percent = {1, 2};
    GrantCityYieldBuildingCreated building;
    Check(building.Initialize({.yield = 1, .building_production_percent_q8 = 20 * 256 + 255}) &&
        building.Apply(rates, f.sites) && completion.GetYieldPerBuildingComplete(1) == 20 &&
        f.sites.GetYieldPerWonderComplete(1) == 22 && building.Remove(rates, f.sites) &&
        f.sites.GetYieldPerWonderComplete(1) == 2 && !completion.GetYieldPerBuildingComplete(1),
        "building bonus includes wonders by default");
    Check(building.Initialize({.include_wonder = false, .yield = 1, .building_production_percent_q8 = 10 * 256}) &&
        building.Apply(rates, f.sites) && f.sites.GetYieldPerWonderComplete(1) == 2, "exclude wonder branch");
    std::vector<int> amounts;
    completion.grant_yield = [&](int yield, int amount) {
        Check(yield == 1, "building completion yield index");
        amounts.push_back(amount);
    };
    Check(f.queue.CreateBuilding(0, f.center, 100, false, false) && amounts == std::vector{1280} &&
        building.Remove(rates, f.sites) && !rates.buildings[1], "live building grant reads the city rate");
    rates.ChangeYieldPerBuildingComplete(-1, -3);
    rates.ChangeYieldPerUnitComplete(2, 4);
    Fixture units;
    units.training.completion_yields = &rates;
    Check(completion.GetYieldPerBuildingComplete(2) == -3 && units.training.GetYieldPerUnitComplete(-1) == 4,
        "invalid indices share a distinct fallback per category");
    GrantCityYieldUnitCreated unit;
    Check(unit.Initialize({.unit_production_percent_q8 = -1}) && unit.Apply(rates) &&
        units.training.GetYieldPerUnitComplete(0) == -1 && unit.Remove(rates) && !rates.units[0],
        "unit percent is signed Q8 and the default yield is zero");
}

void CheckFreeBuildings() {
    for (const bool salvage : {false, true}) {
        BuildingFixture f{30, 40, 50};
        auto& q = f.queue;
        PlayerBuildingProduction player;
        player.build_buildings = {1, 1, 2};
        f.production.player = &player;
        const std::array required{2};
        f.rows[1].prerequisites = required;
        f.rows[1].technology = 8;
        f.rows[1].civic = 9;
        int tech = 0, civic = 0;
        f.production.has_tech = [&](int) { ++tech; return false; };
        f.production.has_civic = [&](int) { ++civic; return false; };
        q.entries = {{{ProductionKind::building, 1}}};
        q.buildings_q8[1] = 555;
        q.overflow_q8 = 31;
        GrantFreeBuilding ordinary;
        GrantFreeBuildingIgnore ignore;
        Check(ordinary.Initialize({.building = 0, .ignore_prereqs = false}) && !ordinary.Apply(q) &&
            !q.IsEmpty() && tech == 1 && civic == 1 && f.created.empty(), "explicit prerequisite checks");
        tech = civic = 0;
        if (salvage) {
            Check(ignore.Initialize({.building = 0}) && !ignore.Apply(q) && !ignore.Remove(q) &&
                !ignore.SupportsRemove() && !tech && !civic, "ignore skips both research checks");
        } else {
            Check(ordinary.Initialize({.building = 0}) && !ordinary.Apply(q) && !ordinary.Remove(q) &&
                !ordinary.SupportsRemove() && tech == 1 && !civic, "ordinary grant still checks technology");
        }
        Check(f.created == std::vector{1} && f.city.buildings.GetBuildingLocation(1) == f.center &&
            q.IsEmpty() && !q.buildings_q8[1] && q.overflow_q8 == (salvage ? 586 : 31),
            "named grants replace, complete and optionally salvage progress before returning false");
    }
}

void CheckCheapestBuilding() {
    using Grant = GrantFreeCheapestBuilding;
    using initialization::MakeHash;
    Grant effect;
    Check(Grant::MatchesCivic(UINT32_MAX, UINT32_MAX) && !Grant::MatchesCivic(0, 1) &&
        Grant::MatchesTech(2, 2) && !Grant::MatchesTech(1, 2), "prerequisite predicates use hash equality");
    BuildingFixture f{1, 2, 3, 4, 5, 6, 7, 70, 30, 30, 20, 10};
    auto& q = f.queue;
    auto& rows = f.rows;
    f.city.buildings.entries[0] = {.location = 42, .pillaged = true};
    rows[1].max_world = 3;
    rows[2].max_player = 2;
    rows[3].rules.wonder = true;
    f.production.wonders = &f.sites;
    f.world.definitions[3] = {};
    rows[4].prerequisite_civic_name = "ABSENT";
    rows[5].prerequisite_tech_name = "ABSENT";
    rows[6].civic = 0;
    rows[7].technology = 2;
    rows[8].prerequisite_civic_name = "C";
    rows[8].prerequisite_tech_name = "T";
    rows[9].prerequisite_tech_name = "T";
    const std::array required{8};
    rows[10].prerequisites = required;
    rows[11].internal = true;
    const std::array civics{1u, MakeHash("C"), MakeHash("C")};
    const std::array techs{MakeHash("T"), 0u, MakeHash("T")};
    f.production.civic_hashes = civics;
    f.production.tech_hashes = techs;
    std::vector<int> checks;
    f.production.has_civic = [&](int index) { checks.push_back(10 + index); return index == 1; };
    f.production.has_tech = [&](int index) { checks.push_back(20 + index); return index == 0; };
    std::vector<int> visits;
    f.production.requirements = [&](int i, bool queued) {
        Check(!queued && f.created.empty(), "all candidates selected before creation");
        visits.push_back(i);
        return true;
    };
    Check(effect.Initialize({.amount_q8 = -1}) && !effect.Apply(q) && visits.empty(), "nonpositive count");
    Check(effect.Initialize({.amount_q8 = 3 * 256 + 255}) && effect.amount == 3 && !effect.Apply(q) &&
        !effect.SupportsRemove() && !effect.Remove(q), "cheapest grant is permanent and returns false");
    Check(f.created == std::vector{8, 9} && f.city.buildings.GetBuildingLocation(8) == f.center &&
        f.city.buildings.GetEraCreated(9) == 4 && f.stats.GetNumBuildingsBuilt(8) == 1 &&
        !f.city.buildings.HasBuilding(10) && f.city.buildings.IsPillaged(0),
        "first equal raw cost wins, no repair, no newly unlocked building in the same batch");
    Check(visits == std::vector{1,2,3,4,5,6,7,8,9,10, 1,2,3,4,5,6,7,9,10, 1,2,3,4,5,6,7,10} &&
        checks == std::vector{10,10,22,22,11,20,20, 10,10,22,22,20, 10,10,22,22},
        "each pass rechecks eligibility, first matching civic then technology, even on exhausted selection");
    Check(!f.gameplay.calls && !f.map_rng.calls, "building choice does not draw RNG");

    BuildingFixture live{10};
    live.culture.definitions = {{.cost = 10, .hash = MakeHash("C")}};
    live.culture.nodes = {{0}};
    live.techs.definitions = {{10}};
    live.techs.nodes = {{0}};
    auto& owner = live.grants.State(0);
    owner.culture = civics::PlayerCulture{live.culture};
    owner.techs.Reset(live.techs);
    live.rows[0].prerequisite_civic_name = "C";
    live.rows[0].prerequisite_tech_name = "T";
    live.production.tech_hashes = techs;
    Check(effect.Initialize({.amount_q8 = 256}) && !effect.Apply(live.queue) && live.created.empty(),
        "unlearned civic blocks the grant");
    owner.culture.SetCivic(live.culture, 0, true);
    Check(!effect.Apply(live.queue) && live.created.empty(), "technology still missing");
    owner.techs.SetTech(live.techs, 0, true);
    Check(!effect.Apply(live.queue) && live.created == std::vector{0}, "current owner's acquired research");

    BuildingFixture negative{-3, 8, 15};
    Check(effect.Initialize({.amount_q8 = 256}) && !effect.Apply(negative.queue) &&
        negative.created == std::vector{1}, "a negative best cost still acts as an unset sentinel");
    BuildingFixture failure{1, 2, 3};
    const std::array sites{failure.center + 1};
    failure.rows[0].rules.prerequisite_district = 2;
    failure.work.district_plots = sites;
    failure.queue.entries = {{{ProductionKind::building, 1}}};
    failure.queue.buildings_q8[1] = 333;
    Check(effect.Initialize({.amount_q8 = 512}) && !effect.Apply(failure.queue) &&
        failure.created == std::vector{1} && failure.queue.IsEmpty() && !failure.queue.overflow_q8,
        "explicit center placement can fail without a retry, later selections continue without salvage");
}

void CheckQueueLifecycle() {
    test::ConstructionFixture f;
    auto& q = f.queue;
    q.entries = {{{ProductionKind::unit, 1}}};
    int callbacks = 0;
    q.effects.report = [&](auto) { ++callbacks; };
    q.effects.release_reservation = [&](const auto&) { ++callbacks; };
    q.Initialize(f.city, PurchaseYield::gold, {2, 3, 4, 1, 2});
    Check(&q.GetCity() == &f.city && &q.EditCity() == &f.city && q.IsEmpty() &&
        q.production_yield == PurchaseYield::gold && !callbacks, "parent and yield installed before silent reset");
    q.entries = {{{ProductionKind::unit, 0}}};
    q.units_q8[0] = q.buildings_q8[1] = q.districts_q8[0] = q.projects_q8[0] = 7;
    q.construction_plots[0] = q.zoning_plots[0] = 5;
    q.unit_modifiers[0] = {12, 13, 14};
    q.building_multipliers_q8[0] = q.district_multipliers_q8[0] = q.project_multipliers_q8[0] = 0;
    q.district_feature_multipliers_q8[0] = q.wonder_feature_multipliers_q8[0] = 512;
    q.valid_wonder_features[0] = true;
    q.SetModifierValidFeatureDistricts(1, 0);
    q.AddDistrictBuildingModifier(0, 12);
    q.previous_type_hash = 8;
    q.pending_front = q.ignore_strategic_resources = true;
    q.overflow_q8 = q.salvage_q8 = q.strategic_resource_modifier_q8 = 22;
    q.wonder_q8 = q.river_wonder_q8 = q.river_district_q8 = q.building_q8 = q.non_wonder_q8 = 15;
    q.city_unit_q8 = q.district_q8 = q.adjacent_city_river_district_q8 = q.adjacent_city_river_building_q8 = 25;
    q.DoFoundCity();
    Check(q.GetSize() == 1 && q.units_q8[0] == 7 && q.overflow_q8 == 22 && !callbacks, "empty founding hook");
    q.Reset({3, 1, 2, 2, 3});
    Check(q.IsEmpty() && !callbacks && q.effects.report && q.production_yield == PurchaseYield::gold &&
        &q.EditCity() == &f.city && !q.previous_type_hash && !q.pending_front && !q.ignore_strategic_resources &&
        !q.overflow_q8 && !q.salvage_q8 && !q.strategic_resource_modifier_q8 &&
        q.district_building_modifiers.empty(), "reset keeps bindings and clears flags, bonuses and carry");
    Check(q.units_q8 == std::vector{0} && q.buildings_q8 == std::vector{0, 0, 0} &&
        q.districts_q8 == std::vector{0, 0} && q.projects_q8 == std::vector{0, 0} &&
        q.construction_plots == std::vector<std::int16_t>{-1, -1, -1} &&
        q.zoning_plots == std::vector<std::int16_t>{-1, -1}, "resize and discard progress and sites");
    Check(q.unit_modifiers.size() == 1 && q.GetUnitProductionMultiplier(0) == 256 &&
        !q.GetExtraUnitCopy(0) && !q.GetCorpsArmiesProductionDiscount(0) &&
        q.building_multipliers_q8 == std::vector{256, 256, 256} &&
        q.district_multipliers_q8 == std::vector{256, 256} && q.project_multipliers_q8 == std::vector{256, 256} &&
        q.district_feature_multipliers_q8 == std::vector{256, 256, 256} &&
        q.wonder_feature_multipliers_q8 == std::vector{256, 256, 256} && q.valid_district_features.empty() &&
        q.valid_wonder_features == std::vector<bool>(3), "reset all indexed factors and feature exceptions");
    for (auto value : {q.wonder_q8, q.river_wonder_q8, q.river_district_q8, q.building_q8, q.non_wonder_q8,
            q.city_unit_q8, q.district_q8, q.adjacent_city_river_district_q8, q.adjacent_city_river_building_q8})
        Check(value == 256, "reset scalar factors");

    f.cities.BindPlotYields(f.yields);
    f.cities.capital_buildings = {false, false};
    f.grants.types.resize(4);
    f.game.player_lifecycle.definitions.projects = 7;
    auto& city = *f.cities.Create(0, {});
    Check(&city.queue.GetCity() == &city && &city.turn.queue == &city.queue &&
        city.queue.production_yield == PurchaseYield::production && city.queue.units_q8.size() == 4 &&
        city.queue.construction_plots.size() == 2 && city.queue.zoning_plots.size() == 4 &&
        city.queue.projects_q8.size() == 7 && city.queue.valid_wonder_features.size() == 3,
        "city creation sizes the live turn queue from the loaded catalogs");
}

void CheckOrderCopy() {
    CityBuildQueue q;
    BuildQueueNode node;
    Check(node.GetOrderType() == static_cast<ProductionKind>(-1) && node.GetUnitType() == -1 &&
        node.GetBuildingType() == -1 && node.GetDistrictType() == -1 && node.GetProjectType() == -1 &&
        node.GetMilitaryFormationType() == -1 && !node.modifiers && node.GetLocation() == -1, "empty node");
    BuildRequest request;
    Map map{44, 26, true, false};
    Check(CityBuildOperation{}.MakeUnit(3, 2, request), "unit request");
    auto& block = *request.parameters;
    block.SetBuildingType(4);
    block.SetDistrictType(5);
    block.SetProjectType(6);
    block.SetModifiers(0xa0000001);
    block.SetLocation({19, 11}, map);
    request.flags = 12;
    q.CopyFromOperationNode(node, request);
    Check(node.GetOrderType() == ProductionKind::unit && node.GetUnitType() == 3 && node.GetBuildingType() == 4 &&
        node.GetDistrictType() == 5 && node.GetProjectType() == 6 && node.GetMilitaryFormationType() == 2 &&
        node.GetLocation() == 503 && node.raw_location == PlotCoord{19, 11} && node.modifiers == 0xa0000001,
        "copy subtype, active and inactive slots, formation, modifiers and coordinates");
    q.entries = {{{ProductionKind::building, 1}}};
    q.effects.new_front[0] = [] { return true; };
    q.effects.report = [&](QueueChange change) {
        if (change == QueueChange::cleared) block.SetUnitType(7);
    };
    request.mode = BuildInsertMode::replace_all;
    Check(q.AddOrder(request), "replace through operation dispatch");
    block.SetUnitType(8);
    Check(node.GetUnitType() == 3 && q.Front()->GetUnitType() == 7 && q.Front()->GetBuildingType() == 4 &&
        q.GetCurrentProductionBuilding() == -1, "copy occurs after clear and before later parameter mutation");
}

void CheckQueueCallbacks() {
    Fixture f;
    auto& q = f.queue;
    const auto& plot = *f.map.GetPlot(503);
    int result = 257;
    q.ApplyZoningFeatureMultiplier(plot, result);
    f.world.plots.at(503).feature = 1;
    for (int factor : {255, 256, 384, 384}) {
        q.district_feature_multipliers_q8[1] = factor;
        q.ApplyZoningFeatureMultiplier(plot, result);
    }
    Check(result == 577, "missing and neutral features skipped, duplicate bonuses truncate per step");
    plot_yield::DistrictState a{0, true, true}, b{0, true, true};
    DistrictWork old{a, 503}, next{b, 504};
    Check(!q.MatchesDistrictRepair(0, &old, old) && !q.MatchesDistrictRepair(1, &old, next) &&
        q.MatchesDistrictRepair(0, &old, next), "repair predicate excludes same pointer and wrong type");
    b.pillaged = false;
    Check(!q.MatchesDistrictRepair(0, &old, next), "repair requires pillaged candidate");

    BuildingFixture g{1, 2, 3};
    auto& buildings = g.queue;
    buildings.buildings_q8 = {100, 200, 300};
    buildings.construction_plots = {10, -1, 12};
    buildings.entries = {{{ProductionKind::building, 2}}, {{ProductionKind::unit, 0}},
                         {{ProductionKind::building, 0}}, {{ProductionKind::building, 2}}};
    std::vector<int> removed;
    g.work.remove = [&](int type, int plot) {
        Check(plot == type + 10, "saved building site");
        removed.push_back(type);
    };
    buildings.RemoveAllIncompleteBuildings();
    Check(removed == std::vector{0, 2} && buildings.buildings_q8 == std::vector{0, 0, 0} &&
        buildings.construction_plots == std::vector<std::int16_t>{-1, -1, -1} &&
        buildings.GetSize() == 1 && buildings.Front()->GetOrderType() == ProductionKind::unit &&
        buildings.pending_front, "all definitions in collection order, including work without a plot");
}

void CheckQueueRelease() {
    CityBuildQueue unbound;
    unbound.overflow_q8 = 10;
    found_city::ReleaseBuildQueue(unbound);
    Check(unbound.overflow_q8 == 10, "unbound destructor skips gameplay cleanup");

    BuildingFixture f{10};
    auto& q = f.queue;
    std::vector<int> trace;
    f.work.remove = [&](int type, int plot) {
        Check(type == 0 && plot == 12, "release clears saved site");
        trace.push_back(1);
    };
    q.effects.release_reservation = [&](const auto&) { trace.push_back(2); };
    q.effects.report = [&](QueueChange change) {
        Check(change == QueueChange::cleared && q.overflow_q8 == 23, "clear precedes reset");
        trace.push_back(3);
    };
    q.units_q8 = {0};
    q.entries = {{{ProductionKind::unit, 0}}, {{ProductionKind::building, 0}}};
    q.construction_plots[0] = 12;
    q.overflow_q8 = 23;
    found_city::ReleaseBuildQueue(q);
    Check(trace == std::vector{1, 2, 3} && q.IsEmpty() && !q.overflow_q8 &&
        q.construction_plots[0] == -1 && q.units_q8.size() == 1, "release removes sites before active order");
    q.construction_plots[0] = 12;
    auto& cities = f.cities.players.at(0);
    cities.Remove(f.city.key.id);
    Check(cities.cities.empty() && trace == std::vector{1, 2, 3, 1}, "city slot erasure releases active sites");
}

void CheckDistrictEffects() {
    Fixture f;
    auto& player = f.district_player;
    AdjustCityExtraDistricts extra;
    Check(extra.Initialize({.amount_q8 = 511}) && extra.Apply(f.districts) &&
        f.districts.GetNumAllowedDistricts(f.city, 3) == 2 && extra.Remove(f.districts) &&
        f.districts.GetNumAllowedDistricts(f.city, 3) == 1, "capacity uses the whole amount");
    AdjustValidFeaturesDistricts features;
    Check(features.Initialize({.district = 2, .feature = 0}) && features.Apply(f.queue) &&
        features.Apply(f.queue) && f.queue.GetValidFeatureForDistrict(2, 0) &&
        !f.queue.GetValidFeatureForDistrict(1, 0) && features.Remove(f.queue) &&
        !f.queue.GetValidFeatureForDistrict(2, 0), "duplicate district feature overrides erased together");
    AdjustDistrictPrereq prereq;
    f.zones[1].technology = 1;
    f.zones[1].civic = 2;
    test::ConstructionFixture live;
    auto& owner = live.game.players[0];
    live.game.grants = &live.grants;
    owner.game = &live.game;
    owner.id = 0;
    owner.districts = &player;
    player.owner = &owner;
    live.techs.nodes = {{1}, {7}, {9}};
    live.culture.nodes = {{2}, {8}};
    auto& grants = live.grants.State(0);
    grants.techs.acquired.resize(10);
    grants.techs.acquired[7] = true;
    grants.techs.acquired[9] = true;
    grants.culture.acquired.resize(9);
    grants.culture.acquired[8] = true;
    Check(!player.HaveTechAndCivicToZone(1) && prereq.Initialize({.district = 1, .tech = 7}) &&
        prereq.Apply(player) && player.HaveTechToZone(1) && player.unlock_civics.empty(),
        "alternate technology alone leaves civic unchanged");
    Check(prereq.Initialize({.district = 1, .civic = 8, .tech = 9}) && prereq.Apply(player) &&
        !prereq.SupportsRemove() && !prereq.Remove(player) && player.HaveTechAndCivicToZone(1) &&
        player.unlock_techs.size() == 2, "permanent independent prerequisite overrides");

    PlayerDistrictCreateYield award;
    Check(!award.Initialize({.amount_q8 = 255, .yield = 0}) && !award.Initialize({.amount_q8 = 256}) &&
        award.yield == -1 && award.Initialize({.amount_q8 = -1, .yield = 0}) && award.amount == -1,
        "missing yield or zero whole amount fails, negative amount and missing district accepted");
    Check(award.Initialize({.amount_q8 = 100 * 256, .district = 1, .yield = 2, .improvement = 3,
        .yield_based_on_appeal = true, .must_replace_improvement = true}) && !award.Apply(player),
        "district yield registration returns false");
    std::vector<int> payouts;
    player.grant_yield = [&](int yield, int amount) {
        Check(yield == 2, "gold award");
        payouts.push_back(amount);
    };
    const auto& p = *f.map.GetPlot(502);
    f.world.plots[502].owner = 0;
    f.world.plots[502].appeal = 4;
    player.AwardDistrictCreateYield(1, 4, p, f.world);
    player.AwardDistrictCreateYield(1, 3, p, f.world);
    Check(!award.Remove(player) && player.creation_yields.empty() && payouts == std::vector{400 * 256},
        "appeal award requires the selected improvement, removal returns false");

    city_transfer::World world{live.cities};
    city_transfer::Player city_owner{world, 0};
    city_transfer::Roster roster{city_owner};
    live.grants.types.resize(2);
    live.grants.types[0].hash = 0x100;
    live.grants.types[1].hash = 0x200;
    roster.grants.build_units = {1, -1};
    PlayerDistrictCreateUnit grant;
    Check(grant.Initialize({.district = 1, .unit = 0}) && !grant.Apply(player) && grant.unit == 1 &&
        player.GetDistrictCreationUnit(1) == 1 && player.creation_units[0].unit == 0x200,
        "live player replacement stored as a definition hash despite false return");
    Check(!grant.Apply(player) && grant.unit == -1 && player.creation_units.size() == 1 &&
        !grant.Remove(player) && player.creation_units.empty() && !live.gameplay.calls && !live.map_rng.calls,
        "reapply uses the replacement, missing result still permits removal by district");
}

void CheckUnitEffects() {
    Fixture f;
    auto& player = f.unit_player;
    auto& q = f.queue;
    PlayerUnitBuildDisabled disable;
    Check(disable.Initialize({}) && disable.Apply(player) && disable.Remove(player) && q.CanTrain(1, 0, false),
        "missing unit is a successful no-op");
    Check(disable.Initialize({.unit = 1}) && disable.Apply(player) && disable.Apply(player) &&
        !q.CanTrain(1, 0, false) && disable.Remove(player) && q.CanTrain(1, 0, false),
        "unit ban writes a boolean, so a single removal restores training");
    AdjustPlayerBuffUnitProductionYield buff;
    player.entries[1].cost = 100;
    Check(buff.Initialize({.amount_q8 = 50 * 256 + 255, .yield = 1}) && buff.SupportsRemove() &&
        buff.Apply(player) && q.GetUnitProductionCost(1, 0) == 50 && buff.Remove(player) &&
        player.GetFavoredProductionYield() == PurchaseYield::none && q.GetUnitProductionCost(1, 0) == 100,
        "favored production affects live price");
    Check(buff.Initialize({.amount_q8 = 10 * 256}) && buff.Apply(player) &&
        player.GetFavoredProductionYield() == PurchaseYield::none && buff.Remove(player) &&
        player.GetFavoredProductionYieldModifier() == -1, "missing yield and separately rounded signed changes");

    production_commands::Player commands{1, 2, 3};
    AdjustPlayerUnitProjectPercent project;
    AdjustPlayerUnitWonderPercent wonder;
    Check(project.Initialize({.amount_q8 = 2 * 256 + 1}) && project.Apply(commands) &&
        wonder.Initialize({.amount_q8 = 15 * 256}) && wonder.Apply(commands) &&
        commands.GetUnitModifiedProjectPercent() == 4 && commands.GetUnitModifiedWonderPercent() == 18 &&
        commands.GetUnitModifiedDistrictPercent() == 1, "independent charge modifiers");
    Check(project.Remove(commands) && wonder.Remove(commands) && commands.GetUnitModifiedProjectPercent() == 2 &&
        commands.GetUnitModifiedWonderPercent() == 3, "remove the whole charge bonuses");
}

void CheckProductionBan() {
    BuildingFixture f{10, 20};
    auto& q = f.queue;
    auto& manager = f.cities.players.at(0);
    manager.owner = &f.game.players[0];
    std::array<ZoningDefinition, 2> definitions{};
    PlayerDistrictProduction districts{definitions, {10, 12}};
    manager.owner->districts = &districts;
    city_transfer::World world{f.cities};
    f.cities.transfers = &world;
    f.city.districts.Initialize(f.city, f.cities);
    auto& rules = world.city_rules.at(0);
    PlayerBuildingProduction buildings;
    std::array queues{&q};
    buildings.cities = queues;
    buildings.build_buildings = {0, 1};
    f.production.player = rules.buildings = &buildings;
    AdjustPlayerBanCityProduction ban;
    Check(ban.Initialize({}) && ban.Apply(rules, manager) && ban.Remove(rules, manager),
        "no production target succeeds");
    q.entries = {{{ProductionKind::building, 0}}, {{ProductionKind::building, 0}}};
    q.buildings_q8[0] = 10;
    Check(ban.Initialize({.district = 1, .project = 0, .building = 0, .ban_district_buildings = true}) &&
        ban.Apply(rules, manager) && q.IsEmpty() && !q.buildings_q8[0] && !q.CanConstruct(0, -1) &&
        !buildings.IsDistrictBuildingBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban.Remove(rules, manager) && q.CanConstruct(0, -1), "building wins over district and project");
    Check(ban.Initialize({.district = 1, .project = 0, .ban_district_buildings = true}) &&
        ban.Apply(rules, manager) && buildings.IsDistrictBuildingBanned(1) &&
        !districts.IsCityProductionBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban.Remove(rules, manager) && !buildings.IsDistrictBuildingBanned(1), "district buildings only");
    Check(ban.Initialize({.district = 1, .project = 0}) && ban.Apply(rules, manager) &&
        districts.IsCityProductionBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban.Remove(rules, manager) && !districts.IsCityProductionBanned(1), "district takes precedence");
    std::array<ProjectDefinition, 1> projects{};
    ProjectStats stats{{0}};
    ProjectProduction work{projects, stats};
    q.effects.projects = &work;
    q.projects_q8 = {77};
    q.entries = {{{ProductionKind::project, 0}}};
    Check(ban.Initialize({.project = 0}) && ban.Apply(rules, manager) && q.IsEmpty() && !q.projects_q8[0] &&
        !q.CanAdvance(0) && ban.Remove(rules, manager) && q.CanAdvance(0),
        "project ban removes active work and keeps new work out until removal");
}

void CheckProductionGrant() {
    GrantProductionInCity grant;
    BuildingFixture f{10};
    auto& q = f.queue;
    int idle = 0;
    q.effects.choose_production = [&] { ++idle; };
    auto& rules = f.rows[0].rules;
    rules.cost = 5;
    Check(grant.Initialize({.amount_q8 = 3 * 256 + 255}) && grant.Apply(q, rules) &&
        q.overflow_q8 == 256 && idle == 1, "idle grant banks one base production by default");
    q.entries = {{{ProductionKind::building, 0}}};
    q.construction_plots[0] = f.center;
    Check(grant.Apply(q, rules) && q.GetCurrentBuildProgress() == 4 * 256 && !q.overflow_q8,
        "whole production with the previous carry");
    q.buildings_q8[0] += 128;
    Check(grant.Apply(q, rules) && q.IsEmpty() && q.overflow_q8 == 128 && f.city.buildings.HasBuilding(0) &&
        !grant.SupportsRemove() && !grant.Remove(q) && q.overflow_q8 == 128,
        "one unit of base caps overflow after actual construction");
    q.overflow_q8 = 0;
    Check(grant.Initialize({.amount_q8 = 215 * 256, .keep_overflow = false}) &&
        grant.Apply(q, rules) && !q.overflow_q8 && !f.gameplay.calls && !f.map_rng.calls,
        "zero base for the archived Medieval grant leaves an idle queue empty");
    q.effects.buildings = nullptr;
    q.entries = {{{ProductionKind::building, 0}}};
    Check(grant.Apply(q, rules) && q.IsEmpty() && !q.overflow_q8, "active grant still completes without carry");
}

} // namespace

int main() {
    try {
        CheckQueue();
        CheckQueueLifecycle();
        CheckOrderCopy();
        CheckQueueCallbacks();
        CheckQueueRelease();
        CheckDistrictEffects();
        CheckUnitEffects();
        CheckProductionBan();
        CheckProductionGrant();
        CheckFactors();
        CheckCityYields();
        CheckPlotEffects();
        CheckRecordedGranaryFactors();
        CheckActivation();
        CheckFeatures();
        CheckDistricts();
        CheckProjects();
        CheckBuildings();
        CheckEras();
        CheckUnitFilters();
        CheckUnitTargets();
        CheckTagRepository();
        CheckExtraUnitCopy();
        CheckExtraUnitCopyTag();
        CheckCompletionYields();
        CheckFreeBuildings();
        CheckCheapestBuilding();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x23cce90 AdjustAdjacentCityRiverBuildingProduction::GetTypeName
// XP2 test 0x23ccea0 AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo
// XP2 test 0x2437320 AdjustAdjacentCityRiverBuildingProduction::~AdjustAdjacentCityRiverBuildingProduction
// XP2 test 0x25e2e60 AdjustAdjacentCityRiverBuildingProduction::AdjustAdjacentCityRiverBuildingProduction

// XP2 test 0x23ccf70 AdjustAdjacentCityRiverDistrictProduction::GetTypeName
// XP2 test 0x23ccf80 AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo
// XP2 test 0x2437340 AdjustAdjacentCityRiverDistrictProduction::~AdjustAdjacentCityRiverDistrictProduction
// XP2 test 0x25e33c0 AdjustAdjacentCityRiverDistrictProduction::AdjustAdjacentCityRiverDistrictProduction

// XP2 test 0x23a1690 AdjustAllBuildingProductionModifier::GetTypeName
// XP2 test 0x23a16a0 AdjustAllBuildingProductionModifier::GetTypeInfo
// XP2 test 0x2435810 AdjustAllBuildingProductionModifier::~AdjustAllBuildingProductionModifier
// XP2 test 0x2573c10 AdjustAllBuildingProductionModifier::AdjustAllBuildingProductionModifier

// XP2 test 0x2344910 AdjustAllDistrictProductionModifier::GetTypeName
// XP2 test 0x2344920 AdjustAllDistrictProductionModifier::GetTypeInfo
// XP2 test 0x2430fb0 AdjustAllDistrictProductionModifier::~AdjustAllDistrictProductionModifier
// XP2 test 0x246cb10 AdjustAllDistrictProductionModifier::AdjustAllDistrictProductionModifier

// XP2 test 0x23449f0 AdjustAllDistrictsProduction::GetTypeName
// XP2 test 0x2344a00 AdjustAllDistrictsProduction::GetTypeInfo
// XP2 test 0x2430fd0 AdjustAllDistrictsProduction::~AdjustAllDistrictsProduction
// XP2 test 0x246d070 AdjustAllDistrictsProduction::AdjustAllDistrictsProduction

// XP2 test 0x2344c00 AdjustAllProjectsProduction::GetTypeName
// XP2 test 0x2344c10 AdjustAllProjectsProduction::GetTypeInfo
// XP2 test 0x2430ff0 AdjustAllProjectsProduction::~AdjustAllProjectsProduction
// XP2 test 0x246d5d0 AdjustAllProjectsProduction::AdjustAllProjectsProduction

// XP2 test 0x23a1960 AdjustAllUnitProductionModifier::GetTypeName
// XP2 test 0x23a1970 AdjustAllUnitProductionModifier::GetTypeInfo
// XP2 test 0x2435850 AdjustAllUnitProductionModifier::~AdjustAllUnitProductionModifier
// XP2 test 0x25746d0 AdjustAllUnitProductionModifier::AdjustAllUnitProductionModifier

// XP2 test 0x2344f80 AdjustBuildingProduction::GetTypeName
// XP2 test 0x2344f90 AdjustBuildingProduction::GetTypeInfo
// XP2 test 0x2431050 AdjustBuildingProduction::~AdjustBuildingProduction
// XP2 test 0x2431080 AdjustBuildingProduction::~AdjustBuildingProduction
// XP2 test 0x246e630 AdjustBuildingProduction::AdjustBuildingProduction

// XP2 test 0x23459d0 AdjustCityAllMilitaryUnitsProduction::GetTypeName
// XP2 test 0x23459e0 AdjustCityAllMilitaryUnitsProduction::GetTypeInfo
// XP2 test 0x2431140 AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction
// XP2 test 0x2431170 AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction
// XP2 test 0x2470710 AdjustCityAllMilitaryUnitsProduction::AdjustCityAllMilitaryUnitsProduction

// XP2 test 0x23463a0 AdjustCityCorpsArmyProduction::GetTypeName
// XP2 test 0x23463b0 AdjustCityCorpsArmyProduction::GetTypeInfo
// XP2 test 0x2431210 AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction
// XP2 test 0x2431240 AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction
// XP2 test 0x2472220 AdjustCityCorpsArmyProduction::AdjustCityCorpsArmyProduction

// XP2 test 0x23468a0 AdjustCityExtraDistricts::GetTypeName
// XP2 test 0x23468b0 AdjustCityExtraDistricts::GetTypeInfo
// XP2 test 0x2431280 AdjustCityExtraDistricts::~AdjustCityExtraDistricts
// XP2 test 0x2472cf0 AdjustCityExtraDistricts::AdjustCityExtraDistricts

// XP2 test 0x2347410 AdjustCityProductionBuilding::GetTypeName
// XP2 test 0x23474a0 AdjustCityProductionBuilding::GetTypeInfo
// XP2 test 0x24313c0 AdjustCityProductionBuilding::~AdjustCityProductionBuilding
// XP2 test 0x24762e0 AdjustCityProductionBuilding::AdjustCityProductionBuilding

// XP2 test 0x23474f0 AdjustCityProductionDistrict::GetTypeName
// XP2 test 0x2347500 AdjustCityProductionDistrict::GetTypeInfo
// XP2 test 0x24313e0 AdjustCityProductionDistrict::~AdjustCityProductionDistrict
// XP2 test 0x2476840 AdjustCityProductionDistrict::AdjustCityProductionDistrict

// XP2 test 0x23475d0 AdjustCityProductionUnit::GetTypeName
// XP2 test 0x23475e0 AdjustCityProductionUnit::GetTypeInfo
// XP2 test 0x2431400 AdjustCityProductionUnit::~AdjustCityProductionUnit
// XP2 test 0x2476da0 AdjustCityProductionUnit::AdjustCityProductionUnit

// XP2 test 0x23cf3c0 AdjustCityStrategicResourceRequirementModifier::GetTypeName
// XP2 test 0x23cf3d0 AdjustCityStrategicResourceRequirementModifier::GetTypeInfo
// XP2 test 0x2437750 AdjustCityStrategicResourceRequirementModifier::~AdjustCityStrategicResourceRequirementModifier
// XP2 test 0x25eda60 AdjustCityStrategicResourceRequirementModifier::AdjustCityStrategicResourceRequirementModifier

// XP2 test 0x23cfcc0 AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName
// XP2 test 0x23cfcd0 AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo
// XP2 test 0x2437850 AdjustDistrictAdjacentNaturalWonderProduction::~AdjustDistrictAdjacentNaturalWonderProduction
// XP2 test 0x25f0560 AdjustDistrictAdjacentNaturalWonderProduction::AdjustDistrictAdjacentNaturalWonderProduction

// XP2 test 0x23cff10 AdjustDistrictBuildingProduction::GetTypeName
// XP2 test 0x23cff20 AdjustDistrictBuildingProduction::GetTypeInfo
// XP2 test 0x2437890 AdjustDistrictBuildingProduction::~AdjustDistrictBuildingProduction
// XP2 test 0x25f1020 AdjustDistrictBuildingProduction::AdjustDistrictBuildingProduction

// XP2 test 0x23d0050 AdjustDistrictPrereq::GetTypeName
// XP2 test 0x23d0060 AdjustDistrictPrereq::GetTypeInfo
// XP2 test 0x24378b0 AdjustDistrictPrereq::~AdjustDistrictPrereq
// XP2 test 0x25f1580 AdjustDistrictPrereq::AdjustDistrictPrereq

// XP2 test 0x234a880 AdjustDistrictProduction::GetTypeName
// XP2 test 0x234a890 AdjustDistrictProduction::GetTypeInfo
// XP2 test 0x2431960 AdjustDistrictProduction::~AdjustDistrictProduction
// XP2 test 0x2483950 AdjustDistrictProduction::AdjustDistrictProduction

// XP2 test 0x234b890 AdjustExtraUnitCopy::GetTypeName
// XP2 test 0x234b8a0 AdjustExtraUnitCopy::GetTypeInfo
// XP2 test 0x234baf0 AdjustExtraUnitCopy::PushTextArguments
// XP2 test 0x234bb00 AdjustExtraUnitCopy::GetMetaDataValue
// XP2 test 0x234bb10 AdjustExtraUnitCopy::GetMetaDataValue
// XP2 test 0x2431b50 AdjustExtraUnitCopy::~AdjustExtraUnitCopy
// XP2 test 0x2431b60 AdjustExtraUnitCopy::~AdjustExtraUnitCopy
// XP2 test 0x2488490 AdjustExtraUnitCopy::AdjustExtraUnitCopy

// XP2 test 0x234bb20 AdjustExtraUnitCopyTag::GetTypeName
// XP2 test 0x234bb30 AdjustExtraUnitCopyTag::GetTypeInfo
// XP2 test 0x234bf40 AdjustExtraUnitCopyTag::PushTextArguments
// XP2 test 0x234bf50 AdjustExtraUnitCopyTag::GetMetaDataValue
// XP2 test 0x234bf60 AdjustExtraUnitCopyTag::GetMetaDataValue
// XP2 test 0x2431bb0 AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag
// XP2 test 0x2431bd0 AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag
// XP2 test 0x2488a10 AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag

// XP2 test 0x23d2800 AdjustPlayerBanCityProduction::GetTypeName
// XP2 test 0x23d2810 AdjustPlayerBanCityProduction::GetTypeInfo
// XP2 test 0x2437c80 AdjustPlayerBanCityProduction::~AdjustPlayerBanCityProduction
// XP2 test 0x25fb430 AdjustPlayerBanCityProduction::AdjustPlayerBanCityProduction

// XP2 test 0x23d2e10 AdjustPlayerBuffUnitProductionYield::GetTypeName
// XP2 test 0x23d2e20 AdjustPlayerBuffUnitProductionYield::GetTypeInfo
// XP2 test 0x2437d20 AdjustPlayerBuffUnitProductionYield::~AdjustPlayerBuffUnitProductionYield
// XP2 test 0x25fcf10 AdjustPlayerBuffUnitProductionYield::AdjustPlayerBuffUnitProductionYield

// XP2 test 0x23a82e0 AdjustPlayerUnitProjectPercent::GetTypeName
// XP2 test 0x23a82f0 AdjustPlayerUnitProjectPercent::GetTypeInfo
// XP2 test 0x2436390 AdjustPlayerUnitProjectPercent::~AdjustPlayerUnitProjectPercent
// XP2 test 0x2590c50 AdjustPlayerUnitProjectPercent::AdjustPlayerUnitProjectPercent

// XP2 test 0x2351f60 AdjustPlayerUnitWonderPercent::GetTypeName
// XP2 test 0x2351f70 AdjustPlayerUnitWonderPercent::GetTypeInfo
// XP2 test 0x24325f0 AdjustPlayerUnitWonderPercent::~AdjustPlayerUnitWonderPercent
// XP2 test 0x24a2ce0 AdjustPlayerUnitWonderPercent::AdjustPlayerUnitWonderPercent

// XP2 test 0x23a84d0 AdjustProjectProduction::GetTypeName
// XP2 test 0x23a84e0 AdjustProjectProduction::GetTypeInfo
// XP2 test 0x24363d0 AdjustProjectProduction::~AdjustProjectProduction
// XP2 test 0x2591750 AdjustProjectProduction::AdjustProjectProduction

// XP2 test 0x2353ec0 AdjustRiverDistrictProduction::GetTypeName
// XP2 test 0x2353ed0 AdjustRiverDistrictProduction::GetTypeInfo
// XP2 test 0x2432960 AdjustRiverDistrictProduction::~AdjustRiverDistrictProduction
// XP2 test 0x24aaf20 AdjustRiverDistrictProduction::AdjustRiverDistrictProduction

// XP2 test 0x2353fa0 AdjustRiverWonderProduction::GetTypeName
// XP2 test 0x2353fb0 AdjustRiverWonderProduction::GetTypeInfo
// XP2 test 0x2432980 AdjustRiverWonderProduction::~AdjustRiverWonderProduction
// XP2 test 0x24ab480 AdjustRiverWonderProduction::AdjustRiverWonderProduction

// XP2 test 0x2354080 AdjustSpaceRaceProjectsProduction::GetTypeName
// XP2 test 0x2354090 AdjustSpaceRaceProjectsProduction::GetTypeInfo
// XP2 test 0x24329a0 AdjustSpaceRaceProjectsProduction::~AdjustSpaceRaceProjectsProduction
// XP2 test 0x24ab9e0 AdjustSpaceRaceProjectsProduction::AdjustSpaceRaceProjectsProduction

// XP2 test 0x2356aa0 AdjustUnitDomainProduction::GetTypeName
// XP2 test 0x2356ab0 AdjustUnitDomainProduction::GetTypeInfo
// XP2 test 0x2432db0 AdjustUnitDomainProduction::~AdjustUnitDomainProduction
// XP2 test 0x2432de0 AdjustUnitDomainProduction::~AdjustUnitDomainProduction
// XP2 test 0x24b51f0 AdjustUnitDomainProduction::AdjustUnitDomainProduction

// XP2 test 0x235a210 AdjustUnitProduction::GetTypeName
// XP2 test 0x235a220 AdjustUnitProduction::GetTypeInfo
// XP2 test 0x235a810 AdjustUnitProduction::PushTextArguments
// XP2 test 0x235a820 AdjustUnitProduction::GetMetaDataValue
// XP2 test 0x235a830 AdjustUnitProduction::GetMetaDataValue
// XP2 test 0x2433520 AdjustUnitProduction::~AdjustUnitProduction
// XP2 test 0x2433550 AdjustUnitProduction::~AdjustUnitProduction
// XP2 test 0x24c59c0 AdjustUnitProduction::AdjustUnitProduction

// XP2 test 0x235b940 AdjustUnitTagEraProduction::GetTypeName
// XP2 test 0x235b950 AdjustUnitTagEraProduction::GetTypeInfo
// XP2 test 0x2433770 AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction
// XP2 test 0x24337a0 AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction
// XP2 test 0x24ca5f0 AdjustUnitTagEraProduction::AdjustUnitTagEraProduction

// XP2 test 0x235c260 AdjustValidFeaturesDistricts::GetTypeName
// XP2 test 0x235c270 AdjustValidFeaturesDistricts::GetTypeInfo
// XP2 test 0x2433840 AdjustValidFeaturesDistricts::~AdjustValidFeaturesDistricts
// XP2 test 0x24cc0e0 AdjustValidFeaturesDistricts::AdjustValidFeaturesDistricts

// XP2 test 0x23d8860 AdjustWonderAdjacentNaturalWonderProduction::GetTypeName
// XP2 test 0x23d8870 AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo
// XP2 test 0x24386e0 AdjustWonderAdjacentNaturalWonderProduction::~AdjustWonderAdjacentNaturalWonderProduction
// XP2 test 0x2615e60 AdjustWonderAdjacentNaturalWonderProduction::AdjustWonderAdjacentNaturalWonderProduction

// XP2 test 0x235c700 AdjustWonderEraProduction::GetTypeName
// XP2 test 0x235c710 AdjustWonderEraProduction::GetTypeInfo
// XP2 test 0x24338c0 AdjustWonderEraProduction::~AdjustWonderEraProduction
// XP2 test 0x24cd660 AdjustWonderEraProduction::AdjustWonderEraProduction

// XP2 test 0x235cbb0 AdjustWonderProduction::GetTypeName
// XP2 test 0x235cbc0 AdjustWonderProduction::GetTypeInfo
// XP2 test 0x24338e0 AdjustWonderProduction::~AdjustWonderProduction
// XP2 test 0x24cdbc0 AdjustWonderProduction::AdjustWonderProduction

// XP2 test 0x2369de0 GrantCityYieldBuildingCreated::GetTypeName
// XP2 test 0x2369df0 GrantCityYieldBuildingCreated::GetTypeInfo
// XP2 test 0x24343f0 GrantCityYieldBuildingCreated::~GrantCityYieldBuildingCreated
// XP2 test 0x24e39a0 GrantCityYieldBuildingCreated::GrantCityYieldBuildingCreated

// XP2 test 0x2369f70 GrantCityYieldUnitCreated::GetTypeName
// XP2 test 0x2369f80 GrantCityYieldUnitCreated::GetTypeInfo
// XP2 test 0x2434410 GrantCityYieldUnitCreated::~GrantCityYieldUnitCreated
// XP2 test 0x24e3f00 GrantCityYieldUnitCreated::GrantCityYieldUnitCreated

// XP2 test 0x236a150 GrantFreeBuilding::GetTypeName
// XP2 test 0x236a160 GrantFreeBuilding::GetTypeInfo
// XP2 test 0x2434450 GrantFreeBuilding::~GrantFreeBuilding
// XP2 test 0x24e49c0 GrantFreeBuilding::GrantFreeBuilding

// XP2 test 0x236a2d0 GrantFreeBuildingIgnore::GetTypeName
// XP2 test 0x236a2e0 GrantFreeBuildingIgnore::GetTypeInfo
// XP2 test 0x2434470 GrantFreeBuildingIgnore::~GrantFreeBuildingIgnore
// XP2 test 0x24e4f20 GrantFreeBuildingIgnore::GrantFreeBuildingIgnore

// XP2 test 0x236a420 GrantFreeCheapestBuilding::GetTypeName
// XP2 test 0x236a430 GrantFreeCheapestBuilding::GetTypeInfo
// XP2 test 0x2434490 GrantFreeCheapestBuilding::~GrantFreeCheapestBuilding
// XP2 test 0x24e5480 GrantFreeCheapestBuilding::GrantFreeCheapestBuilding

// XP2 test 0x236c620 GrantProductionInCity::GetTypeName
// XP2 test 0x236c630 GrantProductionInCity::GetTypeInfo
// XP2 test 0x2434770 GrantProductionInCity::~GrantProductionInCity
// XP2 test 0x24ec770 GrantProductionInCity::GrantProductionInCity

// XP2 test 0x236fdb0 PlayerAdjustEnvoysNonSpecialty::GetTypeName
// XP2 test 0x236fdc0 PlayerAdjustEnvoysNonSpecialty::GetTypeInfo
// XP2 test 0x2434b80 PlayerAdjustEnvoysNonSpecialty::~PlayerAdjustEnvoysNonSpecialty
// XP2 test 0x24f5670 PlayerAdjustEnvoysNonSpecialty::PlayerAdjustEnvoysNonSpecialty

// XP2 test 0x236ff90 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName
// XP2 test 0x236ffa0 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo
// XP2 test 0x2434bc0 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed
// XP2 test 0x24f6120 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed

// XP2 test 0x2370010 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName
// XP2 test 0x2370020 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo
// XP2 test 0x2434be0 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept
// XP2 test 0x24f6680 PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept

// XP2 test 0x2370220 PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName
// XP2 test 0x2370230 PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo
// XP2 test 0x2434c20 PlayerAdjustSpecificDistrictGrantEnvoys::~PlayerAdjustSpecificDistrictGrantEnvoys
// XP2 test 0x24f7130 PlayerAdjustSpecificDistrictGrantEnvoys::PlayerAdjustSpecificDistrictGrantEnvoys

// XP2 test 0x23707f0 PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName
// XP2 test 0x2370800 PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo
// XP2 test 0x2434ca0 PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::~PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass
// XP2 test 0x24f86b0 PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass

// XP2 test 0x2370990 PlayerDistrictCreateUnit::GetTypeName
// XP2 test 0x23709a0 PlayerDistrictCreateUnit::GetTypeInfo
// XP2 test 0x2434cc0 PlayerDistrictCreateUnit::~PlayerDistrictCreateUnit
// XP2 test 0x24f8c10 PlayerDistrictCreateUnit::PlayerDistrictCreateUnit

// XP2 test 0x2370b40 PlayerDistrictCreateYield::GetTypeName
// XP2 test 0x2370b50 PlayerDistrictCreateYield::GetTypeInfo
// XP2 test 0x2434ce0 PlayerDistrictCreateYield::~PlayerDistrictCreateYield
// XP2 test 0x24f9160 PlayerDistrictCreateYield::PlayerDistrictCreateYield

// XP2 test 0x23aec80 PlayerUnitBuildDisabled::GetTypeName
// XP2 test 0x23aec90 PlayerUnitBuildDisabled::GetTypeInfo
// XP2 test 0x2436e10 PlayerUnitBuildDisabled::~PlayerUnitBuildDisabled
// XP2 test 0x25a24d0 PlayerUnitBuildDisabled::PlayerUnitBuildDisabled
