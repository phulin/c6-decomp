#include "c6/plot_yield.hpp"
#include "c6/player_effects.hpp"
#include "c6/starting_grants.hpp"
#include "c6/definition/definition_feature_adjacent_yield.hpp"
#include "c6/definition/definition_feature_yield_change.hpp"
#include "c6/definition/definition_improvement_valid_resource.hpp"
#include "c6/definition/definition_resource_harvest.hpp"
#include "c6/definition/definition_resource_yield_change.hpp"
#include "c6/definition/definition_terrain_yield_change.hpp"
#include "c6/definition/definition_yield.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::plot_yield;
constexpr auto limit = std::numeric_limits<Index>::max();
constexpr auto low = std::numeric_limits<Index>::min();
constexpr YieldTypes types{0, 1, 2, 3, 4, 5};

void Check(bool value, const char* label) {
    if (!value) {
        throw std::runtime_error(label);
    }
}

struct Fixture {
    c6::Map map{5, 5, true, false};
    Definitions defs{types};
    Rules rules{map, defs};
    const c6::Map::Plot& center = *map.GetPlot(0, 2);
    Plot& plot = rules.plots[center.index];
    c6::research::GameTechs techs;
    c6::civics::GameCulture culture;
    c6::research::PlayerTechs tech_state{techs};
    c6::civics::PlayerCulture civic_state{culture};
    Player owner;
    c6::CityBuildings buildings;

    Fixture() {
        defs.yields = {{food}, {production}, {gold, 0.5f}, {science}, {c6::plot_yield::culture}, {faith}};
        defs.terrains = {{111}, {112, true}};
        defs.features = {{222}, {223, true}, {224, false, true}};
        defs.districts = {{city_center}, {0x1001}, {0x1002}};
        defs.improvements = {{0x2001}, {0x2002}};
        defs.buildings = {{0x3001}, {0x3002}, {0x3003}};
        defs.resources = {{0x4001, 0x5001, "bonus"}, {0x4002, artifact_class, "artifact"}};
        techs.definitions.resize(2);
        techs.nodes = {{0}, {1}};
        culture.definitions.resize(2);
        culture.nodes = {{0}, {1}};
        tech_state = c6::research::PlayerTechs(techs);
        civic_state = c6::civics::PlayerCulture(culture);
        rules.techs = &techs;
        rules.culture = &culture;
        owner.techs = &tech_state;
        owner.culture = &civic_state;
        owner.unlocked = {false, false};
        owner.terrain_work.resize(2);
        rules.players.slots[0] = {1, &owner};
        buildings.entries.resize(3);
        rules.cities.push_back({{0, 7}, center.index, &buildings});
        plot.owner = 0;
        plot.city_id = 7;
    }

    Index index(Index dir) const { return map.GetAdjacentPlot(center.location, dir)->index; }
    Plot& neighbor(Index dir) { return rules.plots.at(index(dir)); }
};

void CheckResourceIndex() {
    Resource resource{123, 456, "bonus"};
    resource.collection_index = 0x80000007u;
    Check(resource.GetCollectionIndex() == 0x80000007u, "resource index preserves high bit");
}

void CheckResourceDefinition() {
    Resource resource{0x81234567u, 456, "bonus"};
    Check(resource.GetTypeHash() == 0x81234567u && resource.GetResourceTypeHash() == 0x81234567u,
          "shared unsigned resource hash");
    resource.SetResourceType("RESOURCE_TEST");
    resource.SetResourceClassType("RESOURCECLASS_ARTIFACT");
    resource.SetPeakEra("ERA_TEST");
    Check(resource.GetTypeName() == resource.GetResourceType()
        && resource.GetResourceType() == resource.name.c_str() && resource.name == "RESOURCE_TEST"
        && resource.GetTypeHash() == c6::initialization::MakeHash("RESOURCE_TEST")
        && resource.GetResourceClassType() == resource.class_name.c_str()
        && resource.class_hash == artifact_class && resource.GetPeakEra() == resource.peak_era.c_str()
        && resource.peak_era == "ERA_TEST", "resource strings and hashes");
    resource.SetResourceType("");
    Check(resource.GetResourceTypeHash() == 0xffffffffu, "empty string still hashed");
    resource.SetResourceType(nullptr);
    resource.SetResourceClassType(nullptr);
    resource.SetPeakEra(nullptr);
    Check(!resource.GetTypeHash() && !resource.class_hash && !*resource.GetResourceType()
        && !*resource.GetResourceClassType() && !*resource.GetPeakEra(), "null clears strings and hashes");

    resource.SetHappiness(low);
    resource.SetSeaFrequency(limit);
    resource.SetFrequency(-8);
    Check(resource.GetFrequency() == -8 && resource.GetSeaFrequency() == limit
        && resource.GetHappiness() == low, "independent signed resource properties");
    Check(!resource.GetPrereqCivic() && !resource.GetPrereqTech()
        && !resource.GetPrereqCivicReference() && !resource.GetPrereqTechReference(),
          "absent prerequisite names and references");
    resource.SetPrereqTech("TECH_TEST");
    resource.SetPrereqCivic("");
    Check(resource.GetPrereqTech() == resource.prereq_tech->c_str()
        && *resource.prereq_tech == "TECH_TEST" && resource.GetPrereqCivic()
        && !*resource.GetPrereqCivic(), "empty civic remains present");
    resource.SetPrereqTech("");
    resource.SetPrereqCivic("CIVIC_TEST");
    Check(resource.GetPrereqCivic() == resource.prereq_civic->c_str()
        && *resource.prereq_civic == "CIVIC_TEST" && resource.GetPrereqTech()
        && !*resource.GetPrereqTech(), "empty technology remains present");
    const c6::research::Technology tech{11};
    const c6::civics::Civic civic{12};
    resource.SetPrereqTechReference(&tech);
    resource.SetPrereqCivicReference(&civic);
    resource.SetPrereqTech(nullptr);
    resource.SetPrereqCivic(nullptr);
    Check(!resource.GetPrereqTech() && !resource.GetPrereqCivic()
        && resource.GetPrereqTechReference() == &tech && resource.GetPrereqCivicReference() == &civic,
          "clearing optional names preserves resolved pointers");
    resource.SetPrereqTechReference(nullptr);
    resource.SetPrereqCivicReference(nullptr);
    Check(!resource.GetPrereqTechReference() && !resource.GetPrereqCivicReference(),
          "clearing resolved prerequisites");

    GameCore::Definition::Resource_Harvest harvest;
    GameCore::Definition::Improvement_ValidResource improvement;
    const auto& harvests = resource.GetHarvests();
    const auto& valid = resource.GetImprovementCollection();
    resource.harvests = {nullptr, &harvest, &harvest};
    resource.improvements = {&improvement, nullptr};
    resource.valid_terrains = {2, 1, 2};
    resource.changes = {std::nullopt, Change{1, 5}};
    Check(&harvests == &resource.harvests && harvests[2] == &harvest
        && &valid == &resource.improvements && valid[0] == &improvement
        && &resource.GetValidTerrains() == &resource.valid_terrains
        && &resource.GetYieldChangeCollection() == &resource.changes, "ordered reference collections");
}

void CheckPlotYieldData() {
    Fixture f;
    PlotYieldData data;
    Check(!data.GetPlot() && data.GetPlotIndex(f.map) == -1
        && data.GetPlotLocation() == c6::PlotCoord::Default() && data.GetPlotYields().empty(),
          "unbound plot sentinels");
    auto plot = f.center;
    plot.index = 999;
    data.plot = &plot;
    Check(data.GetPlot() == &plot && data.GetPlotIndex(f.map) == f.center.index
        && data.GetPlotLocation() == f.center.location, "geometry lookup uses live coordinates");
    plot.location = {1, 2};
    Check(data.GetPlotIndex(f.map) == f.center.index + 1 && data.GetPlotLocation() == plot.location,
          "location is borrowed");
    data.changes = {{3, low}, {3, limit}};
    auto copy = data.GetPlotYields();
    Check(copy.size() == 2 && copy[0].amount == low && copy[1].amount == limit,
          "yield copy retains duplicate order");
    copy.front().amount = 1;
    Check(data.changes.front().amount == low, "yield copy owns independent storage");
}

void CheckBoundDefinitions() {
    Fixture f;
    GameCore::Definition::Terrain_YieldChange terrain;
    GameCore::Definition::Feature_YieldChange feature;
    GameCore::Definition::Resource_YieldChange resource;
    GameCore::Definition::Feature_AdjacentYield adjacent;
    GameCore::Definition::Yield yield;
    terrain.m_TerrainTypeHash = 111;
    feature.m_FeatureTypeHash = 222;
    feature.m_YieldTypeHash = terrain.m_YieldTypeHash = production;
    terrain.m_YieldChange = 2;
    feature.m_YieldChange = -1;
    resource.m_YieldChange = 4;
    adjacent.m_YieldChange = 3;
    yield.m_CollectionIndex = 1;
    f.defs.terrain_changes = {terrain, {111, {production, 50}}};
    f.defs.feature_changes = {feature};
    auto& type = f.defs.resources[0];
    type.changes = {std::nullopt, ResourceYield{resource}};
    f.defs.features[2].adjacent = {adjacent, adjacent};
    f.plot.terrain = f.plot.feature = f.plot.resource = 0;
    f.neighbor(0).feature = 2;
    const auto result = [&] { return f.rules.GetPlotYield(f.center, 1, 0, false); };
    Check(result() == 3, "terrain doubled then feature subtracted, null yield references skipped");
    resource.m_YieldReference = adjacent.m_YieldReference = &yield;
    Check(result() == 13, "resource and duplicate adjacent references use collection index");
    f.techs.definitions[1].collection_index = f.culture.definitions[1].collection_index = 1;
    type.SetPrereqTechReference(&f.techs.definitions[1]);
    type.SetPrereqCivicReference(&f.culture.definitions[1]);
    Check(result() == 9, "locked resource suppressed");
    f.tech_state.acquired[1] = true;
    Check(result() == 9, "civic required after technology");
    f.civic_state.acquired[1] = true;
    Check(result() == 13, "both resolved prerequisites acquired");
    f.defs.features[2].SetIsDoubleAdjacentTerrainYield(false);
    terrain.m_YieldChange = 7;
    Check(result() == 16, "live terrain and feature flags");
    f.defs.features[0].SetIsNaturalWonder(true);
    feature.m_YieldChange = 8;
    Check(result() == 18, "natural wonder replaces terrain before resource and adjacent changes");
    yield.m_CollectionIndex = 0;
    Check(result() == 8, "changed reference index takes effect without rebuilding collections");
}

void CheckTerrainDefinition() {
    Terrain terrain{0xf1234567u};
    terrain.collection_index = 0x80000002u;
    terrain.name = "TERRAIN_TEST";
    Check(terrain.GetCollectionIndex() == 0x80000002u && terrain.GetTypeHash() == 0xf1234567u
        && terrain.GetTerrainTypeHash() == 0xf1234567u, "terrain index and shared type hash");
    Check(terrain.GetTypeName() == terrain.name.c_str()
        && terrain.GetTypeName() == terrain.GetTerrainType(), "terrain type string storage");
    terrain.SetTerrainType("TERRAIN_NEW");
    Check(terrain.name == "TERRAIN_NEW" && terrain.hash == c6::initialization::MakeHash("TERRAIN_NEW"),
          "terrain type updates hash");
    terrain.SetTerrainType(nullptr);
    Check(terrain.name.empty() && !terrain.hash, "null clears terrain type");
    terrain.water = true;
    terrain.SetIsMountain(true);
    Check(terrain.IsMountain() && terrain.IsWater(), "independent mountain flag");
    terrain.SetIsMountain(false);
    Check(!terrain.IsMountain() && terrain.IsWater(), "clearing mountain preserves water");
    terrain.antiquity_priority = low;
    terrain.defense_modifier = limit;
    Check(terrain.GetAntiquityPriority() == low && terrain.GetDefenseModifier() == limit,
          "signed terrain properties");
    terrain.hills = true;
    for (unsigned mask = 0; mask < 8; ++mask) {
        terrain.impassable = mask & 1;
        terrain.shallow_water = mask & 2;
        terrain.water = mask & 4;
        Check(terrain.IsImpassable() == terrain.impassable
            && terrain.IsShallowWater() == terrain.shallow_water
            && terrain.IsWater() == terrain.water, "independent terrain flags");
    }
    const auto& classes = terrain.GetTerrainClasses();
    terrain.classes = {4, 2, 4};
    Check(&classes == &terrain.classes && classes[1] == 2, "terrain class collection identity");
}

void CheckFeatureDefinition() {
    Feature feature{0x80000003u};
    feature.collection_index = 0xffffffffu;
    feature.name = "FEATURE_TEST";
    Check(feature.GetCollectionIndex() == 0xffffffffu && feature.GetTypeHash() == 0x80000003u
        && feature.GetFeatureTypeHash() == 0x80000003u, "feature index and shared type hash");
    Check(feature.GetTypeName() == feature.name.c_str()
        && feature.GetTypeName() == feature.GetFeatureType(), "feature type string storage");
    feature.SetFeatureType("FEATURE_NEW");
    Check(feature.name == "FEATURE_NEW" && feature.hash == c6::initialization::MakeHash("FEATURE_NEW"),
          "feature type updates hash");
    feature.SetFeatureType(nullptr);
    Check(feature.name.empty() && !feature.hash, "null clears feature type");
    feature.SetIsNaturalWonder(true);
    feature.SetIsDoubleAdjacentTerrainYield(true);
    Check(feature.IsNaturalWonder() && feature.IsDoubleAdjacentTerrainYield(), "distinct yield flags");
    feature.SetIsNaturalWonder(false);
    feature.SetIsDoubleAdjacentTerrainYield(false);
    Check(!feature.IsNaturalWonder() && !feature.IsDoubleAdjacentTerrainYield(), "clear both flags");
    GameCore::Definition::Feature_YieldChange row;
    feature.yield_changes = {nullptr, &row};
    Check(&feature.GetYieldChanges() == &feature.yield_changes && feature.GetYieldChanges()[1] == &row,
          "feature-specific yield rows");
    Check(feature.GetCustomPlacement() == nullptr, "absent placement");
    feature.custom_placement = "";
    Check(feature.GetCustomPlacement() && *feature.GetCustomPlacement() == 0, "empty placement");
    feature.custom_placement = "TestPlacement";
    Check(feature.GetCustomPlacement() == feature.custom_placement->c_str(), "placement storage");

    feature.antiquity_priority = limit;
    feature.danger_value = low;
    feature.defense_modifier = -9;
    feature.movement_change = -2;
    Check(feature.GetAntiquityPriority() == limit && feature.GetDangerValue() == low
        && feature.GetDefenseModifier() == -9 && feature.GetMovementChange() == -2,
          "signed feature properties");
    feature.max_distance_land = 18;
    feature.min_distance_land = -1;
    feature.min_distance_wonder = 5;
    feature.tiles = 3;
    Check(feature.GetMaxDistanceLand() == 18 && feature.GetMinDistanceLand() == -1
        && feature.GetMinDistanceNW() == 5 && feature.GetTiles() == 3, "feature placement limits");

    const std::array flags{&feature.coast, &feature.double_adjacent_terrain,
        &feature.follow_rules_in_wb, &feature.impassable, &feature.lake, &feature.natural_wonder,
        &feature.no_adjacent_features, &feature.no_coast, &feature.no_river, &feature.removable,
        &feature.requires_river, &feature.settlement};
    for (auto* flag : flags) {
        *flag = true;
        const std::array observed{feature.IsCoast(), feature.IsDoubleAdjacentTerrainYield(),
            feature.IsFollowRulesInWB(), feature.IsImpassable(), feature.IsLake(),
            feature.IsNaturalWonder(), feature.IsNoAdjacentFeatures(), feature.IsNoCoast(),
            feature.IsNoRiver(), feature.IsRemovable(), feature.IsRequiresRiver(),
            feature.IsSettlement()};
        for (std::size_t i = 0; i < flags.size(); ++i) {
            Check(observed[i] == *flags[i], "independent feature flags");
        }
        *flag = false;
    }

    Check(&feature.GetAdjacentFeatures() == &feature.adjacent_features
        && &feature.GetAdjacentTerrains() == &feature.adjacent_terrains
        && &feature.GetNotAdjacentTerrains() == &feature.not_adjacent_terrains
        && &feature.GetNotNearFeatures() == &feature.not_near_features
        && &feature.GetValidTerrains() == &feature.valid_terrains, "feature placement collections");
    feature.adjacent = {{-1, 0}, {3, -4}};
    feature.removal_yields = {{2, 19}};
    Check(&feature.GetAdjacentYields() == &feature.adjacent
        && &feature.GetFeatureRemoveCollection() == &feature.removal_yields,
          "feature yield collections");
    Check(!feature.GetRemoveTechReference(), "absent removal technology");
    const c6::research::Technology technology{17};
    feature.remove_tech = &technology;
    Check(feature.GetRemoveTechReference() == &technology, "resolved removal technology");
}

void CheckNamesAndPlayers() {
    const YieldTypes permuted{4, 1, 5, 0, 3, 2};
    Check(permuted.NameToYieldType(food) == 4 && permuted.NameToYieldType(production) == 1
        && permuted.NameToYieldType(gold) == 5 && permuted.NameToYieldType(science) == 0
        && permuted.NameToYieldType(culture) == 3 && permuted.NameToYieldType(faith) == 2
        && permuted.NameToYieldType(2) == -1, "six globals by hash");
    Fixture f;
    auto& p = f.rules.players;
    Check(!p.IsValidRange(-1) && p.IsValidRange(64) && !p.IsValidRange(65), "slot bounds");
    p.slots[64] = {2, nullptr};
    Check(p.IsValid(64) && !p.IsValid(1) && !p.IsValid(65), "player mapping");
    Check(p.GetValidPlayer(0) == &f.owner && !p.GetValidPlayer(64) && !p.GetValidPlayer(-1),
          "valid slot with null player");
    f.owner.terrain_work = {-1, 2};
    Check(!f.owner.GetTerrainWorkImpassable(0) && f.owner.GetTerrainWorkImpassable(1),
          "positive terrain work counts");
    Check(f.owner.GetRevealedResourceType(0) == -1, "missing resource layer");
    f.owner.revealed = {0xffff, 0x8000, 99};
    Check(f.owner.GetRevealedResourceType(1) == -32768 && f.owner.GetRevealedResourceType(2) == 99
        && f.owner.GetRevealedResourceType(-1) == 0, "short resource layer");
}

void CheckCachedPlot() {
    Fixture f;
    Check(Plot::IsFinalKindOf(0) && !Plot::IsFinalKindOf(0x49ec56a8)
        && !CachedPlot::IsFinalKindOf(0) && CachedPlot::IsFinalKindOf(0x49ec56a8),
        "live and cached final kinds");
    // A cached plot's index has no bearing on the live map. Resolve its location
    // through the horizontal seam, including for the owner and the appeal callback.
    CachedPlot cached{{f.index(0), {5, 2}}};
    f.neighbor(0).wonder = 0;
    f.plot.improvement = 0;
    f.defs.improvements[0].appeal_yield = food;
    f.defs.improvements[0].appeal_percent = 100;
    f.plot.appeal = 3;
    f.rules.features.changes[f.center.index] = {7};
    Check(f.rules.GetYield(cached, 0, 63) == 10 && f.rules.GetYield(cached, 0, -1, true) == 7,
        "cached query resolves owner and feature storage at live coordinates");
    f.plot.owner = -1;
    f.rules.unowned_appeal = [&](const c6::Map::Plot& plot) {
        Check(&plot == &f.center, "canonical map plot passed to appeal");
        return 4;
    };
    Check(f.rules.GetYield(cached, 0, -1) == 11, "cached plot uses live map after owner change");
    cached.plot.location = {0, -1};
    bool rejected = false;
    try {
        (void)f.rules.GetYield(cached, 0, -1);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    Check(rejected, "missing live plot is an invalid query input");
}

void CheckProperties() {
    Fixture f;
    for (std::uint16_t tag = 0; tag <= 23; ++tag) {
        Property value{tag, 0x12345678fffffffeULL};
        const bool accepted = tag == 1 || tag == 2 || tag == 3 || tag == 5 || tag == 20 || tag == 21;
        Check(value.AsInt() == (accepted ? -2 : 0)
            && value.AsUnsigned() == (accepted ? 0xfffffffeu : 0u), "scalar conversion uses low word");
        value.flags = 0x20000000;
        Check(value.AsInt() == 0 && value.AsUnsigned() == 0, "array conversions return zero");
    }
    auto& plot = f.plot;
    const auto instance = plot.GetImprovement();
    Check(!ImprovementInstance(nullptr).IsValid() && instance.IsValid() && instance.plot == &plot
        && instance.GetType() == -1, "improvement validity only needs an owner plot");
    plot.improvement = 1;
    Check(instance.GetType() == 1 && !instance.IsPillaged() && !instance.HasDirection(0)
        && instance.GetDirections() == 0, "improvement reads current plot");
    Check(plot.GetDynamicProperties().empty() && plot.GetDynamicProperties(99).empty()
        && instance.GetProperties().empty() && !plot.properties, "empty lookup has no allocation");
    auto root = std::make_shared<PropertyMap>();
    plot.properties = root;
    auto improvement = std::make_shared<PropertyMap>();
    auto values = std::make_shared<PropertyMap>();
    const auto result = [&] { return f.rules.GetYield(f.center, 2, -1); };
    Check(&plot.GetDynamicProperties(root_properties) == root.get()
        && result() == 0 && root->empty(), "root key and missing improvement");
    auto& outer = (*root)[improvement_properties];
    outer = {.type = 5, .entries = improvement};
    Check(instance.GetProperties().empty() && &instance.GetProperties() != improvement.get(),
        "noncontainer improvement tag");
    outer.type = 10;
    Check(&instance.GetProperties() == improvement.get() && result() == 0 && improvement->empty(),
        "empty improvement stays empty");
    (*improvement)[directions] = {3, 0x80000004u};
    Check(instance.GetDirections() == 0x80000004u && instance.HasDirection(2)
        && !instance.HasDirection(3) && instance.HasDirection(-1) && instance.HasDirection(34),
        "direction bit test masks the shift count");
    auto& changes = (*improvement)[yield_changes];
    changes.type = 10;
    Check(!changes.AsMap() && result() == 0, "null map payload");
    changes.entries = values;
    Check(changes.AsMap() == values.get() && result() == 0 && values->empty(),
        "missing yield lookup does not insert");
    (*values)[2] = {2, 99};
    (*values)[gold] = {21, 0x100000003ULL};
    Check(result() == 3 && f.rules.GetYield(f.center, 2, -1, true) == 0,
        "lookup by hash independent of declared rows and skipped for natural queries");
    outer.type = 22;
    Check(result() == 3, "alternate outer keyed container");
    changes.type = 22;
    Check(!changes.AsMap() && result() == 0, "inner container must be a map");
    changes.type = 10;
    (*values)[gold].flags = 0x20000000;
    Check(result() == 0, "array yield entry");
    (*values)[gold] = {2, 0xffffffffu};
    f.rules.features.changes[f.center.index] = {0, 0, low};
    Check(result() == limit, "signed property addition wraps");
    plot.pillaged = true;
    Check(instance.IsPillaged() && result() == low, "pillage suppresses property lookup");
}

void CheckVisibility() {
    Fixture f;
    auto& r = f.rules;
    auto& resource = f.defs.resources[0];
    resource.tech = resource.civic = 0;
    resource.changes = {std::nullopt, Change{-1, 99}, Change{1, 5}, Change{1, 88}};
    f.plot.resource = 0;
    Check(!r.IsResourceVisible(f.owner, -1) && !r.IsResourceVisible(f.owner, 999)
        && !r.IsResourceVisible(f.owner, 0), "unresolved and locked resources");
    f.tech_state.acquired[0] = true;
    Check(r.GetPlayerVisibleResource(f.owner, 0) == -1, "civic still required");
    f.civic_state.acquired[0] = true;
    Check(r.GetVisibleResource(f.owner, 0x4001) == 0x4001, "hash input kept");
    f.defs.conditions = {std::nullopt, Condition{0x4002, true}, Condition{0x4001, false}};
    Check(r.GetVisibleResource(0, 0) == 0, "both prerequisites met");
    f.defs.conditions.push_back(Condition{0x4001, true});
    Check(!r.IsResourceVisible(f.owner, 0) && r.GetVisibleResource(-1, 0) == 0
        && r.GetVisibleResource(1000, 0) == 0, "effect lock and observer bypass");
    Check(r.GetPlotYield(f.center, 1, 1000, true) == 0, "political owner overrides fallback");
    f.plot.owner = -1;
    r.local_observer = 0;
    Check(r.GetPlotYield(f.center, 1) == 0 && r.GetYield(f.center, 1, -1, true) == 5,
          "local observer and first resource row");
    Player suzerain;
    suzerain.unlocked = {true, false};
    r.players.slots[1] = {0, &suzerain};
    f.owner.suzerain = 1;
    Check(r.IsResourceVisible(f.owner, 0) && r.GetPlotYield(f.center, 1) == 5,
          "suzerain grant precedes condition");
}

void CheckBase() {
    Fixture f;
    auto& r = f.rules;
    auto& p = f.plot;
    Check(!p.IsWater(f.defs) && !p.IsNaturalWonder(f.defs), "missing definitions");
    for (auto i : {1, 15, 16}) {
        p.terrain = i;
        Check(p.IsWater(f.defs), "water shortcuts and definition");
    }
    p.terrain = 0;
    p.impassable = true;
    f.defs.terrain_changes = {{111, {food, 2}}, {111, {food, 9}}, {111, {faith, limit}}};
    Check(r.GetYield(f.center, 0, -1) == 0, "owner cannot work impassable");
    c6::initialization::Player live;
    live.terrain_work_impassable.resize(2);
    f.owner.terrain_work_source = &live.terrain_work_impassable;
    c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier grant;
    grant.Initialize({.terrain_type = 0, .ignore = true});
    grant.Apply(live);
    Check(r.GetYield(f.center, 0, -1) == 2, "live modifier grants access");
    grant.Remove(live);
    Check(r.GetYield(f.center, 0, -1) == 0, "removing modifier restores impassability");
    f.owner.terrain_work_source = nullptr;
    f.owner.terrain_work[0] = 1;
    Check(r.GetYield(f.center, 0, -1) == 2, "impassable allowed");
    p.owner = -1;
    Check(r.GetYield(f.center, 0, 0) == 0, "fallback cannot work impassable");
    p.impassable = false;
    p.wonder = 0;
    Check(r.GetYield(f.center, 0, 0) == 0, "even an unfinished wonder blocks");
    p.wonder = -1;
    f.neighbor(0).feature = f.neighbor(5).feature = 2;
    f.defs.features[2].adjacent = {{-1, 90}, {0, 1}, {0, 2}, {3, 3}};
    Check(r.GetYield(f.center, 0, -1, true) == 10 && r.GetYield(f.center, 5, -1) == -2,
          "single doubling across seam, every adjacent row and wrapping product");
    f.defs.feature_changes = {{222, {food, -3}}, {222, {food, 12}}, {223, {food, 1}}};
    p.feature = 0;
    Check(r.GetYield(f.center, 0, -1) == 7, "first matching feature row");
    p.feature = 1;
    Check(p.IsNaturalWonder(f.defs) && r.GetYield(f.center, 0, -1) == 7,
          "natural wonder clears terrain");
    r.features.fallback = {8, 2};
    r.features.changes[f.center.index] = {4};
    Check(r.features.GetPlotYield(-1, 1) == 2 && r.features.GetPlotYield(f.center.index, 1) == 0
        && r.features.GetPlotYield(f.center.index, -1) == 0, "sparse and index defaults");
    Check(r.GetYield(f.center, 0, -1) == 11, "stored feature yield");
    p.feature = -1;
    p.terrain = -1;
    Check(r.GetYield(f.center, 0, -1) == 10, "stored change without a current feature");
    DistrictState center{0};
    p.district = &center;
    PlotYieldData effects{{{0, -3}, {0, 6}, {1, 5}}};
    Check(effects.GetPlotYield(0) == -3 && effects.GetPlotYield(4) == 0, "first effect entry");
    p.effects = &effects;
    r.features.changes[f.center.index] = {-8};
    Check(p.IsCity(f.defs) && r.GetYield(f.center, 0, -1) == 5
        && r.GetYield(f.center, 1, -1) == 6 && r.GetYield(f.center, 0, -1, true) == -2,
          "center minima precede effects and neighbors");
}

void CheckDistricts() {
    Fixture f;
    auto& p = f.plot;
    auto& r = f.rules;
    Check(p.GetDistrictType() == -1 && !p.IsDistrictComplete() && !p.IsDistrictPillaged()
        && !p.IsCity(f.defs), "missing district");
    DistrictState district{1, false, true};
    p.district = &district;
    f.defs.districts[1].citizens = {std::nullopt, NamedChange{food, 1}, NamedChange{food, 3}};
    f.defs.buildings[0].citizens = {NamedChange{food, 4}, NamedChange{science, 3}};
    f.defs.buildings[1].citizens = {NamedChange{food, 20}};
    f.defs.buildings[2].citizens = {std::nullopt, NamedChange{food, -1}, NamedChange{food, 1}};
    f.buildings.SetBuildingLocation(0, f.center.index);
    f.buildings.SetBuildingLocation(1, f.index(1));
    f.buildings.SetBuildingLocation(2, f.center.index);
    f.buildings.entries[0].pillaged = true;
    std::vector<Index> found{123};
    Check(r.GetBuildingsAtLocation(f.buildings, f.center.index, found) == 2
        && found == std::vector<Index>{0, 2}, "location lookup clears output in definition order");
    Check(p.GetDistrictType() == 1 && p.IsDistrictPillaged() && r.GetYield(f.center, 0, 0) == 0,
          "unfinished district");
    district.complete = true;
    r.climate.droughts = {Drought{0, true, {f.center.index}}};
    Check(p.IsDistrictComplete() && r.GetYield(f.center, 0, 0) == 8
        && r.GetYield(f.center, 3, 0) == 3 && r.GetYield(f.center, 0, 0, true) == 0,
          "district and pillaged building citizen rows bypass drought");
    p.city_id = 8;
    Check(r.GetYield(f.center, 0, 0) == 4, "unresolved city skips buildings");
    p.district = nullptr;
    p.appeal = 3;
    auto& adjacent = f.neighbor(1);
    adjacent.district = &district;
    adjacent.owner = 0;
    adjacent.city_id = 7;
    f.defs.districts[1].adjacent = {{{4, 2}, 3, 7, 0x3002, true}, {{4, 4}, -2, 3, 0xffff, false},
        {{4, 8}, 4, 9, 0xffff, false}, {{4, 16}, 3, 3, 0x3003, false}};
    Check(r.GetYield(f.center, 4, 0) == 6 && r.GetYield(f.center, 4, 0, true) == 0,
          "inclusive appeal bounds, unknown and misplaced buildings");
    f.buildings.entries[1].pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 4, "adjacent building pillage matters");
    f.buildings.entries[1].pillaged = false;
    p.improvement = 0;
    p.pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 4, "pillaged improvement still blocks unimproved rule");
    p.owner = -1;
    Check(r.GetYield(f.center, 4, 0) == 0, "same-owner guard before unowned appeal");
}

void CheckDrought() {
    Fixture f;
    auto& r = f.rules;
    auto& city = r.cities[0];
    r.climate.droughts = {std::nullopt, Drought{1, false, {f.center.index}},
        Drought{2, true, {f.center.index}}, Drought{3, true, {f.center.index}}};
    Check(r.climate.GetActiveDroughtTypeAtPlot(f.center.index) == 2
        && r.climate.GetActiveDroughtTypeAtPlot(7) == -1, "first active drought");
    r.features.fallback = {low, -1};
    Check(r.GetYield(f.center, 0, 0, true) == limit && r.GetYield(f.center, 1, 0) == -1,
          "even natural food wraps before the drought clamp");
    r.features.fallback = {-3};
    Check(r.GetYield(f.center, 0, 0) == 0, "drought clamps negative");
    r.features.fallback = {3};
    f.defs.districts[1].replaced_by = {-1, 2};
    Check(f.defs.AreSameOrReplacement(2, 1) && f.defs.AreSameOrReplacement(1, 2)
        && f.defs.AreSameOrReplacement(0, 0) && !f.defs.AreSameOrReplacement(1, -1),
          "symmetric direct replacements");
    DistrictState dam{2, false, true};
    city.districts = {nullptr, &dam};
    Check(!city.HasDistrict(f.defs, 2, false, true), "missing instance terminates district lookup");
    city.districts = {&dam};
    Check(city.HasDistrict(f.defs, 0x1001, false, true) && !city.HasDistrict(f.defs, 1, false, false)
        && !city.HasDistrict(f.defs, 1, true, true), "district completion and replacement flags");
    f.defs.district_xp2 = {{0x1001, true}};
    Check(!r.HasDroughtPrevention(city) && r.GetYield(f.center, 0, 0) == 2, "incomplete dam");
    dam.complete = true;
    Check(r.HasDroughtPrevention(city) && r.GetYield(f.center, 0, 0, true) == 3,
          "completed pillaged replacement district prevents drought");
    city.districts.clear();
    f.defs.improvement_xp2 = {{0x2001, true}};
    city.plots = {-1, f.index(1)};
    auto& neighbor = f.neighbor(1);
    neighbor.improvement = 0;
    neighbor.city_id = 7;
    neighbor.owner = 0;
    neighbor.pillaged = true;
    Check(!r.HasDroughtPrevention(city), "pillaged improvement");
    neighbor.pillaged = false;
    Check(r.HasDroughtPrevention(city), "present city improvement");
    neighbor.owner = 1;
    Check(!r.HasDroughtPrevention(city), "owning city must resolve");
    r.cities.push_back({{1, 7}});
    Check(r.HasDroughtPrevention(r.cities[0]), "native city ID comparison omits owner");
}

void CheckLateBonuses() {
    Fixture f;
    auto& r = f.rules;
    f.plot.resource = 0;
    f.defs.conditions = {Condition{0x4001, true}};
    f.defs.great_person_classes = {0, 1};
    f.owner.resource_modifiers = {{3, 0, 0, 3}, {3, 0, 0, -1}, {3, 0, 1, 8}, {3, 1, 0, -2}};
    GreatPeople people{{{0, 0}, {1, 0}, {0, 1}, {0, 0}}};
    Check(people.CountPeopleReceivedByPlayer(0, 0) == 2 && people.CountPeopleReceivedByPlayer(-1, 0) == 3,
          "timeline by class and player");
    Check(f.owner.GetYieldChangePerEarnedGreatPersonClassOnResource(3, 0, 0) == 2
        && r.CalculateYieldChangePerEarnedGreatPersonClassOnResource(0, 3, 0) == 0,
          "summed class modifiers without a game");
    r.great_people = &people;
    Check(r.CalculateYieldChangePerEarnedGreatPersonClassOnResource(0, 3, 0) == 4
        && r.GetYield(f.center, 3, -1) == 4, "positive classes on raw, hidden resource");
    River river{2, {}, {{1, 1, 1}, {4, 1, 0}, {9, 1, 1}}};
    f.plot.floodplain_river = &river;
    Check(river.GetFloods(-2) == 3 && river.GetFloods(1) == 2 && river.GetFloods(8) == 0,
          "negative severity selects all floods");
    f.plot.terrain = 0;
    f.plot.improvement = 0;
    f.neighbor(2).terrain = 1;
    f.neighbor(2).owner = 0;
    f.neighbor(2).improvement = 1;
    f.neighbor(2).pillaged = true;
    f.neighbor(1).improvement = 1;
    f.defs.terrain_class_count = 4;
    f.defs.terrains[0].classes = {0, 0, 2};
    f.defs.terrains[1].classes = {1, 2};
    r.cities.push_back({{0, 8}, f.index(2)});
    r.cities.push_back({{0, 9}, -1});
    Check(r.GetNumDifferentTerrainTypesForCities(0) == 3
        && r.GetNumDifferentTerrainTypesForCities(1) == 0, "distinct terrain classes across centers");
    auto& city = r.cities[0];
    city.per_flood = {0, 0, 0, 2};
    city.terrain_modifiers = {{0, 1, {3, 1}}, {0, 1, {3, -4}}, {0, 0, {3, 17}}, {0, 1, {2, 9}}};
    city.class_modifiers = {{0, {3, 1}}, {0, {3, 2}}, {1, {3, 11}}};
    Check(city.GetYieldPerFlood(3) == 2 && city.GetYieldPerFlood(8) == 0, "per flood index list");
    Check(city.HasCityTerrainAdjacentImprovementModifier(0, 3)
        && !city.HasCityTerrainAdjacentImprovementModifier(1, 3)
        && city.GetCityTerrainAdjacentImprovementModifier(0, 1, 3) == -768,
          "terrain precheck and matching Q8 rows");
    Check(city.GetYieldPerTerrainClassCitiesImprovement(3, 0) == 3
        && city.GetYieldPerTerrainClassCitiesImprovement(4, 0) == 0, "whole class modifiers");
    Check(r.GetYield(f.center, 3, 1000) == 16 && r.GetYield(f.center, 3, 0, true) == 0,
          "4 people + 6 flood - 3 pillaged same-owner neighbor + 9 terrain classes");
    city.per_flood[3] = limit;
    city.class_modifiers = {{0, {3, limit}}};
    Check(r.GetYield(f.center, 3, 0) == -5, "wrapping flood and class products");
}

void CheckBonuses() {
    Fixture f;
    auto& r = f.rules;
    auto& d = f.defs;
    Check(d.NormalizeYields(-257, 2) == -129 && d.NormalizeYields(256, -1) == 0
        && d.NormalizeYields(256, 1, 12 * 256) == 2560
        && d.NormalizeYields(256, 1, -128) == 128, "normalization and upper bonus cap");
    d.yields[3].default_value = -0.1f;
    Check(d.NormalizeYields(256, 3) == -26, "negative fractional weight");
    d.improvements[1].hash = d.improvements[0].hash;
    d.improvements[0].bonuses = {Bonus{{0, 100}, 0, 0}};
    d.improvements[1].bonuses = {std::nullopt, Bonus{{-1, 10}, 0, 0}, Bonus{{1, 20}, 0, 0},
        Bonus{{0, 3}, 0, 0}, Bonus{{0, 4}, 0}, Bonus{{0, -1}, -1, 0}, Bonus{{0, 11}, 1, 1}};
    f.tech_state.acquired[0] = f.civic_state.acquired[0] = true;
    Check(r.GetPlayerBonusTechYieldFrom(0, 0x2001, 0) == 7 * 256
        && r.GetPlayerBonusTechYieldFrom(0, 0, 0) == 100 * 256
        && r.GetPlayerBonusTechYieldFrom(-1, 0, 0) == 0, "tech duplicate hash and direct index");
    Check(r.GetPlayerBonusCivicYieldFrom(0, 0x2001, 0) == 2 * 256
        && r.GetPlayerBonusCivicYieldFrom(0, 123, 0) == 0
        && r.GetPlayerBonusCivicYieldFrom(1, 1, 0) == 0, "civic rows and missing player");
    auto& type = d.improvements[1];
    type.changes = {{0, 2}, {0, 5}, {2, 3}};
    Check(r.GetPlayerYieldFrom(0, 0x2001, 0, &f.center) == 0
        && r.GetPlayerYieldFrom(0, 1, 0, &f.center) == 11
        && r.GetPlayerYieldFrom(0, 1, -1, &f.center) == 8
        && r.GetPlayerYieldFrom(-1, 1, 0, nullptr) == 2, "At, first match, normalization and no player");
    Check(r.GetYieldFrom(1, 0, &f.center) == 11 && r.GetYieldFrom(-1, 0, &f.center) == 0
        && r.GetYieldFrom(1, 0, nullptr) == 0, "political owner wrapper");
    f.plot.improvement = 1;
    Check(r.GetYield(f.center, 1, 0) == 0, "no improvement bonus without declared yield");
    type.changes.push_back({1, 0});
    Check(r.GetYield(f.center, 1, 0) == 40, "both prerequisite paths for zero base");
    type.changes[0].amount = 8388607;
    Check(r.GetYieldFrom(1, 0, &f.center) == -8388600, "fixed point sum wraps");
    f.plot.owner = -1;
    Check(r.GetYieldFrom(1, 0, &f.center) == 0 && r.GetYield(f.center, 0, 0) == 0,
          "fallback never substituted for improvement owner");
    type.appeal_yield = culture;
    type.appeal_percent = 75;
    auto values = std::make_shared<PropertyMap>();
    (*values)[culture] = {2, 2};
    auto improvement = std::make_shared<PropertyMap>();
    (*improvement)[yield_changes] = {.type = 10, .entries = values};
    auto root = std::make_shared<PropertyMap>();
    (*root)[improvement_properties] = {.type = 10, .entries = improvement};
    f.plot.properties = root;
    bool missing_appeal = false;
    try {
        (void)r.GetYield(f.center, 4, 0);
    } catch (const std::invalid_argument&) {
        missing_appeal = true;
    }
    Check(missing_appeal && r.GetYield(f.center, 4, 0, true) == 0,
          "missing appeal is required only on the reached path");
    int calls = 0;
    r.unowned_appeal = [&](const c6::Map::Plot& plot) {
        Check(&plot == &f.center, "appeal input");
        ++calls;
        return -5;
    };
    Check(r.GetAppeal(f.center) == -5 && r.GetYield(f.center, 4, 0) == -1 && calls == 2,
          "unowned appeal truncates toward zero before property");
    f.plot.owner = 0;
    f.plot.appeal = -1;
    type.appeal_percent = -838860800;
    Check(r.GetAppeal(f.center) == -1 && r.GetYield(f.center, 4, 0) == -8388606 && calls == 2,
          "owned cache and fixed point conversion wrap");
    f.plot.appeal = 2;
    type.appeal_percent = limit;
    Check(r.GetYield(f.center, 4, 0) == 2, "appeal multiply wraps before signed division");
    f.plot.pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 0, "pillaged improvement skips properties and appeal");
}

void CheckAdjacency() {
    Fixture f;
    auto& r = f.rules;
    Adjacency row{"coast", {2, 1}};
    row.civic = row.tech = 0;
    row.obsolete_civic = row.obsolete_tech = 1;
    Check(!r.IsBonusValid(0, nullptr) && !r.IsBonusValid(0, &row), "unmet civic");
    f.civic_state.acquired[0] = true;
    Check(!r.IsBonusValid(0, &row), "unmet technology");
    f.tech_state.acquired[0] = true;
    f.civic_state.acquired[1] = true;
    Check(!r.IsBonusValid(0, &row), "obsolete civic");
    f.civic_state.acquired[1] = false;
    f.tech_state.acquired[1] = true;
    Check(!r.IsBonusValid(0, &row), "obsolete technology");
    f.tech_state.acquired[1] = false;
    f.defs.excluded = {{"else", 2}, {"coast", 1}};
    Check(!r.IsBonusValid(0, &row), "missing configured civilization");
    f.owner.civilization_traits = {2};
    f.owner.leader_traits = {1};
    Check(!r.IsBonusValid(0, &row), "excluded leader");
    f.owner.leader_traits = {2};
    f.owner.civilization_traits = {1};
    Check(!r.IsBonusValid(0, &row), "excluded civilization");
    f.owner.civilization_traits = {2};
    Check(r.IsBonusValid(0, &row), "eligible bonus");
    f.owner.revealed.emplace(25, 0xffff);
    f.owner.revealed->at(f.index(0)) = 0;
    f.owner.revealed->at(f.index(1)) = 1;
    f.neighbor(0).terrain = f.neighbor(1).terrain = 1;
    f.neighbor(0).feature = 1;
    f.neighbor(0).wonder = 1;
    f.neighbor(0).owner = 0;
    f.neighbor(0).city_id = 7;
    Check(!r.IsWonderComplete(f.neighbor(0)), "missing wonder building");
    f.buildings.SetBuildingLocation(1, f.index(0));
    Check(r.IsWonderComplete(f.neighbor(0)), "complete wonder by building ownership");
    f.plot.river = true;
    row.self = row.river = row.sea_resource = row.resource = row.wonder = row.natural_wonder = true;
    row.resource_class = "bonus";
    row.feature = row.terrain = 1;
    std::vector<Index> tiles{-1};
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, {}, &tiles) == 10
        && tiles == std::vector<Index>{-1, f.center.index, f.index(0), f.index(1)},
          "self, river, overlapping matches, artifact exclusion and tile order");
    row.tiles_required = 3;
    row.change.amount = -1;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == -4
        && r.GetPlayerYieldFrom(0, &row, -1, &f.center) == 0
        && r.GetPlayerYieldFrom(0, &row, 3, &f.center) == 0, "signed Q8 division before AsInt");
    row = {"district", {2, 1}};
    row.other_district = true;
    row.district = 1;
    DistrictState district{1, true};
    f.neighbor(2).district = &district;
    f.neighbor(3).district = &district;
    f.neighbor(2).owner = 0;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 3, "specific district ignores owner");
    f.defs.districts[1].internal_only = true;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 2, "internal-only excludes generic district");
    district.pillaged = true;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 0, "pillaged real districts");
    const MapChange changes[]{{f.index(2), 1}, {f.index(3), 0}, {f.index(3), 1}, {f.index(4), 1}};
    const auto& target = *r.map.GetPlot(f.index(3));
    Check(!changes[0].MatchesOtherDistrictPlot(target) && changes[1].MatchesOtherDistrictPlot(target),
          "generic district predicate ignores district type");
    Check(changes[1].MatchesSpecificDistrictPlot(target) && !changes[3].MatchesSpecificDistrictPlot(target),
          "specific district predicate compares only the plot");
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, changes) == 3, "first change per plot");
    f.neighbor(5).improvement = 0;
    f.neighbor(5).pillaged = true;
    row = {"farm", {2, 5}};
    row.improvement = 0;
    tiles.clear();
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, {}, &tiles) == 0
        && tiles == std::vector<Index>{f.index(5)}, "pillaged tile included without yield");
    f.neighbor(5).pillaged = false;
    f.defs.adjacency = {row};
    f.defs.improvements[1].adjacency = {{0, 7}, {0, 7}, {-1, 8}};
    f.defs.improvements[1].changes = {{2, 1}};
    f.plot.improvement = 1;
    Check(r.GetPlayerBonusYieldFromModifiers(1, f.center, 2) == 0, "no game effects");
    std::string order;
    PlotYieldData data{{{2, -2}}};
    PlotEffects effects{
        [&](const c6::Map::Plot& plot, const CityState* city, Index type) {
            Check(plot.index == f.center.index && city == &r.cities[0] && type == 1, "effect arguments");
            order += 'a';
            return 9;
        },
        [&](Hash handle) -> const PlotYieldData& {
            Check(handle == 9, "effect lookup");
            order += 'g';
            return data;
        },
        [&](Hash handle) {
            Check(handle == 9, "effect removal");
            order += 'r';
        }};
    r.effects = &effects;
    Check(r.GetYield(f.center, 2, 0) == 11 && order.empty(), "duplicate adjacency, null output");
    Check(r.GetPlayerBonusYieldFromModifiers(1, f.center, 2) == -512 && order == "agr",
          "temporary effect lifetime");
    std::vector<Contribution> contributions;
    Check(r.GetYieldFrom(1, 2, &f.center, &contributions) == 9 && order == "agragr"
        && contributions.size() == 2 && contributions[1].id == 7
        && contributions[1].tiles == tiles, "contribution order and modifier branch");
}

void CheckGranary() {
    const c6::Map map{44, 26, true, false};
    Definitions defs{types};
    defs.terrains = {{111}, {112}};
    defs.terrain_changes = {{111, {food, 1}}, {112, {food, 2}}, {112, {production, 1}}};
    defs.districts = {{city_center}};
    Rules rules{map, defs};
    Player owner;
    rules.players.slots[0] = {0, &owner};
    DistrictState center{0, true};
    const Index indices[]{502, 503, 501};
    c6::WorkerPlot plots[3]{};
    for (Index i = 0; i < 3; ++i) {
        auto& plot = rules.plots[indices[i]];
        plot.terrain = i == 0 ? 0 : 1;
        plot.owner = 0;
        plot.city_id = 9;
        plots[i].owner = 0;
        plots[i].location = map.GetPlotXY(indices[i]);
    }
    rules.plots[502].district = &center;
    const WorkerQuery query{rules, plots};
    const c6::WorkerYield yields[]{{0}, {1}, {2}, {3}, {4}, {5}};
    c6::City city{1, 3839};
    c6::CityCitizens citizens;
    citizens.plots.resize(3);
    constexpr c6::Economic standard{100};
    c6::GrowthBuilding buildings[]{{.housing = 1, .entertainment = 2, .present = true},
        {.housing = 2, .food = {.base = 1}}};
    c6::GrowthSources sources{buildings};
    sources.housing.fresh_water = true;
    std::array<Index, 3> plot_food{};
    sources.food.plot_food = plot_food;
    const auto resolve = [&] {
        for (Index i = 0; i < 3; ++i) {
            plot_food[i] = query(i, types.food, 0);
        }
        return c6::CityGrowth::ResolveInputs(city, sources, citizens, standard);
    };
    const c6::WorkerInputs inputs{.city = {0, 9}, .plots = plots, .yields = yields,
        .food_surplus_q8 = [&] {
            return c6::CityGrowth::GetFoodSurplus(city, resolve().food_yield_q8, standard);
        }, .get_yield = query};
    citizens.DoFoundCity(city, inputs);
    Check(query(-1, 0, 0) == 0 && query(0, 1, -1) == 1 && query(2, 0, 0) == 2
        && citizens.GetPlotIndexWorkers(1) == 1 && citizens.GetPlotIndexWorkers(2) == 0,
          "first city index wins tie even though its map index is higher");
    Check(resolve().food_yield_q8 == 1024 && resolve().housing == 6, "initial Granary fixture");
    buildings[1].present = true;
    const c6::PopulationEffects effects{citizens, inputs};
    const auto first = resolve();
    Check(first.food_yield_q8 == 1280 && first.housing == 8, "completed Granary");
    c6::CityGrowth::DoCityGrowth(city, first, standard, &effects);
    Check(city.population == 2 && city.growth.GetFood() == 767 && citizens.GetPlotIndexWorkers(2) == 1
        && resolve().food_yield_q8 == 1792, "callback resolves second plot from live yields");
    c6::CityGrowth::DoCityGrowth(city, resolve(), standard, &effects);
    Check(city.growth.GetFood() == 1535, "Granary second activation");
}

} // namespace

int main() {
    try {
        CheckResourceIndex();
        CheckResourceDefinition();
        CheckPlotYieldData();
        CheckBoundDefinitions();
        CheckTerrainDefinition();
        CheckFeatureDefinition();
        CheckNamesAndPlayers();
        CheckCachedPlot();
        CheckProperties();
        CheckVisibility();
        CheckBase();
        CheckDistricts();
        CheckDrought();
        CheckLateBonuses();
        CheckBonuses();
        CheckAdjacency();
        CheckGranary();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::AI::ValueManager
// XP2 test 0x21c2ee0
void test_0x21c2ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c2ee0";
}
// XP2 test 0x21c31b0
void test_0x21c31b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c31b0";
}
// XP2 test 0x21c7290
void test_0x21c7290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c7290";
}
// XP2 test 0x21c9530
void test_0x21c9530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c9530";
}
// XP2 test 0x21ca190
void test_0x21ca190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ca190";
}
// XP2 test 0x21ca260
void test_0x21ca260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ca260";
}
// XP2 test 0x21ccc80
void test_0x21ccc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ccc80";
}
// XP2 test 0x21cd4b0
void test_0x21cd4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cd4b0";
}
// XP2 test 0x21cf6a0
void test_0x21cf6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cf6a0";
}
// XP2 test 0x21cfab0
void test_0x21cfab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cfab0";
}
// XP2 test 0x21d0010
void test_0x21d0010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0010";
}
// XP2 test 0x21c7f90
void test_0x21c7f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c7f90";
}
// XP2 test 0x21d0270
void test_0x21d0270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0270";
}
// XP2 test 0x21d0b10
void test_0x21d0b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0b10";
}
// XP2 test 0x21cbfd0
void test_0x21cbfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cbfd0";
}
// XP2 test 0x21d0d00
void test_0x21d0d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0d00";
}
// XP2 test 0x21d0ec0
void test_0x21d0ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0ec0";
}
// XP2 test 0x21d2130
void test_0x21d2130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d2130";
}
// XP2 test 0x21c5840
void test_0x21c5840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c5840";
}
// XP2 test 0x21cf190
void test_0x21cf190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cf190";
}
// XP2 test 0x21ce800
void test_0x21ce800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ce800";
}
// XP2 test 0x21d35e0
void test_0x21d35e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d35e0";
}
// XP2 test 0x21c4a50
void test_0x21c4a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c4a50";
}
// XP2 test 0x21cd260
void test_0x21cd260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cd260";
}
// XP2 test 0x21c4bf0
void test_0x21c4bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c4bf0";
}
// XP2 test 0x21ca0b0
void test_0x21ca0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ca0b0";
}
// XP2 test 0x21c8a90
void test_0x21c8a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c8a90";
}
// XP2 test 0x21c6b00
void test_0x21c6b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c6b00";
}
// XP2 test 0x21c4f40
void test_0x21c4f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c4f40";
}
// XP2 test 0x21c53f0
void test_0x21c53f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c53f0";
}
// XP2 test 0x21cf260
void test_0x21cf260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21cf260";
}
// XP2 test 0x21c7040
void test_0x21c7040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c7040";
}
// XP2 test 0x21d3750
void test_0x21d3750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d3750";
}
// XP2 test 0x21d2470
void test_0x21d2470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d2470";
}
// XP2 test 0x21d3790
void test_0x21d3790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d3790";
}
// XP2 test 0x21d2640
void test_0x21d2640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d2640";
}
// XP2 test 0x21d2860
void test_0x21d2860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d2860";
}
// XP2 test 0x21d2950
void test_0x21d2950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d2950";
}
// XP2 test 0x21d3220
void test_0x21d3220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d3220";
}
// XP2 test 0x21d3430
void test_0x21d3430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d3430";
}
// XP2 test 0x21c77d0
void test_0x21c77d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c77d0";
}
// XP2 test 0x21c7c50
void test_0x21c7c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c7c50";
}
// XP2 test 0x21c3030
void test_0x21c3030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c3030";
}
// XP2 test 0x21d3720
void test_0x21d3720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d3720";
}
// XP2 test 0x21d0a00
void test_0x21d0a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d0a00";
}
// XP2 test 0x21c71b0
void test_0x21c71b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c71b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Plot::Instance
// XP2 test 0x27f7df0
void test_0x27f7df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7df0";
}
// XP2 test 0x27f7e20
void test_0x27f7e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7e20";
}
// XP2 test 0x27f7e50
void test_0x27f7e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7e50";
}
// XP2 test 0x27f7e70
void test_0x27f7e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7e70";
}
// XP2 test 0x27f8c90
void test_0x27f8c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8c90";
}
// XP2 test 0x27f8ca0
void test_0x27f8ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8ca0";
}
// XP2 test 0x27f8cb0
void test_0x27f8cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8cb0";
}
// XP2 test 0x27f8b30
void test_0x27f8b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8b30";
}
// XP2 test 0x27f8b40
void test_0x27f8b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8b40";
}
// XP2 test 0x27f8b90
void test_0x27f8b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8b90";
}
// XP2 test 0x27f8bd0
void test_0x27f8bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8bd0";
}
// XP2 test 0x27f8be0
void test_0x27f8be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8be0";
}
// XP2 test 0x27f7e90
void test_0x27f7e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7e90";
}
// XP2 test 0x27f81c0
void test_0x27f81c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f81c0";
}
// XP2 test 0x27f8250
void test_0x27f8250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8250";
}
// XP2 test 0x27f82e0
void test_0x27f82e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f82e0";
}
// XP2 test 0x27f8460
void test_0x27f8460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8460";
}
// XP2 test 0x2cc9c40
void test_0x2cc9c40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cc9c40";
}
// XP2 test 0x27f8c60
void test_0x27f8c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8c60";
}
// XP2 test 0x27993a0
void test_0x27993a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27993a0";
}
// XP2 test 0x27f8c70
void test_0x27f8c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8c70";
}
// XP2 test 0x27f8bf0
void test_0x27f8bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8bf0";
}
// XP2 test 0x27f8c10
void test_0x27f8c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8c10";
}
// XP2 test 0x27f8300
void test_0x27f8300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8300";
}
// XP2 test 0x27f8440
void test_0x27f8440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8440";
}
// XP2 test 0x27f8670
void test_0x27f8670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8670";
}
// XP2 test 0x27f7f40
void test_0x27f7f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f7f40";
}
// XP2 test 0x27f8040
void test_0x27f8040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8040";
}
// XP2 test 0x27f8470
void test_0x27f8470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8470";
}
// XP2 test 0x27f80f0
void test_0x27f80f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f80f0";
}
// XP2 test 0x27f8a40
void test_0x27f8a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8a40";
}
// XP2 test 0x27f8890
void test_0x27f8890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8890";
}
// XP2 test 0x27f8990
void test_0x27f8990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8990";
}
// XP2 test 0x27f8690
void test_0x27f8690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8690";
}
// XP2 test 0x27f8a60
void test_0x27f8a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8a60";
}
// XP2 test 0x27f8b60
void test_0x27f8b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8b60";
}
// XP2 test 0x27f8b80
void test_0x27f8b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f8b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature
// XP2 test 0x2233700
void test_0x2233700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233700";
}
// XP2 test 0x227bce0
void test_0x227bce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227bce0";
}
// XP2 test 0x227bdd0
void test_0x227bdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227bdd0";
}
// XP2 test 0x2281fe0
void test_0x2281fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2281fe0";
}
// XP2 test 0x22338a0
void test_0x22338a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22338a0";
}
// XP2 test 0x22cac00
void test_0x22cac00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22cac00";
}
// XP2 test 0x21f8940
void test_0x21f8940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8940";
}
// XP2 test 0x22338b0
void test_0x22338b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22338b0";
}
// XP2 test 0x22338d0
void test_0x22338d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22338d0";
}
// XP2 test 0x22338f0
void test_0x22338f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22338f0";
}
// XP2 test 0x2233900
void test_0x2233900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233900";
}
// XP2 test 0x2233910
void test_0x2233910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233910";
}
// XP2 test 0x21f89c0
void test_0x21f89c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f89c0";
}
// XP2 test 0x2233930
void test_0x2233930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233930";
}
// XP2 test 0x2233940
void test_0x2233940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233940";
}
// XP2 test 0x21f8a20
void test_0x21f8a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8a20";
}
// XP2 test 0x2233970
void test_0x2233970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233970";
}
// XP2 test 0x2233990
void test_0x2233990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233990";
}
// XP2 test 0x22339b0
void test_0x22339b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22339b0";
}
// XP2 test 0x22339d0
void test_0x22339d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22339d0";
}
// XP2 test 0x22339f0
void test_0x22339f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22339f0";
}
// XP2 test 0x2233a00
void test_0x2233a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a00";
}
// XP2 test 0x2233a10
void test_0x2233a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a10";
}
// XP2 test 0x2233a20
void test_0x2233a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a20";
}
// XP2 test 0x285fc90
void test_0x285fc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285fc90";
}
// XP2 test 0x21f8ac0
void test_0x21f8ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8ac0";
}
// XP2 test 0x2233a50
void test_0x2233a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a50";
}
// XP2 test 0x2233a70
void test_0x2233a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a70";
}
// XP2 test 0x2233a90
void test_0x2233a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233a90";
}
// XP2 test 0x2233ab0
void test_0x2233ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233ab0";
}
// XP2 test 0x2233ad0
void test_0x2233ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233ad0";
}
// XP2 test 0x2233af0
void test_0x2233af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233af0";
}
// XP2 test 0x21f8ae0
void test_0x21f8ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8ae0";
}
// XP2 test 0x21f8b50
void test_0x21f8b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8b50";
}
// XP2 test 0x2233b10
void test_0x2233b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233b10";
}
// XP2 test 0x21f8bc0
void test_0x21f8bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f8bc0";
}
// XP2 test 0x2233b30
void test_0x2233b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233b30";
}
// XP2 test 0x2233b50
void test_0x2233b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233b50";
}
// XP2 test 0x2233b70
void test_0x2233b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233b70";
}
// XP2 test 0x2233b80
void test_0x2233b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2233b80";
}
// XP2 test 0x22929d0
void test_0x22929d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22929d0";
}
// XP2 test 0x2292a00
void test_0x2292a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2292a00";
}
// XP2 test 0x2292a30
void test_0x2292a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2292a30";
}
// XP2 test 0x2292d20
void test_0x2292d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2292d20";
}
// XP2 test 0x22930a0
void test_0x22930a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22930a0";
}
// XP2 test 0x2293160
void test_0x2293160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293160";
}
// XP2 test 0x2293190
void test_0x2293190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293190";
}
// XP2 test 0x22931c0
void test_0x22931c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22931c0";
}
// XP2 test 0x22931f0
void test_0x22931f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22931f0";
}
// XP2 test 0x22934e0
void test_0x22934e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22934e0";
}
// XP2 test 0x22935a0
void test_0x22935a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22935a0";
}
// XP2 test 0x2293890
void test_0x2293890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293890";
}
// XP2 test 0x231bf00
void test_0x231bf00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231bf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource
// XP2 test 0x226b500
void test_0x226b500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b500";
}
// XP2 test 0x227fb50
void test_0x227fb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227fb50";
}
// XP2 test 0x227fc10
void test_0x227fc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227fc10";
}
// XP2 test 0x2283780
void test_0x2283780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2283780";
}
// XP2 test 0x226b640
void test_0x226b640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b640";
}
// XP2 test 0x22fccb0
void test_0x22fccb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fccb0";
}
// XP2 test 0x226b650
void test_0x226b650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b650";
}
// XP2 test 0x226b660
void test_0x226b660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b660";
}
// XP2 test 0x226b690
void test_0x226b690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b690";
}
// XP2 test 0x264cae0
void test_0x264cae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x264cae0";
}
// XP2 test 0x2215160
void test_0x2215160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2215160";
}
// XP2 test 0x226b6a0
void test_0x226b6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b6a0";
}
// XP2 test 0x226b6b0
void test_0x226b6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b6b0";
}
// XP2 test 0x226b6c0
void test_0x226b6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b6c0";
}
// XP2 test 0x231fb50
void test_0x231fb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fb50";
}
// XP2 test 0x231fc10
void test_0x231fc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fc10";
}
// XP2 test 0x231fc40
void test_0x231fc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fc40";
}
// XP2 test 0x21d68a0
void test_0x21d68a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d68a0";
}
// XP2 test 0x231fcd0
void test_0x231fcd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fcd0";
}
// XP2 test 0x231fd00
void test_0x231fd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fd00";
}
// XP2 test 0x20dff10
void test_0x20dff10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20dff10";
}
// XP2 test 0x231fd30
void test_0x231fd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231fd30";
}
// XP2 test 0x2320020
void test_0x2320020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320020";
}
// XP2 test 0x23200e0
void test_0x23200e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23200e0";
}
// XP2 test 0x23203d0
void test_0x23203d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23203d0";
}
// XP2 test 0x231dd80
void test_0x231dd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ValidFeature
// XP2 test 0x226cf20
void test_0x226cf20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226cf20";
}
// XP2 test 0x227ff30
void test_0x227ff30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227ff30";
}
// XP2 test 0x227ff60
void test_0x227ff60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227ff60";
}
// XP2 test 0x226cf80
void test_0x226cf80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226cf80";
}
// XP2 test 0x22ff3f0
void test_0x22ff3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22ff3f0";
}
// XP2 test 0x2216620
void test_0x2216620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216620";
}
// XP2 test 0x2216640
void test_0x2216640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216640";
}
// XP2 test 0x231df80
void test_0x231df80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231df80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain
// XP2 test 0x2271ee0
void test_0x2271ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271ee0";
}
// XP2 test 0x2280d00
void test_0x2280d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280d00";
}
// XP2 test 0x2280d70
void test_0x2280d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280d70";
}
// XP2 test 0x22821c0
void test_0x22821c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22821c0";
}
// XP2 test 0x2271f70
void test_0x2271f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271f70";
}
// XP2 test 0x230b4b0
void test_0x230b4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230b4b0";
}
// XP2 test 0x2271f80
void test_0x2271f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271f80";
}
// XP2 test 0x2271f90
void test_0x2271f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271f90";
}
// XP2 test 0x2271fa0
void test_0x2271fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271fa0";
}
// XP2 test 0x2271fb0
void test_0x2271fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271fb0";
}
// XP2 test 0x2271fc0
void test_0x2271fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271fc0";
}
// XP2 test 0x2271fd0
void test_0x2271fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271fd0";
}
// XP2 test 0x2271ff0
void test_0x2271ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2271ff0";
}
// XP2 test 0x295ba70
void test_0x295ba70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295ba70";
}
// XP2 test 0x2219be0
void test_0x2219be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219be0";
}
// XP2 test 0x2272000
void test_0x2272000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272000";
}
// XP2 test 0x2272010
void test_0x2272010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272010";
}
// XP2 test 0x2272020
void test_0x2272020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272020";
}
// XP2 test 0x2272030
void test_0x2272030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272030";
}
// XP2 test 0x2322840
void test_0x2322840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322840";
}
// XP2 test 0x2194cd0
void test_0x2194cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2194cd0";
}
// XP2 test 0x2322b20
void test_0x2322b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322b20";
}
// XP2 test 0x2322be0
void test_0x2322be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322be0";
}
// XP2 test 0x2322ed0
void test_0x2322ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322ed0";
}
// XP2 test 0x23231f0
void test_0x23231f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23231f0";
}
// XP2 test 0x231e980
void test_0x231e980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Instance
// XP2 test 0x2a3e760
void test_0x2a3e760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e760";
}
// XP2 test 0x2a3e770
void test_0x2a3e770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Yields
// XP2 test 0x2a3e910
void test_0x2a3e910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e910";
}
// XP2 test 0x2a3ed30
void test_0x2a3ed30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3ed30";
}
// XP2 test 0x2a3edf0
void test_0x2a3edf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3edf0";
}
// XP2 test 0x2a40190
void test_0x2a40190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a40190";
}
// XP2 test 0x2a409a0
void test_0x2a409a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a409a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::PlotYieldData
// XP2 test 0x23f1c80
void test_0x23f1c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1c80";
}
// XP2 test 0x243d770
void test_0x243d770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x243d770";
}
// XP2 test 0x23f1ca0
void test_0x23f1ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1ca0";
}
#endif // XP2 scaffold
