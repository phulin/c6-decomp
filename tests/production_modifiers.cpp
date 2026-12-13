#include "c6/production_modifiers.hpp"

#include "c6/city_yield.hpp"
#include "c6/initialization.hpp"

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
    Check(effect.Initialize({.amounts_q8 = amounts}) && effect.Apply(q) && effect.Remove(f.training),
        "no unit types is a successful no-op");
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
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
