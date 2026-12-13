#include "c6/production_modifiers.hpp"

#include "c6/city_yield.hpp"
#include "c6/initialization.hpp"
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
    q.district_feature_multipliers_q8.assign(31, 256);
    q.wonder_feature_multipliers_q8.assign(31, 256);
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

} // namespace

int main() {
    try {
        CheckQueue();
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
