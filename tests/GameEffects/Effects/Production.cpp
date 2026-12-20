#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Effects/Production.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace Simulation;


void Check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture {
    GameCore::City::BuildQueue standalone{};
    GameCore::City::BuildQueue& queue;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields world{map, defs};
    PlotYield::Player player{};
    City city{3, 0};
    GameCore::City::Citizens citizens{};
    GameCore::City::Buildings owned{};
    PlotYield::CityState state{{0, 9}, 502, &owned};
    CityYields yields{city, citizens, queue, world, state};
    std::array<ZoningDefinition, 3> zones{};
    GameCore::Player::Districts district_player{zones, {10, 12, 63}};
    GameCore::City::Districts districts{district_player, world, {}, 502};
    std::array<ProjectDefinition, 3> projects{};
    ProjectStats stats{{0, 0, 0}};
    ProjectProduction work{projects, stats};
    std::array<BuildingDefinition, 4> buildings{};
    PlayerBuildingProduction building_player{};
    BuildingProduction construction{buildings};
    std::array<TrainingDefinition, 5> units{};
    PlayerUnitProduction unit_player{};
    UnitTraining training{units, unit_player, &city};

    explicit Fixture(GameCore::City::BuildQueue* live = nullptr) : queue(live ? *live : standalone) {
        defs.yields = {{PlotYield::food}, {PlotYield::production}};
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

template<class Product>
auto Create(Test::CityProductionFixture& live, GameEffects::ArgumentList args) {
    static_assert(std::is_base_of_v<GameEffects::Effects::CityEffect, Product>);
    live.definition->arguments = std::move(args);
    GameEffects::Factories::EffectFactory<Product> factory;
    auto effect = factory.Create(live.params);
    Check(effect && effect->SupportsRemove() && !effect->Apply(live.owner, 1) && !effect->Remove(live.owner, 1),
          Product::GetTypeName());
    return effect;
}

void AddFeature(int index) {
    using namespace GameCore::Definition;
    auto& rows = const_cast<FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions());
    auto feature = std::make_unique<Feature>();
    feature->name = "FEATURE_IKKIL";
    feature->collection_index = index;
    rows.push_back(std::move(feature));
}

void CheckQueue() {
    GameCore::City::BuildQueue q;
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
    q.ChangeProductionModifier(GameCore::BuildingTypes(1), 10);
    q.ChangeProductionModifier(GameCore::BuildingTypes(1), -10);
    q.ChangeProductionModifier(GameCore::DistrictTypes(1), 25);
    q.ChangeProductionModifier(GameCore::ProjectTypes(-1), 50);
    q.ChangeProductionModifier(GameCore::ProjectTypes(2), -10);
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
    q.ChangeDistrictAdjacentNaturalWonderProductionModifier(10, GameCore::FeatureTypes(1));
    Check(q.river_district_q8 == 230 && q.river_wonder_q8 == 384 && q.wonder_q8 == 281 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplier() == 320 &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 384 &&
        q.district_feature_multipliers_q8 == std::vector{256, 281}, "plot factors have independent storage");
    f.unit_player.ChangeProductionModifier(GameCore::UnitTypes(2), -10);
    Check(q.GetUnitProductionMultiplier(2) == 230, "city reads player change");
    q.building_q8 = std::numeric_limits<int>::max();
    q.ChangeBuildingProductionModifier(1);
    Check(q.GetBuildingProductionModifier() == std::numeric_limits<int>::min() + 1, "Q8 addition wraps");
}

void CheckCityYields() {
    Test::CityProductionFixture live;
    Fixture f{&live.queue};
    auto& city = live.city;
    auto& q = f.queue;
    city.ChangeBuildingProductionBonus(1);
    city.ChangeUnitProductionBonus(2);
    city.ChangeDistrictProductionBonus(3);
    Check(city.GetBuildingProductionBonus() == 1 && city.GetUnitProductionBonus() == 2 &&
        city.GetDistrictProductionBonus() == 3, "separate flat city bonuses");
    auto building = Test::CreateAmount<GameEffects::Effects::AdjustCityProductionBuilding>(live, "2.99609375");
    auto district = Test::CreateAmount<GameEffects::Effects::AdjustCityProductionDistrict>(live, "2.99609375");
    auto unit = Test::CreateAmount<GameEffects::Effects::AdjustCityProductionUnit>(live, "2.99609375");
    for (auto& product : {building, district, unit}) {
        auto typed = std::static_pointer_cast<GameEffects::Effects::CityEffect>(product);
        Check(typed->Apply(nullptr) && typed->Remove(nullptr), "null typed city succeeds");
    }
    Check(Test::ApplyAmount(live, building, "m_iProductionBuildingChanges") &&
        Test::ApplyAmount(live, district, "m_iProductionDistrictChanges") &&
        Test::ApplyAmount(live, unit, "m_iProductionUnitChanges") &&
        city.GetBuildingProductionBonus() == 3 && city.GetDistrictProductionBonus() == 5 &&
        city.GetUnitProductionBonus() == 4, "null city succeeds, fractional flat bonus discarded");
    auto& y = city.yields.emplace(city.city, f.citizens, q, f.world, f.state);
    auto buildings = Create<GameEffects::Effects::AdjustAllBuildingProductionModifier>(live, {{"Amount", "50"}});
    auto units = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllUnitProductionModifier>(live, "25");
    auto districts = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllDistrictProductionModifier>(live, "-24.00390625");
    Check(buildings->Apply(live.subject, 0) &&
        units->Apply(live.subject, 0) &&
        districts->Apply(live.subject, 0), "category bonuses");
    const auto b = y.CalculateProductionSpecificYield(1, 0xd8a30267u);
    const auto u = y.CalculateProductionSpecificYield(1, 0x15d11e18u);
    const auto d = y.CalculateProductionSpecificYield(1, 0x080d3734u);
    Check(b.base.Value() == 768 && b.modifier.Value() == 50 * 256 &&
        u.base.Value() == 1024 && u.modifier.Value() == 25 * 256 &&
        d.base.Value() == 1280 && d.modifier.Value() == -25 * 256 &&
        y.CalculateProductionSpecificYield(1, 0).Value() == 0, "queue-driven production excludes generic carry");
    Check(buildings->Remove(live.subject, 0) && units->Remove(live.subject, 0) && districts->Remove(live.subject, 0) && q.building_q8 == 256 &&
        q.city_unit_q8 == 256 && q.district_q8 == 256, "remove city factors");
    live.definition->arguments = {{"Amount", "25"}, {"IsWonder", "false"}};
    Check(buildings->Initialize(live.params) && buildings->Apply(live.subject, 0) &&
        q.non_wonder_q8 == 320 && q.building_q8 == 256 && buildings->Remove(live.subject, 0) && q.non_wonder_q8 == 256,
        "IsWonder false only changes the non-wonder multiplier");
    Check(Test::RemoveAmount(live, building, "m_iProductionBuildingChanges") &&
        Test::RemoveAmount(live, district, "m_iProductionDistrictChanges") &&
        Test::RemoveAmount(live, unit, "m_iProductionUnitChanges") &&
        city.GetBuildingProductionBonus() == 1 && city.GetDistrictProductionBonus() == 3 &&
        city.GetUnitProductionBonus() == 2, "remove flat bonuses");
    city.ChangeUnitProductionBonus(std::numeric_limits<int>::max());
    Check(city.GetUnitProductionBonus() == std::numeric_limits<int>::min() + 1, "flat bonus wraps");
}

void CheckPlotEffects() {
    Test::CityProductionFixture live;
    GameCore::Map::Instance map{live.map, live.world};
    live.game.map_instance = &map;
    live.city.districts.world = &live.cities;
    auto& terrain = map.GetTerrainBuilder();
    const auto* center = live.city.GetPlot(live.map);
    auto& q = live.queue;
    q.parent = &live.city;
    q.building_multipliers_q8.assign(4, 256);
    q.buildings_q8.resize(4);
    q.construction_plots.assign(4, -1);
    auto river = Test::CreateAmount<GameEffects::Effects::AdjustRiverDistrictProduction>(live, "25.00390625");
    auto river_wonder = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustRiverWonderProduction>(live, "25.00390625");
    auto wonder = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustWonderProduction>(live, "25.00390625");
    auto crossing = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>(live, "25.00390625");
    auto district_crossing = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>(live, "25.00390625");
    auto resources = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>(live, "25.00390625");
    Check(river->Apply(live.subject, 0) && q.river_district_q8 == 320 &&
        river_wonder->Apply(live.subject, 0) && q.river_wonder_q8 == 320 &&
        wonder->Apply(live.subject, 0) && q.wonder_q8 == 320 &&
        resources->Apply(live.subject, 0) && q.strategic_resource_modifier_q8 == 64,
        "river, wonder and resource targets");
    Check(crossing->Apply(live.subject, 0) &&
        district_crossing->Apply(live.subject, 0) &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 320 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplier() == 320, "two city edge factors");
    const auto east = live.p->index;
    q.SetConstructionPlot(1, east + 1);
    q.SetConstructionPlot(2, center->index - 1);
    q.SetConstructionPlot(3, east);
    terrain.SetWOfRiver(*live.p, true, 0);
    Check(q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(3) == 256,
          "river on the far side of the building does not cross the city edge");
    terrain.SetWOfRiver(*center, true, 0);
    Check(q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(0) == 256 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(1) == 256 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(2) == 256 &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(3) == 320,
        "building location must be adjacent and across the correct city edge");
    q.SetConstructionPlot(0, 999);
    Check(q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(0) == 256,
          "out-of-map construction site");
    q.ChangeProductionModifier(GameCore::BuildingTypes(3), 50);
    q.ChangeBuildingNonWonderProductionModifier(25);
    const ProductionItem item{ProductionKind::building, 3};
    Check(q.GetTurnsLeft(item, {.cost = 7}, 256) == 3, "estimate includes building, non-wonder and edge factors");
    terrain.SetWOfRiver(*center, false, -1);
    Check(q.GetTurnsLeft(item, {.cost = 7}, 256) == 4 && !live.gameplay.calls,
          "removal immediately changes the building estimate without RNG");
    terrain.SetWOfRiver(*center, true, 0);
    ProgressUpdateParameters update;
    update.amount_q8 = 256;
    q.UpdateBuildingProgress({item}, {}, update, nullptr);
    Check(update.multiplier_q8 == 600 && q.buildings_q8[3] == 600, "building progress uses the live factors");
    update = {};
    update.amount_q8 = 256;
    q.UpdateBuildingProgress({item}, {.wonder = true}, update, nullptr);
    Check(update.amount_q8 == 480 && q.buildings_q8[3] == 1080, "wonder skips ordinary edge and non-wonder bonuses");
    Check(crossing->Remove(live.subject, 0) && district_crossing->Remove(live.subject, 0) &&
        q.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(3) == 256 &&
        q.GetAdjacentCityRiverDistrictProductionMultiplier() == 256, "neutral factor bypasses crossing queries");
    Check(river->Remove(live.subject, 0) && river_wonder->Remove(live.subject, 0) && wonder->Remove(live.subject, 0) && resources->Remove(live.subject, 0) &&
        q.river_district_q8 == 256 && q.river_wonder_q8 == 256 && q.wonder_q8 == 256 &&
        q.strategic_resource_modifier_q8 == 0, "remove river, wonder and resource targets");
}

void CheckRecordedGranaryFactors() {
    // Linux Granary round one. The archived catalog has 31 features and
    // the two Ikkil arguments both supply 50 percent for feature 27.
    Test::CityProductionFixture live;
    auto& q = live.queue;
    q.Reset({109, 116, 28, 34, 31});
    AddFeature(27);
    const GameEffects::ArgumentList ikkil{{"Amount", "50"}, {"FeatureType", "FEATURE_IKKIL"}};
    auto district = Create<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>(live, ikkil);
    auto wonder = Create<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>(live, ikkil);
    Check(district->Apply(live.subject, 0) && wonder->Apply(live.subject, 0),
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

struct BuildingEffectFixture : Test::CityProductionFixture {
    PlayerBuildingProduction replacements;

    BuildingEffectFixture() {
        using namespace GameCore::Definition;
        auto& districts = const_cast<DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
        auto district = std::make_unique<District>();
        district->SetDistrictType("ZONE");
        district->SetCollectionIndex(1);
        auto& rows = const_cast<BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions());
        for (int index : {2, 0, 3, 1}) {
            auto row = std::make_unique<Building>();
            row->SetBuildingType(("B" + std::to_string(index)).c_str());
            row->SetCollectionIndex(index);
            if (index == 2 || index == 0) {
                row->SetPrereqDistrict("ZONE");
                row->SetPrereqDistrictReference(district.get());
            }
            rows.push_back(std::move(row));
        }
        districts.push_back(std::move(district));
        replacements.build_buildings = {2, 1, 2, -1};
        cities.players.at(0).production = &replacements;
        queue.building_multipliers_q8.assign(4, 256);
        queue.buildings_q8.resize(4);
    }
};

void CheckActivation() {
    BuildingEffectFixture live;
    auto& q = live.queue;
    Fixture f;
    auto& y = live.city.yields.emplace(live.city.city, f.citizens, q, f.world, f.state);
    auto flat = Test::CreateAmount<GameEffects::Effects::AdjustCityProductionBuilding>(live, "2");
    live.definition->arguments = {{"Amount", "25"}, {"BuildingType", "B1"}};
    GameEffects::Effects::AdjustBuildingProduction indexed;

    Check(indexed.Initialize(live.params), "indexed building arguments");
    auto category = Create<GameEffects::Effects::AdjustAllBuildingProductionModifier>(live, {{"Amount", "50"}});
    Check(indexed.Apply(&live.city) &&
        flat->Apply(live.subject, 0) &&
        category->Apply(live.subject, 0), "install three production effects");
    q.effects.buildings = nullptr; // Prevalidated order with a resolved cost.
    q.entries = {{{ProductionKind::building, 1}}};
    y.effects[1].change = 2;
    const BuildYields rates{[&](auto kind) { return y.CalculateYield(1, kind); }, [&] { y.ClearProjectYields(); }};
    Check(y.GetProductionYield(0) == 512 && y.GetProductionYield() == 1536 &&
        !q.DoTurnActivate({30}, rates) && q.GetCurrentBuildProgress() == 1920 && q.overflow_q8 == 0,
        "category modifies selected yield once, building factor scales queue progress");
    Check(indexed.Remove(&live.city) && flat->Remove(live.subject, 0) && category->Remove(live.subject, 0),
        "remove the three effects");
    Check(!q.DoTurnActivate({30}, rates) && q.GetCurrentBuildProgress() == 2432,
        "unmodified second activation preserves prior progress");
}

void CheckFeatures() {
    Test::CityProductionFixture live;
    Fixture f{&live.queue};
    auto& q = f.queue;
    auto districts = Create<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>(live, {{"Amount", "1"}});
    auto wonders = Create<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>(live, {{"FeatureType", "unknown"}});
    Check(districts->Apply(live.subject, 0) && districts->Remove(live.subject, 0) &&
        wonders->Apply(live.subject, 0) && wonders->Remove(live.subject, 0), "absent features succeed without indexing");
    AddFeature(1);
    live.definition->arguments = {{"Amount", "50"}, {"FeatureType", "FEATURE_IKKIL"}};
    q.SetZoningPlot(0, 503);
    f.world.plots[502].feature = f.world.plots[504].feature = 1;
    Check(districts->Initialize(live.params) && districts->Apply(live.subject, 0) &&
        q.IsZoningPlotValidAdjacentNaturalWonder(0) == 576 && wonders->Initialize(live.params) &&
        wonders->Apply(live.subject, 0) && q.wonder_feature_multipliers_q8 == std::vector{256, 384},
        "each qualifying feature contributes on its own plot");
    Check(districts->Remove(live.subject, 0) && wonders->Remove(live.subject, 0) &&
        q.IsZoningPlotValidAdjacentNaturalWonder(0) == 256 && q.wonder_feature_multipliers_q8[1] == 256,
        "remove both feature effects");
}

void CheckDistricts() {
    using namespace GameCore::Definition;
    Test::CityProductionFixture live;
    Fixture f{&live.queue};
    auto& q = f.queue;
    live.game.players[0].districts = &f.district_player;
    auto& rows = const_cast<DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    for (int i : {1, 0}) {
        auto row = std::make_unique<District>();
        row->SetDistrictType(i ? "SPECIALTY" : "ZONE");
        row->SetCollectionIndex(i);
        row->SetIsRequiresPopulation(i == 1);
        rows.push_back(std::move(row));
    }
    auto all = Create<GameEffects::Effects::AdjustAllDistrictsProduction>(live, {{"Amount", "25.5"}});
    Check(all->Apply(live.subject, 0) && q.district_multipliers_q8 == std::vector{320, 320, 256} &&
        all->Remove(live.subject, 0) && q.district_multipliers_q8 == std::vector{256, 256, 256},
        "ordinary district scan follows the definition collection");
    live.definition->arguments = {{"Amount", "25"}, {"NotSpecialty", "true"}};
    Check(all->Initialize(live.params) && all->Apply(live.subject, 0) &&
        q.district_multipliers_q8 == std::vector{320, 256, 256} && all->Remove(live.subject, 0) &&
        q.district_multipliers_q8 == std::vector{320, 192, 256}, "NotSpecialty reverses population test on removal");
    std::array replacements{1, 0, -1};
    f.district_player.build_districts = replacements;
    auto single = Create<GameEffects::Effects::AdjustDistrictProduction>(live, {{"Amount", "25"}, {"DistrictType", "ZONE"}});
    Check(single->Apply(live.subject, 0) && q.district_multipliers_q8 == std::vector{320, 256, 256} &&
        single->Remove(live.subject, 0) && q.district_multipliers_q8 == std::vector{256, 256, 256},
        "replacement mutates target on each invocation");
    replacements[0] = -1;
    Check(single->Apply(live.subject, 0), "unbuildable district");
    replacements[0] = 1;
    Check(single->Remove(live.subject, 0) && q.district_multipliers_q8 == std::vector{256, 256, 256},
        "unbuildable district becomes a persistent sentinel");
}

void CheckProjects() {
    Test::CityProductionFixture live;
    Fixture f{&live.queue};
    auto& q = f.queue;
    f.projects[1].space_race = true;
    f.projects[1].create_building = 2;
    using namespace GameCore::Definition;
    auto& rows = const_cast<ProjectCollection&>(GameCore::Definitions::GetProjectDefinitions());
    for (int i : {1, 0}) {
        auto row = std::make_unique<Project>();
        row->type = i ? "SPACE" : "OTHER";
        row->collection_index = i;
        row->space_race = i == 1;
        rows.push_back(std::move(row));
    }
    q.ChangeProductionModifier(GameCore::BuildingTypes(2), 25);
    auto all = Create<GameEffects::Effects::AdjustAllProjectsProduction>(live, {{"Amount", "25"}});
    auto space = Create<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>(live, {{"Amount", "50"}});
    auto single = Create<GameEffects::Effects::AdjustProjectProduction>(live, {{"ProjectType", "unknown"}});
    Check(single->Apply(live.subject, 0) && single->Remove(live.subject, 0), "unknown project is a no-op");
    live.definition->arguments = {{"Amount", "-24.75"}, {"ProjectType", "SPACE"}};
    Check(all->Apply(live.subject, 0) && q.project_multipliers_q8 == std::vector{320, 320, 256} &&
        space->Apply(live.subject, 0) && q.project_multipliers_q8 == std::vector{320, 448, 256} &&
        single->Initialize(live.params) && single->Apply(live.subject, 0) &&
        q.GetProjectProductionMultiplier(1) == 480, "space projects stack with granted building");
    Check(single->Remove(live.subject, 0) && space->Remove(live.subject, 0) && all->Remove(live.subject, 0) &&
        q.project_multipliers_q8 == std::vector{256, 256, 256}, "remove three project effects");
}

void CheckBuildings() {
    using Effect = GameEffects::Effects::AdjustBuildingProduction;
    static_assert(sizeof(Effect) == 64 && std::is_base_of_v<GameEffects::Effects::CityEffect, Effect>);
    BuildingEffectFixture f;
    auto& q = f.queue;
    Effect fresh;
    Check(fresh.Apply(&f.city) && fresh.Remove(&f.city) && q.building_multipliers_q8 == std::vector<int>(4, 256),
        "fresh building and district lists make no changes before initialization");
    f.definition->arguments = {{"Amount", "25.75"}, {"BuildingType", "B0, B1, missing, B3"},
                               {"DistrictType", "ZONE, missing, ZONE"}};
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto effect = factory.Create(f.params);
    Check(effect && f.owner.use_count() == 2 && f.ref.use_count() == 2 && !effect->Apply(f.owner, 0),
        "building effect borrows arguments and rejects a non-city");
    Check(effect->Apply(f.subject, 0) && q.building_multipliers_q8 == std::vector{384, 320, 448, 256},
        "district scans retain duplicates and collection indices, only explicit buildings use replacements");
    f.replacements.build_buildings[0] = 0;
    Check(effect->Remove(f.subject, 0) && q.building_multipliers_q8 == std::vector{192, 256, 320, 256},
        "removal repeats scans with current replacements");
    auto copy = dynamic_cast<const Effect&>(*effect);
    std::string many = "B1";
    for (int i = 1; i < 34; ++i) many += ",B1";
    f.definition->arguments = {{"Amount", "25"}, {"BuildingType", many}};
    Check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) &&
        q.building_multipliers_q8 == std::vector{192, 2304, 320, 256} && effect->Remove(f.subject, 0),
        "reinitialization clears districts and caps explicit buildings at 32");
    std::weak_ptr<GameEffects::IModifierEffect> weak = effect;
    effect.reset();
    Check(weak.expired() && copy.Apply(&f.city) && q.building_multipliers_q8 == std::vector{384, 320, 448, 256}
        && copy.Remove(&f.city), "independent building lists outlive factory product");
    auto modifier = Create<GameEffects::Effects::AdjustDistrictBuildingProduction>(f, {});
    f.definition->arguments = {{"Amount", "10"}, {"DistrictType", "ZONE"}};
    Check(modifier->Apply(f.subject, 0) && modifier->Remove(f.subject, 0) && modifier->Initialize(f.params) &&
        modifier->Apply(f.subject, 0) && modifier->Apply(f.subject, 0) &&
        q.GetTotalDistrictBuildingModifier(1) == 306 && modifier->Remove(f.subject, 0) && q.GetTotalDistrictBuildingModifier(1) == 281,
        "district building effect removes one matching record without negating amount");
}

struct EraFixture : Test::CityProductionFixture {
    GameCore::Definition::Technology technology{};
    GameCore::Definition::Civic civic{};

    EraFixture() {
        using namespace GameCore::Definition;
        auto& rows = const_cast<EraCollection&>(GameCore::Definitions::GetEraDefinitions());
        for (int chronology : {4, 7, 5, 7}) {
            auto era = std::make_unique<GameCore::Definition::Era>();
            era->SetEraType(("ERA_" + std::to_string(rows.size())).c_str());
            era->SetCollectionIndex(rows.size());
            era->SetChronologyIndex(chronology);
            rows.push_back(std::move(era));
        }
        config.start_era = GameCore::Utilities::MakeHash("ERA_0");
        technology.SetEraReference(1);
        civic.SetEraReference(0);
    }
};

void CheckEras() {
    using namespace GameCore::Definition;
    EraFixture live;
    auto& q = live.queue;
    q.building_multipliers_q8.assign(4, 256);
    auto& buildings = const_cast<BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions());
    GameCore::Definition::Civic late{};
    late.SetEraReference(2);
    for (int i : {2, 3, 0, 1}) {
        auto row = std::make_unique<Building>();
        row->SetCollectionIndex(i);
        row->SetIsIsWonder(i != 3);
        if (i < 2) {
            row->SetPrereqCivicReference(i ? &late : &live.civic);
            row->SetPrereqTechReference(&live.technology);
        }
        buildings.push_back(std::move(row));
    }
    auto wonders = Create<GameEffects::Effects::AdjustWonderEraProduction>(live, {
        {"Amount", "25"}, {"IsWonder", "true"}, {"StartEra", "ERA_2"}, {"EndEra", "ERA_1"}});
    Check(wonders->Apply(live.subject, 0) && q.building_multipliers_q8 == std::vector{256, 320, 320, 256} &&
        wonders->Remove(live.subject, 0) && q.building_multipliers_q8 == std::vector{256, 256, 256, 256},
        "inclusive chronology range checks both prerequisites, no prerequisite qualifies");
    live.definition->arguments = {{"Amount", "25"}};
    Check(wonders->Initialize(live.params) && wonders->Apply(live.subject, 0) &&
        q.building_multipliers_q8 == std::vector{320, 320, 320, 320}, "default range includes ordinary buildings");

    GameCore::Unit::Manager manager(live.cities);
    GameCore::Definition::Unit unit;
    Check(int(manager.GetEra(nullptr)) == -1 && int(manager.GetEra(&unit)) == 4,
        "without prerequisites the start chronology is returned");
    live.civic.SetEraReference(3);
    unit.SetPrereqTechReference(&live.technology);
    unit.SetPrereqCivicReference(&live.civic);
    Check(int(manager.GetEra(&unit)) == 1, "tech takes a chronology tie");
    live.technology.SetEraReference(2);
    Check(int(manager.GetEra(&unit)) == 3, "later civic returns its collection index");
    live.config.eras = {{101, 4}, {102, 7}, {103, 5}, {104, 7}};
    GameCore::Definition::Unit empty;
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
    Check(int(manager.GetEra(&unit)) == 3 && int(manager.GetEra(&empty)) == -1,
        "prerequisite era still resolves when the start era context is absent");
    GameCore::Context::Globals::ms_pkCurrentContext = &live.catalog.context;
    unit.SetPrereqCivicReference(nullptr);
    auto& eras = GameCore::Definitions::GetEraDefinitions();
    eras.m_Definitions[2]->SetChronologyIndex(std::numeric_limits<int>::min());
    Check(int(manager.GetEra(&unit)) == 4, "minimum tech chronology leaves the start fallback");
}

void CheckUnitFilters() {
    EraFixture live;
    auto& q = live.queue;
    q.unit_modifiers.resize(5);
    Components::Context context;
    Components::Game game{context, {}};
    GameCore::Unit::Manager::RegisterComponent(game, "UnitManager", [&] {
        return GameCore::Unit::Manager::CreateComponent(live.cities).release();
    });
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "UnitManager");
    live.game.components = &game;
    using namespace GameCore::Definition;
    auto& rows = const_cast<UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    GameCore::Definition::Technology early{};
    early.SetEraReference(2);
    const char* tag = "PROMOTION_CLASS_HEAVY_CAVALRY";
    for (int i : {3, 1, 0, 2}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetCollectionIndex(i);
        row->SetDomain(i == 3 ? "DOMAIN_SEA" : i == 2 ? "domain_land" : "DOMAIN_LAND");
        row->SetFormationClass(i == 3 ? "FORMATION_CLASS_CIVILIAN" : "FORMATION_CLASS_LAND_COMBAT");
        if (i != 2) row->SetPromotionClass(i == 1 ? "B" : tag);
        if (i == 0) {
            row->SetPrereqTechReference(&live.technology);
            row->SetPrereqCivicReference(&live.civic);
        }
        if (i == 3) row->SetPrereqTechReference(&early);
        rows.push_back(std::move(row));
    }
    const GameEffects::ArgumentList args{{"Amount", "25"}, {"Domain", "DOMAIN_LAND"}, {"UnitDomain", "DOMAIN_SEA"}};
    auto domain = Create<GameEffects::Effects::AdjustUnitDomainProduction>(live, args);
    auto discount = Create<GameEffects::Effects::AdjustCityCorpsArmyProduction>(live, args);
    Check(domain->Apply(live.subject, 0) && discount->Apply(live.subject, 0) &&
        q.GetUnitProductionMultiplier(0) == 320 && q.GetUnitProductionMultiplier(1) == 320 &&
        q.GetUnitProductionMultiplier(2) == 256 && q.GetUnitProductionMultiplier(3) == 256 &&
        q.unit_modifiers[3].formation_discount_q8 == 64 && q.unit_modifiers[0].formation_discount_q8 == 0,
        "Domain and UnitDomain use distinct case-sensitive strings");
    Check(domain->Remove(live.subject, 0) && discount->Remove(live.subject, 0) &&
        q.unit_modifiers[3].formation_discount_q8 == 0 && q.GetUnitProductionMultiplier(0) == 256,
        "domain removals use the same filters");
    auto military = Create<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>(live, {
        {"Amount", "50"}, {"StartEra", "ERA_2"}, {"PromotionClass", tag}});
    Check(military->Apply(live.subject, 0) && q.GetUnitProductionMultiplier(0) == 256 &&
        q.GetUnitProductionMultiplier(1) == 256 && q.GetUnitProductionMultiplier(2) == 384 &&
        q.GetUnitProductionMultiplier(3) == 256 && q.GetUnitProductionMultiplier(4) == 256 &&
        military->Remove(live.subject, 0) && q.GetUnitProductionMultiplier(2) == 256,
        "military requires a noncivilian class, null promotion bypasses string filter");
    live.definition->arguments = {{"Amount", "25"}};
    Check(military->Initialize(live.params) && military->Apply(live.subject, 0) &&
        q.GetUnitProductionMultiplier(0) == 320 && q.GetUnitProductionMultiplier(1) == 320 &&
        q.GetUnitProductionMultiplier(3) == 256 && military->Remove(live.subject, 0),
        "default promotion sentinel allows different classes");
    auto tagged = Create<GameEffects::Effects::AdjustUnitTagEraProduction>(live, {
        {"Amount", "25"}, {"EraType", "ERA_1"}, {"UnitPromotionClass", tag}});
    live.definition->arguments = {{"Amount", "25"}, {"UnitPromotionClass", tag}};
    Check(tagged->Apply(live.subject, 0) && q.GetUnitProductionMultiplier(0) == 320 &&
        q.GetUnitProductionMultiplier(3) == 256 && tagged->Remove(live.subject, 0) &&
        q.GetUnitProductionMultiplier(0) == 256, "tagged units require matching computed era");
    Check(tagged->Initialize(live.params) && tagged->Apply(live.subject, 0) &&
        q.GetUnitProductionMultiplier(3) == 320 && q.GetUnitProductionMultiplier(2) == 256,
        "omitted era still requires a non-null matching class");
    std::weak_ptr<GameEffects::IModifierEffect> observer = tagged;
    tagged.reset();
    Check(observer.expired(), "factory releases the owned class string with its product");
}

void CheckUnitTargets() {
    using Effect = GameEffects::Effects::AdjustUnitProduction;
    static_assert(sizeof(Effect) == 56 && std::is_base_of_v<GameEffects::IModifierEffect, Effect>);
    static_assert(std::has_virtual_destructor_v<Effect> && !std::is_base_of_v<GameEffects::Effects::BaseEffect, Effect>);
    Effect fresh;
    GameEffects::CityReference no_city = nullptr;
    GameEffects::PlayerReference no_player = nullptr;
    Check(!fresh.Apply(no_city) && !fresh.Remove(no_city) && !fresh.Apply(no_player) && !fresh.Remove(no_player),
          "empty modifiers fail before accessing either target");

    PlayerUnitProduction production;
    production.entries.resize(4);
    UnitTraining training{{}, production, nullptr};
    Test::CityProductionFixture f;
    auto& q = f.queue;
    q.unit_modifiers.resize(4);
    q.effects.units = &training;
    f.game.players[0].id = 0;
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    Initialization::UnitManager manager{f.roster.grants, training, promotions};
    f.roster.grants.unit_manager = &manager;
    f.roster.grants.build_units = {1, 1, -1, 3};
    auto& rows = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    for (int index : {2, 0, 3, 1}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetUnitType(("U" + std::to_string(index)).c_str());
        row->SetCollectionIndex(index);
        rows.push_back(std::move(row));
    }
    auto player = std::make_shared<GameEffects::Objects::Player>(f.objects, f.game.GetPlayer(0), 0, 0);
    auto missing = std::make_shared<GameEffects::Objects::City>(f.objects, &f.city, 0, 0);
    missing->key.SetID(43);
    f.definition->arguments = {{"UnitType", "U0, unknown, U1, U2, U3"}, {"Amount", "25.75, -49.25"}};
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto effect = factory.Create(f.params);
    Check(effect && f.owner.use_count() == 2 && f.ref.use_count() == 2 &&
          !effect->Apply(f.owner, 0) && !effect->Remove(f.owner, 0) &&
          missing->EditPlayer() && !effect->Apply(missing, 0) && !effect->Remove(missing, 0),
          "an unresolved city prevents player fallback");
    effect->AttachModifier(5);
    effect->BeforeUpdate(6);
    effect->AfterUpdate(7);
    effect->DetachModifier(8);
    GameEffects::LocalizedString text;
    text.arguments.resize(1);
    effect->PushTextArguments(text, 9, player);
    GameCore::FixedPoint number(7);
    std::string value = "unchanged";
    Check(effect->SupportsRemove() && text.arguments.size() == 1 &&
          !effect->GetMetaDataValue("Amount", player, 0, number) && number.AsInt() == 7 &&
          !effect->GetMetaDataValue("Amount", player, 0, value) && value == "unchanged",
          "text and metadata leave outputs intact");
    Check(effect->Apply(f.subject, 0) && q.GetUnitProductionMultiplier(1) == 192 &&
          q.GetUnitProductionMultiplier(3) == 320 && production.GetUnitProductionMultiplier(1) == 256 &&
          effect->Remove(f.subject, 0) && q.GetUnitProductionMultiplier(1) == 256,
          "city priority, duplicate replacements, signed Q8 and first amount fallback");
    Check(effect->Apply(player, 0) && production.GetUnitProductionMultiplier(1) == 192 &&
          q.GetUnitProductionMultiplier(3) == 320, "player changes reach city training");
    f.game.player_to_index[1] = f.game.player_to_id[1] = 1;
    f.processor.players[1].valid = true;
    f.game.players[1].id = 1;
    CityTransfer::Player otherOwner{f.transfers, 1};
    CityTransfer::Roster otherRoster{otherOwner};
    PlayerUnitProduction otherProduction;
    otherProduction.entries.resize(4);
    UnitTraining otherTraining{{}, otherProduction, nullptr};
    PlayerPromotions otherPromotions{f.gameplay, 5, {}, {}};
    Initialization::UnitManager otherManager{otherRoster.grants, otherTraining, otherPromotions};
    auto other = std::make_shared<GameEffects::Objects::Player>(f.objects, f.game.GetPlayer(1), 0, 0);
    otherRoster.grants.build_units = {2, -1, -1, -1};
    otherRoster.grants.unit_manager = &manager;
    bool mismatched = false;
    try {
        effect->Apply(other, 0);
    } catch (const std::logic_error&) {
        mismatched = true;
    }
    Check(mismatched && production.GetUnitProductionMultiplier(2) == 256,
          "another player's unit manager cannot receive production changes");
    otherRoster.grants.unit_manager = &otherManager;
    Check(effect->Apply(other, 0) && otherProduction.GetUnitProductionMultiplier(2) == 320 &&
          q.GetUnitProductionMultiplier(2) == 256 && production.GetUnitProductionMultiplier(1) == 192 &&
          effect->Remove(other, 0) && otherProduction.GetUnitProductionMultiplier(2) == 256,
          "one effect resolves replacements and training separately for each owner");
    otherRoster.grants.unit_manager = nullptr;
    f.roster.grants.build_units[3] = 0;
    Check(effect->Remove(player, 0) && production.GetUnitProductionMultiplier(0) == 192 &&
          production.GetUnitProductionMultiplier(1) == 256 && production.GetUnitProductionMultiplier(3) == 320,
          "removal resolves current player replacements");

    auto copy = dynamic_cast<const Effect&>(*effect);
    f.definition->arguments = {{"Amount", "25"}};
    Check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && effect->Remove(player, 0) &&
          q.unit_modifiers[1].production_q8 == 0, "empty unit list succeeds without changing modifiers");
    std::string many = "U1";
    for (int i = 1; i < 35; ++i) many += ",U1";
    f.definition->arguments = {{"UnitType", many}, {"Amount", "25"}};
    Check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && q.unit_modifiers[1].production_q8 == 2048 &&
          effect->Remove(f.subject, 0), "repeated unit list is capped at 32");
    f.definition->arguments = {{"UnitType", "U1"}};
    Check(effect->Initialize(f.params) && !effect->Apply(f.subject, 0) && !effect->Remove(player, 0),
          "reinitialization clears amounts");
    std::weak_ptr<GameEffects::IModifierEffect> weak = effect;
    effect.reset();
    Check(weak.expired() && copy.Apply(&f.city) && q.unit_modifiers[1].production_q8 == -64 &&
          q.unit_modifiers[0].production_q8 == 64 && copy.Remove(&f.city) && q.unit_modifiers[0].production_q8 == 0,
          "copied vectors remain independent after reinitialization and factory release");
    f.roster.grants.unit_manager = nullptr;
}

void CheckTagRepository() {
    GameCore::Tag::Repository tags{{"A", "B", "C"}, {"AIR", "LAND", "SEA"},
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

template<class Effect>
auto Product(auto& f, GameEffects::ArgumentList args = {}) {
    f.definition->arguments = std::move(args);
    auto product = GameEffects::Factories::EffectFactory<Effect>().Create(f.params);
    Check(product && !product->Apply(f.owner, 4) && !product->Remove(f.owner, 4), Effect::GetTypeName());
    return product;
}

template<class Row, class Collection>
void AddDefinition(const Collection& rows, int index, void (Row::*setter)(const char*), const char* name) {
    auto row = std::make_unique<Row>();
    (row.get()->*setter)(name);
    row->SetCollectionIndex(index);
    const_cast<Collection&>(rows).push_back(std::move(row));
}

struct CopyFixture : Test::PlayerAmountFixture {
    Fixture work{&queue};
    PlayerPromotions promotions{gameplay, 5, {}, {}};
    Initialization::UnitManager manager{roster.grants, work.training, promotions};
    std::shared_ptr<GameEffects::Objects::City> missing =
        std::make_shared<GameEffects::Objects::City>(objects, &city, 0, 0);

    CopyFixture() {
        roster.grants.unit_manager = &manager;
        missing->key.SetID(43);
        using namespace GameCore::Definition;
        const auto& units = GameCore::Definitions::GetUnitDefinitions();
        AddDefinition(units, 1, &Unit::SetUnitType, "U1");
        AddDefinition(units, 0, &Unit::SetUnitType, "U0");
    }
};

void CheckExtraUnitCopy() {
    CopyFixture live;
    auto& f = live.work;
    auto& q = f.queue;
    auto& player = f.unit_player;
    player.ChangeExtraUnitCopy(0, std::numeric_limits<int>::max());
    player.ChangeExtraUnitCopy(0, 1);
    Check(q.GetExtraUnitCopy(0) == std::numeric_limits<int>::min(), "player copies wrap");
    player.ChangeExtraUnitCopy(0, std::numeric_limits<int>::min());
    auto copy = Product<GameEffects::Effects::AdjustExtraUnitCopy>(live);
    std::string metadata = "untouched";
    static_assert(std::is_same_v<GameCore::FixedPoint, FixedPointT<8>>);
    static_assert(sizeof(GameCore::FixedPoint) == 4);
    static_assert(GameCore::FixedPoint{}.GetRaw() == 0);
    GameCore::FixedPoint numeric{};
    numeric.SetRaw(-321);
    Check(!copy->GetMetaDataValue("Amount", {}, 9, metadata) && metadata == "untouched" &&
        !copy->GetMetaDataValue("Amount", {}, 9, numeric) && numeric.GetRaw() == -321,
        "missing unit copy metadata leaves string and Q8 outputs untouched");
    Check(copy->Apply(live.subject, 0) && copy->Remove(live.subject, 0),
        "missing UnitType is ignored by the bounded city mutation");
    copy = Product<GameEffects::Effects::AdjustExtraUnitCopy>(live, {{"Amount", "1.99609375"}, {"UnitType", "U0"}});
    copy->AttachModifier(9);
    copy->BeforeUpdate(9);
    copy->AfterUpdate(9);
    copy->DetachModifier(9);
    Check(copy->SupportsRemove() && copy->Apply(live.subject, 0) && copy->Apply(live.recipient, 0) &&
        q.GetExtraUnitCopy(0) == 2 && !q.GetExtraUnitCopy(1) && player.GetExtraUnitCopy(0) == 1 &&
        copy->Remove(live.subject, 0) && copy->Remove(live.recipient, 0) && !q.GetExtraUnitCopy(0),
        "city and player stack on the original type despite the replacement map");
    Check(!copy->Apply(live.owner, 0) && !copy->Remove(live.owner, 0) && !copy->Apply(live.missing, 0) && !copy->Remove(live.missing, 0) &&
        copy->Apply(live.subject, 0) && !player.GetExtraUnitCopy(0) && copy->Remove(live.subject, 0) &&
        copy->Apply(live.recipient, 0) && player.GetExtraUnitCopy(0) == 1 && copy->Remove(live.recipient, 0), "dispatch and null city");
    copy = Product<GameEffects::Effects::AdjustExtraUnitCopy>(live, {{"Amount", "-0.00390625"}, {"UnitType", "U1"}});
    Check(copy->Apply(live.subject, 0) && q.GetExtraUnitCopy(1) == -1 &&
        copy->Remove(live.subject, 0) && !q.GetExtraUnitCopy(1), "negative fractional copies use arithmetic shift");
}

void CheckExtraUnitCopyTag() {
    CopyFixture live;
    auto& f = live.work;
    auto& q = f.queue;
    auto& p = f.unit_player;
    // Intentionally mismatch the last two hashes and names to distinguish both native lookups.
    GameCore::Tag::Repository tags{{"UNIT_HORSEMAN", "UNIT_OTHER"}, {"CLASS_LIGHT_CAVALRY"},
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
    auto copy = Product<GameEffects::Effects::AdjustExtraUnitCopyTag>(live);
    Check(copy->Apply(live.subject, 0) && copy->Remove(live.recipient, 0),
        "default empty tag");
    copy = Product<GameEffects::Effects::AdjustExtraUnitCopyTag>(live, {{"Amount", "1"}, {"Tag", "CLASS_LIGHT_CAVALRY"}});
    live.definition->arguments.clear();
    copy->AttachModifier(4);
    copy->BeforeUpdate(4);
    copy->AfterUpdate(4);
    copy->DetachModifier(4);
    Check(copy->SupportsRemove() && copy->Apply(live.subject, 0) && copy->Apply(live.recipient, 0) && q.GetExtraUnitCopy(0) == 2 &&
        q.GetExtraUnitCopy(1) == 3 && q.GetExtraUnitCopy(2) == -1 && !q.GetExtraUnitCopy(3) &&
        copy->Remove(live.recipient, 0) && copy->Remove(live.subject, 0) && !q.GetExtraUnitCopy(0), "all matching definitions change");
    Check(!copy->Apply(live.owner, 0) && !copy->Remove(live.owner, 0) && !copy->Apply(live.missing, 0) && !copy->Remove(live.missing, 0) &&
        copy->Apply(live.subject, 0) && q.GetExtraUnitCopy(1) == 3 && copy->Remove(live.subject, 0) &&
        copy->Apply(live.recipient, 0) && q.GetExtraUnitCopy(2) == -1 && copy->Remove(live.recipient, 0), "tag dispatch and null city");
    tags.type_tags.clear();
    Check(copy->Remove(live.subject, 0) && q.GetExtraUnitCopy(1) == 2, "removal searches the current tag repository");
}

struct BuildingFixture : Test::PlayerAmountFixture {
    Wonders::Construction sites{world, city};
    BuildingStats stats{};
    BuildingWork work{};
    std::vector<BuildingCompletion> completions{};
    std::vector<BuildingDefinition> rows;
    BuildingProduction production;
    std::vector<int> created{};
    const int center = map.GetPlotIndex(city.identity.location);

    explicit BuildingFixture(std::initializer_list<int> costs) : rows(costs.size()), production{rows} {
        city.buildings.parent = &city;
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
    auto& completion = f.completions[0];
    f.city.per_building = {0, 0};
    f.city.per_wonder = {1, 2};
    Test::YieldEffectFixture::SetYields({"FOOD", "GOLD"});
    auto building = Product<GameEffects::Effects::GrantCityYieldBuildingCreated>(f,
        {{"YieldType", "GOLD"}, {"BuildingProductionPercent", "20.99609375"}});
    Check(Test::ApplyAmount(f, building, "m_aYieldPerBuildingComplete") &&
        Test::ComponentDirty(f, "m_aYieldPerWonderComplete") && completion.GetYieldPerBuildingComplete(1) == 20 &&
        f.city.GetYieldPerWonderComplete(GameCore::YieldTypes(1)) == 22 &&
        Test::RemoveAmount(f, building, "m_aYieldPerWonderComplete") &&
        f.city.GetYieldPerWonderComplete(GameCore::YieldTypes(1)) == 2 && !completion.GetYieldPerBuildingComplete(1),
        "building bonus includes wonders by default");
    building = Product<GameEffects::Effects::GrantCityYieldBuildingCreated>(f,
        {{"IncludeWonder", "false"}, {"YieldType", "GOLD"}, {"BuildingProductionPercent", "10"}});
    Check(building->Apply(f.subject, 0) && f.city.per_wonder[1] == 2, "exclude wonder branch");
    std::vector<int> amounts;
    completion.grant_yield = [&](int yield, int amount) {
        Check(yield == 1, "building completion yield index");
        amounts.push_back(amount);
    };
    Check(f.queue.CreateBuilding(0, f.center, 100, false, false) && amounts == std::vector{1280} &&
        building->Remove(f.subject, 0) && !f.city.per_building[1], "live building grant reads the city rate");
    f.city.ChangeYieldPerBuildingComplete(GameCore::YieldTypes(-1), -3);
    Check(completion.GetYieldPerBuildingComplete(2) == -3, "building completion fallback");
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
        AddDefinition(GameCore::Definitions::GetBuildingDefinitions(), 0, &GameCore::Definition::Building::SetBuildingType, "B");
        auto ordinary = Product<GameEffects::Effects::GrantFreeBuilding>(f,
            {{"BuildingType", "B"}, {"IgnorePrereqs", "false"}});
        Check(!ordinary->Apply(f.subject, 0) && !q.IsEmpty() && tech == 1 && civic == 1 && f.created.empty(),
            "explicit prerequisite checks");
        tech = civic = 0;
        if (salvage) {
            auto ignore = Product<GameEffects::Effects::GrantFreeBuildingIgnore>(f, {{"BuildingType", "B"}});
            Check(!ignore->Apply(f.subject, 0) && !ignore->Remove(f.subject, 0) &&
                !ignore->SupportsRemove() && !tech && !civic, "ignore skips both research checks");
        } else {
            ordinary = Product<GameEffects::Effects::GrantFreeBuilding>(f, {{"BuildingType", "B"}});
            Check(!ordinary->Apply(f.subject, 0) && !ordinary->Remove(f.subject, 0) &&
                !ordinary->SupportsRemove() && tech == 1 && !civic, "ordinary grant still checks technology");
        }
        Check(f.created == std::vector{1} && f.city.buildings.GetBuildingLocation(1) == f.center &&
            q.IsEmpty() && !q.buildings_q8[1] && q.overflow_q8 == (salvage ? 586 : 31),
            "named grants replace, complete and optionally salvage progress before returning false");
    }
}

void CheckCheapestBuilding() {
    using Grant = GameEffects::Effects::GrantFreeCheapestBuilding;
    using GameCore::Utilities::MakeHash;
    Check(Grant::MatchesCivic(UINT32_MAX, UINT32_MAX) && !Grant::MatchesCivic(0, 1) &&
        Grant::MatchesTech(2, 2) && !Grant::MatchesTech(1, 2), "prerequisite predicates use hash equality");
    BuildingFixture f{1, 2, 3, 4, 5, 6, 7, 70, 30, 30, 20, 10};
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
    auto effect = Test::CreateAmount<Grant>(f, "-0.00390625");
    Check(!effect->Apply(f.subject, 0) && visits.empty(), "nonpositive count");
    effect = Test::CreateAmount<Grant>(f, "3.99609375");
    Check(!effect->Apply(f.subject, 0) &&
        !effect->SupportsRemove() && !effect->Remove(f.subject, 0), "cheapest grant is permanent and returns false");
    Check(f.created == std::vector{8, 9} && f.city.buildings.GetBuildingLocation(8) == f.center &&
        f.city.buildings.GetEraCreated(9) == 4 && f.stats.GetNumBuildingsBuilt(8) == 1 &&
        !f.city.buildings.HasBuilding(10) && f.city.buildings.IsPillaged(0),
        "first equal raw cost wins, no repair, no newly unlocked building in the same batch");
    Check(visits == std::vector{1,2,3,4,5,6,7,8,9,10, 1,2,3,4,5,6,7,9,10, 1,2,3,4,5,6,7,10} &&
        checks == std::vector{10,10,22,22,11,20,20, 10,10,22,22,20, 10,10,22,22},
        "each pass rechecks eligibility, first matching civic then technology, even on exhausted selection");
    Check(!f.gameplay.calls && !f.map_rng.calls, "building choice does not draw RNG");

    BuildingFixture live{10};
    live.culture.definitions = {{10}};
    live.culture.definitions[0].hash = MakeHash("C");
    Simulation::Test::SetResearchNodes(live.culture, {{0}});
    live.techs.definitions = {{10}};
    Simulation::Test::SetResearchNodes(live.techs, {{0}});
    auto& owner = live.grants.State(0);
    owner.culture = GameCore::Player::Culture{live.culture};
    owner.techs.Reset(live.techs);
    live.rows[0].prerequisite_civic_name = "C";
    live.rows[0].prerequisite_tech_name = "T";
    live.production.tech_hashes = techs;
    effect = Test::CreateAmount<Grant>(live, "1");
    Check(!effect->Apply(live.subject, 0) && live.created.empty(),
        "unlearned civic blocks the grant");
    owner.culture.SetCivic(live.culture, 0, true);
    Check(!effect->Apply(live.subject, 0) && live.created.empty(), "technology still missing");
    owner.techs.SetTech(live.techs, 0, true);
    Check(!effect->Apply(live.subject, 0) && live.created == std::vector{0}, "current owner's acquired research");

    BuildingFixture negative{-3, 8, 15};
    effect = Test::CreateAmount<Grant>(negative, "1");
    Check(!effect->Apply(negative.subject, 0) &&
        negative.created == std::vector{1}, "a negative best cost still acts as an unset sentinel");
    BuildingFixture failure{1, 2, 3};
    const std::array sites{failure.center + 1};
    failure.rows[0].rules.prerequisite_district = 2;
    failure.work.district_plots = sites;
    failure.queue.entries = {{{ProductionKind::building, 1}}};
    failure.queue.buildings_q8[1] = 333;
    effect = Test::CreateAmount<Grant>(failure, "2");
    Check(!effect->Apply(failure.subject, 0) &&
        failure.created == std::vector{1} && failure.queue.IsEmpty() && !failure.queue.overflow_q8,
        "explicit center placement can fail without a retry, later selections continue without salvage");
}

void CheckQueueLifecycle() {
    Test::ConstructionFixture f;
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
    q.AddDistrictBuildingModifier(GameCore::DistrictTypes(0), 12);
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
    GameCore::City::BuildQueue q;
    GameCore::City::BuildQueueNode node;
    Check(node.GetOrderType() == static_cast<ProductionKind>(-1) && node.GetUnitType() == -1 &&
        node.GetBuildingType() == -1 && node.GetDistrictType() == -1 && node.GetProjectType() == -1 &&
        node.GetMilitaryFormationType() == -1 && !node.modifiers && node.GetLocation() == -1, "empty node");
    BuildRequest request;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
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
    PlotYield::DistrictState a{0, true, true}, b{0, true, true};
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
    GameCore::City::BuildQueue unbound;
    unbound.overflow_q8 = 10;
    FoundCity::ReleaseBuildQueue(unbound);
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
    FoundCity::ReleaseBuildQueue(q);
    Check(trace == std::vector{1, 2, 3} && q.IsEmpty() && !q.overflow_q8 &&
        q.construction_plots[0] == -1 && q.units_q8.size() == 1, "release removes sites before active order");
    q.construction_plots[0] = 12;
    auto& cities = f.cities.players.at(0);
    cities.Remove(f.city.key.id);
    Check(cities.cities.empty() && trace == std::vector{1, 2, 3, 1}, "city slot erasure releases active sites");
}

void CheckDistrictEffects() {
    Test::PlayerAmountFixture live;
    Fixture f{&live.queue};
    auto& player = f.district_player;
    live.city.city.population = 3;
    auto extra = Test::CreateAmount<GameEffects::Effects::AdjustCityExtraDistricts>(live, "1.99609375");
    Check(Test::ApplyAmount(live, extra, "m_kDistricts") &&
        f.districts.GetNumAllowedDistricts(live.city.city, 3) == 2 && Test::RemoveAmount(live, extra, "m_kDistricts") &&
        f.districts.GetNumAllowedDistricts(live.city.city, 3) == 1, "capacity uses the whole amount");
    using namespace GameCore::Definition;
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    AddDefinition(districts, 2, &District::SetDistrictType, "D2");
    AddDefinition(districts, 1, &District::SetDistrictType, "D1");
    AddFeature(0);
    auto features = Product<GameEffects::Effects::AdjustValidFeaturesDistricts>(live,
        {{"DistrictType", "D2"}, {"FeatureType", "FEATURE_IKKIL"}});
    Check(features->Apply(live.subject, 0) &&
        features->Apply(live.subject, 0) && f.queue.GetValidFeatureForDistrict(2, 0) &&
        !f.queue.GetValidFeatureForDistrict(1, 0) && features->Remove(live.subject, 0) &&
        !f.queue.GetValidFeatureForDistrict(2, 0), "duplicate district feature overrides erased together");
    AddDefinition(GameCore::Definitions::GetCivicDefinitions(), 8, &Civic::SetCivicType, "C8");
    AddDefinition(GameCore::Definitions::GetTechnologyDefinitions(), 7, &Technology::SetTechnologyType, "T7");
    AddDefinition(GameCore::Definitions::GetTechnologyDefinitions(), 9, &Technology::SetTechnologyType, "T9");
    f.zones[1].technology = 1;
    f.zones[1].civic = 2;
    auto& owner = live.game.players[0];
    live.game.grants = &live.grants;
    owner.game = &live.game;
    owner.id = 0;
    owner.districts = &player;
    player.owner = &owner;
    Simulation::Test::SetResearchNodes(live.techs, {{1}, {7}, {9}});
    Simulation::Test::SetResearchNodes(live.culture, {{2}, {8}});
    auto& grants = live.grants.State(0);
    grants.techs.acquired.resize(10);
    grants.techs.acquired[7] = true;
    grants.techs.acquired[9] = true;
    grants.culture.acquired.resize(9);
    grants.culture.acquired[8] = true;
    auto prereq = Product<GameEffects::Effects::AdjustDistrictPrereq>(live, {{"DistrictType", "D1"}, {"TechType", "T7"}});
    Check(!player.HaveTechAndCivicToZone(1) &&
        prereq->Apply(live.recipient, 0) && player.HaveTechToZone(1) && player.UnlockCivics().empty(),
        "alternate technology alone leaves civic unchanged");
    prereq = Product<GameEffects::Effects::AdjustDistrictPrereq>(live,
        {{"DistrictType", "D1"}, {"CivicType", "C8"}, {"TechType", "T9"}});
    Check(prereq->Apply(live.recipient, 0) &&
        !prereq->SupportsRemove() && !prereq->Remove(live.recipient, 0) && player.HaveTechAndCivicToZone(1) &&
        player.UnlockTechs().size() == 2, "permanent independent prerequisite overrides");

    Test::YieldEffectFixture::SetYields({"FOOD", "PRODUCTION", "GOLD"});
    AddDefinition(GameCore::Definitions::GetImprovementDefinitions(), 3, &Improvement::SetImprovementType, "FARM");
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> awards;
    live.definition->arguments = {{"Amount", "0.99609375"}, {"YieldType", "FOOD"}};
    Check(!awards.Create(live.params), "zero whole amount rejected");
    live.definition->arguments = {{"Amount", "1"}};
    Check(!awards.Create(live.params), "missing yield rejected");
    auto award = Product<GameEffects::Effects::PlayerDistrictCreateYield>(live,
        {{"Amount", "-0.00390625"}, {"YieldType", "FOOD"}});
    Check(!award->Apply(live.recipient, 0) && player.CreationYields().front().m_iAmount == -1 &&
        !award->Remove(live.recipient, 0), "negative amount and missing district accepted");
    award = Product<GameEffects::Effects::PlayerDistrictCreateYield>(live,
        {{"Amount", "100"}, {"DistrictType", "D1"}, {"YieldType", "GOLD"}, {"ImprovementType", "FARM"},
         {"YieldBasedOnAppeal", "true"}, {"MustReplaceImprovement", "true"}});
    Check(!award->Apply(live.recipient, 0), "district yield registration returns false");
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
    Check(!award->Remove(live.recipient, 0) && player.CreationYields().empty() && payouts == std::vector{400 * 256},
        "appeal award requires the selected improvement, removal returns false");

    AddDefinition(GameCore::Definitions::GetUnitDefinitions(), 0, &Unit::SetUnitType, "U");
    live.grants.types.resize(2);
    live.grants.types[0].hash = 0x100;
    live.grants.types[1].hash = 0x200;
    live.roster.grants.build_units = {1, -1};
    auto grant = Product<GameEffects::Effects::PlayerDistrictCreateUnit>(live, {{"DistrictType", "D1"}, {"UnitType", "U"}});
    Check(!grant->Apply(live.recipient, 0) &&
        player.GetDistrictCreationUnit(GameCore::DistrictTypes(1)) == GameCore::UnitTypes(1) &&
        player.CreationUnits()[0].m_eUnitTypeHash == 0x200,
        "live player replacement stored as a definition hash despite false return");
    Check(!grant->Apply(live.recipient, 0) && player.CreationUnits().size() == 1 &&
        !grant->Remove(live.recipient, 0) && player.CreationUnits().empty() && !live.gameplay.calls && !live.map_rng.calls,
        "reapply uses the replacement, missing result still permits removal by district");
}

void CheckUnitEffects() {
    CopyFixture live;
    auto& player = live.work.unit_player;
    auto& q = live.queue;
    auto disable = Product<GameEffects::Effects::PlayerUnitBuildDisabled>(live);
    Check(disable->Apply(live.recipient, 0) && disable->Remove(live.recipient, 0) && q.CanTrain(1, 0, false),
        "missing unit is a successful no-op");
    disable = Product<GameEffects::Effects::PlayerUnitBuildDisabled>(live, {{"UnitType", "U1"}});
    Check(disable->Apply(live.recipient, 0) && disable->Apply(live.recipient, 0) &&
        !q.CanTrain(1, 0, false) && disable->Remove(live.recipient, 0) && q.CanTrain(1, 0, false),
        "unit ban writes a boolean, so a single removal restores training");
    Test::YieldEffectFixture::SetYields({"FOOD", "PRODUCTION"});
    player.entries[1].cost = 100;
    auto buff = Product<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>(live,
        {{"Amount", "50.99609375"}, {"YieldType", "PRODUCTION"}});
    Check(buff->SupportsRemove() &&
        buff->Apply(live.recipient, 0) && q.GetUnitProductionCost(1, 0) == 50 && buff->Remove(live.recipient, 0) &&
        player.GetFavoredProductionYield() == PurchaseYield::none && q.GetUnitProductionCost(1, 0) == 100,
        "favored production affects live price");
    buff = Test::CreateAmount<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>(live, "10");
    Check(buff->Apply(live.recipient, 0) &&
        player.GetFavoredProductionYield() == PurchaseYield::none && buff->Remove(live.recipient, 0) &&
        player.GetFavoredProductionYieldModifier() == -1, "missing yield and separately rounded signed changes");

    auto& commands = live.game.players[0];
    commands.EditUnitModifiedDistrictPercent(1);
    commands.EditUnitModifiedProjectPercent(2);
    commands.EditUnitModifiedWonderPercent(3);
    auto project = Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitProjectPercent>(live, "2.00390625");
    auto wonder = Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitWonderPercent>(live, "15");
    Check(project->Apply(live.recipient, 0) && wonder->Apply(live.recipient, 0) &&
        commands.GetUnitModifiedProjectPercent() == 4 && commands.GetUnitModifiedWonderPercent() == 18 &&
        commands.GetUnitModifiedDistrictPercent() == 1, "independent charge modifiers");
    Check(project->Remove(live.recipient, 0) && wonder->Remove(live.recipient, 0) && commands.GetUnitModifiedProjectPercent() == 2 &&
        commands.GetUnitModifiedWonderPercent() == 3, "remove the whole charge bonuses");
}

void CheckProductionBan() {
    BuildingFixture f{10, 20};
    auto& q = f.queue;
    auto& manager = f.cities.players.at(0);
    manager.owner = &f.game.players[0];
    std::array<ZoningDefinition, 2> definitions{};
    GameCore::Player::Districts districts{definitions, {10, 12}};
    manager.owner->districts = &districts;
    auto& world = f.transfers;
    f.cities.transfers = &world;
    f.city.districts.Initialize(f.city, f.cities);
    auto& rules = world.city_rules.at(0);
    PlayerBuildingProduction buildings;
    std::array queues{&q};
    buildings.cities = queues;
    buildings.build_buildings = {0, 1};
    f.production.player = rules.buildings = &buildings;
    using namespace GameCore::Definition;
    AddDefinition(GameCore::Definitions::GetDistrictDefinitions(), 1, &District::SetDistrictType, "D");
    AddDefinition(GameCore::Definitions::GetBuildingDefinitions(), 0, &Building::SetBuildingType, "B");
    AddDefinition(GameCore::Definitions::GetProjectDefinitions(), 0, &Project::SetProjectType, "P");
    using Ban = GameEffects::Effects::AdjustPlayerBanCityProduction;
    auto ban = Product<Ban>(f);
    Check(ban->Apply(f.recipient, 0) && ban->Remove(f.recipient, 0),
        "no production target succeeds");
    q.entries = {{{ProductionKind::building, 0}}, {{ProductionKind::building, 0}}};
    q.buildings_q8[0] = 10;
    ban = Product<Ban>(f, {{"DistrictType", "D"}, {"ProjectType", "P"}, {"BuildingType", "B"}, {"BanDistrictBuildings", "true"}});
    Check(ban->Apply(f.recipient, 0) && q.IsEmpty() && !q.buildings_q8[0] && !q.CanConstruct(0, -1) &&
        !buildings.IsDistrictBuildingBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban->Remove(f.recipient, 0) && q.CanConstruct(0, -1), "building wins over district and project");
    ban = Product<Ban>(f, {{"DistrictType", "D"}, {"ProjectType", "P"}, {"BanDistrictBuildings", "true"}});
    Check(ban->Apply(f.recipient, 0) && buildings.IsDistrictBuildingBanned(1) &&
        !districts.IsCityProductionBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban->Remove(f.recipient, 0) && !buildings.IsDistrictBuildingBanned(1), "district buildings only");
    ban = Product<Ban>(f, {{"DistrictType", "D"}, {"ProjectType", "P"}});
    Check(ban->Apply(f.recipient, 0) &&
        districts.IsCityProductionBanned(1) && !rules.IsProjectProductionBanned(0) &&
        ban->Remove(f.recipient, 0) && !districts.IsCityProductionBanned(1), "district takes precedence");
    std::array<ProjectDefinition, 1> projects{};
    ProjectStats stats{{0}};
    ProjectProduction work{projects, stats};
    q.effects.projects = &work;
    q.projects_q8 = {77};
    q.entries = {{{ProductionKind::project, 0}}};
    ban = Product<Ban>(f, {{"ProjectType", "P"}});
    Check(ban->Apply(f.recipient, 0) && q.IsEmpty() && !q.projects_q8[0] &&
        !q.CanAdvance(0) && ban->Remove(f.recipient, 0) && q.CanAdvance(0),
        "project ban removes active work and keeps new work out until removal");
}

void CheckProductionGrant() {
    BuildingFixture f{10};
    auto& q = f.queue;
    int idle = 0;
    q.effects.choose_production = [&] { ++idle; };
    auto& rules = f.rows[0].rules;
    rules.cost = 5;
    auto grant = Test::CreateAmount<GameEffects::Effects::GrantProductionInCity>(f, "3.99609375");
    Check(grant->Apply(f.subject, 0) &&
        q.overflow_q8 == 256 && idle == 1, "idle grant banks one base production by default");
    q.entries = {{{ProductionKind::building, 0}}};
    q.construction_plots[0] = f.center;
    Check(grant->Apply(f.subject, 0) && q.GetCurrentBuildProgress() == 4 * 256 && !q.overflow_q8,
        "whole production with the previous carry");
    q.buildings_q8[0] += 128;
    Check(grant->Apply(f.subject, 0) && q.IsEmpty() && q.overflow_q8 == 128 && f.city.buildings.HasBuilding(0) &&
        !grant->SupportsRemove() && !grant->Remove(f.subject, 0) && q.overflow_q8 == 128,
        "one unit of base caps overflow after actual construction");
    q.overflow_q8 = 0;
    grant = Product<GameEffects::Effects::GrantProductionInCity>(f, {{"Amount", "215"}, {"KeepOverflow", "false"}});
    Check(grant->Apply(f.subject, 0) && !q.overflow_q8 && !f.gameplay.calls && !f.map_rng.calls,
        "zero base for the archived Medieval grant leaves an idle queue empty");
    q.effects.buildings = nullptr;
    q.effects.rules_for = [&](const auto&) { return rules; };
    q.entries = {{{ProductionKind::building, 0}}};
    Check(grant->Apply(f.subject, 0) && q.IsEmpty() && !q.overflow_q8, "active grant still completes without carry");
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

// XP2 test 0x234baf0 AdjustExtraUnitCopy::PushTextArguments
// XP2 test 0x234bf40 AdjustExtraUnitCopyTag::PushTextArguments
