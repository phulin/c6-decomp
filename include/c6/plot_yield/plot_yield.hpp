#pragma once

#include "c6/civics/civics.hpp"
#include "c6/production.hpp"
#include "c6/rivers.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace GameCore::Definition {
class Resource_Harvest;
class Improvement_ValidResource;
class Terrain_YieldChange;
class Feature_YieldChange;
class Resource_YieldChange;
class Feature_AdjacentYield;
}

namespace c6::visibility { struct Manager; }

namespace c6::plot_yield {

using Index = std::int32_t;
using Hash = std::uint32_t;

inline constexpr Hash food = 0x24f057ec, production = 0xbb19ce0a, gold = 0xb761634a,
    science = 0x3a81f8ab, culture = 0xeb3f55e8, faith = 0x7f0f8e76;
inline constexpr Hash city_center = 0x8a32007d, artifact_class = 0x438194d8;

struct YieldTypes {
    Index food, production, gold, science, culture, faith;
    [[nodiscard]] Index NameToYieldType(Hash name) const;
};

struct Change {
    Index yield; // Resolved yield reference. -1 represents a null reference.
    Index amount;
};

struct NamedChange {
    Hash yield;
    Index amount;
};

struct BaseChange {
    Hash type;
    NamedChange change;
};

// Retain borrowed definition rows when available. Small synthetic maps supply
// the corresponding resolved values directly.
template<class Definition>
struct BaseYieldRow {
    std::variant<BaseChange, const Definition*> source;
    BaseYieldRow(Hash type, NamedChange change) : source(BaseChange{type, change}) {}
    BaseYieldRow(const Definition& row) : source(&row) {}
};

template<class Definition>
struct ResolvedYieldRow {
    std::variant<Change, const Definition*> source;
    ResolvedYieldRow(Index yield, Index amount) : source(Change{yield, amount}) {}
    ResolvedYieldRow(Change change) : source(change) {}
    ResolvedYieldRow(const Definition& row) : source(&row) {}
};

using AdjacentYield = ResolvedYieldRow<GameCore::Definition::Feature_AdjacentYield>;
using ResourceYield = ResolvedYieldRow<GameCore::Definition::Resource_YieldChange>;

struct Yield {
    Hash hash;
    float default_value = 1;
};

struct Terrain {
    Hash hash;
    bool water = false;
    std::vector<Index> classes{};
    Index sight_modifier = 0, sight_through_modifier = 0;

    [[nodiscard]] bool IsHills() const;
    [[nodiscard]] Index GetSightModifier() const;
    [[nodiscard]] Index GetSightThroughModifier() const;
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
    bool hills = false;
    std::string name{};
    [[nodiscard]] const char* GetTerrainType() const;

    std::uint32_t collection_index = 0;
    Index antiquity_priority = 0, defense_modifier = 0;
    bool impassable = false, shallow_water = false;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Index GetAntiquityPriority() const;
    [[nodiscard]] Index GetDefenseModifier() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsShallowWater() const;
    [[nodiscard]] Hash GetTerrainTypeHash() const;
    [[nodiscard]] bool IsWater() const;
    [[nodiscard]] const std::vector<Index>& GetTerrainClasses() const;

    bool mountain = false;
    void SetTerrainType(const char* value);
    [[nodiscard]] bool IsMountain() const;
    void SetIsMountain(bool value);

};

struct Feature {
    Hash hash;
    bool natural_wonder = false;
    bool double_adjacent_terrain = false;
    std::vector<AdjacentYield> adjacent{};
    bool no_resource = false;
    Index sight_through_modifier = 0;

    [[nodiscard]] Index GetSightThroughModifier() const;

    [[nodiscard]] bool IsNoResource() const;
    [[nodiscard]] bool IsAddsFreshWater() const;
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
    bool adds_fresh_water = false;
    std::string name{};
    bool forest = false;
    [[nodiscard]] const char* GetFeatureType() const;
    [[nodiscard]] bool IsForest() const;

    std::uint32_t collection_index = 0;
    Index antiquity_priority = 0, danger_value = 0, defense_modifier = 0, movement_change = 0;
    Index tiles = 1, max_distance_land = 0, min_distance_land = 0, min_distance_wonder = 0;
    bool coast = false, follow_rules_in_wb = false, impassable = false, lake = false;
    bool no_adjacent_features = false, no_coast = false, no_river = false;
    bool removable = false, requires_river = false, settlement = false;
    std::optional<std::string> custom_placement{};
    std::vector<Index> adjacent_features{}, adjacent_terrains{}, not_adjacent_terrains{};
    std::vector<Index> not_near_features{}, valid_terrains{};
    std::vector<Change> removal_yields{};
    const research::Technology* remove_tech = nullptr;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Index GetAntiquityPriority() const;
    [[nodiscard]] bool IsCoast() const;
    [[nodiscard]] const char* GetCustomPlacement() const;
    [[nodiscard]] Index GetDangerValue() const;
    [[nodiscard]] Index GetDefenseModifier() const;
    [[nodiscard]] bool IsDoubleAdjacentTerrainYield() const;
    [[nodiscard]] Hash GetFeatureTypeHash() const;
    [[nodiscard]] bool IsFollowRulesInWB() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsLake() const;
    [[nodiscard]] Index GetMaxDistanceLand() const;
    [[nodiscard]] Index GetMinDistanceLand() const;
    [[nodiscard]] Index GetMinDistanceNW() const;
    [[nodiscard]] Index GetMovementChange() const;
    [[nodiscard]] bool IsNaturalWonder() const;
    [[nodiscard]] bool IsNoAdjacentFeatures() const;
    [[nodiscard]] bool IsNoCoast() const;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsSettlement() const;
    [[nodiscard]] Index GetTiles() const;
    [[nodiscard]] const std::vector<Index>& GetAdjacentFeatures() const;
    [[nodiscard]] const std::vector<Index>& GetAdjacentTerrains() const;
    [[nodiscard]] const std::vector<AdjacentYield>& GetAdjacentYields() const;
    [[nodiscard]] const std::vector<Change>& GetFeatureRemoveCollection() const;
    [[nodiscard]] const std::vector<Index>& GetNotAdjacentTerrains() const;
    [[nodiscard]] const std::vector<Index>& GetNotNearFeatures() const;
    [[nodiscard]] const research::Technology* GetRemoveTechReference() const;
    [[nodiscard]] const std::vector<Index>& GetValidTerrains() const;

    std::vector<const GameCore::Definition::Feature_YieldChange*> yield_changes{};
    void SetFeatureType(const char* value);
    void SetIsDoubleAdjacentTerrainYield(bool value);
    void SetIsNaturalWonder(bool value);
    [[nodiscard]] const std::vector<const GameCore::Definition::Feature_YieldChange*>& GetYieldChanges() const;

};

struct Resource {
    Hash hash;
    Hash class_hash;
    std::string class_name;
    Index tech = -1, civic = -1;
    std::vector<std::optional<ResourceYield>> changes{};
    std::string name{};
    std::vector<Index> valid_terrains{};
    bool no_river = false, lake_eligible = false, requires_river = false, adjacent_land = false;

    std::uint32_t collection_index = 0;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const noexcept;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsLakeEligible() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsAdjacentToLand() const;

    Index frequency = 0, happiness = 0, sea_frequency = 0;
    std::string peak_era{};
    std::optional<std::string> prereq_tech{}, prereq_civic{};
    const research::Technology* tech_reference = nullptr;
    const civics::Civic* civic_reference = nullptr;
    std::vector<const GameCore::Definition::Resource_Harvest*> harvests{};
    std::vector<const GameCore::Definition::Improvement_ValidResource*> improvements{};

    [[nodiscard]] Index TechIndex() const;
    [[nodiscard]] Index CivicIndex() const;
    [[nodiscard]] Hash GetTypeHash() const;
    [[nodiscard]] Hash GetResourceTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetResourceClassType() const;
    [[nodiscard]] const char* GetPeakEra() const;
    void SetResourceType(const char* value);
    void SetResourceClassType(const char* value);
    void SetPeakEra(const char* value);
    [[nodiscard]] Index GetFrequency() const;
    void SetFrequency(Index value);
    [[nodiscard]] Index GetHappiness() const;
    void SetHappiness(Index value);
    [[nodiscard]] Index GetSeaFrequency() const;
    void SetSeaFrequency(Index value);
    [[nodiscard]] const char* GetPrereqCivic() const;
    void SetPrereqCivic(const char* value);
    [[nodiscard]] const civics::Civic* GetPrereqCivicReference() const;
    void SetPrereqCivicReference(const civics::Civic* value);
    [[nodiscard]] const char* GetPrereqTech() const;
    void SetPrereqTech(const char* value);
    [[nodiscard]] const research::Technology* GetPrereqTechReference() const;
    void SetPrereqTechReference(const research::Technology* value);
    [[nodiscard]] const std::vector<const GameCore::Definition::Resource_Harvest*>& GetHarvests() const;
    [[nodiscard]] const std::vector<const GameCore::Definition::Improvement_ValidResource*>& GetImprovementCollection() const;
    [[nodiscard]] const std::vector<Index>& GetValidTerrains() const;
    [[nodiscard]] const std::vector<std::optional<ResourceYield>>& GetYieldChangeCollection() const;

};

struct ResourceFeature {
    std::string resource, feature;

    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetFeatureType() const;

};

struct Condition {
    Hash resource;
    bool unlocks_from_effect;
};

struct AppealChange {
    Change change;
    Index minimum, maximum;
    Hash building;
    bool unimproved;
};

using CitizenChanges = std::vector<std::optional<NamedChange>>;

struct District {
    Hash hash;
    bool internal_only = false;
    CitizenChanges citizens{};
    std::vector<AppealChange> adjacent{};
    std::vector<Index> replaced_by{}; // -1 for a null row or reference.
    std::vector<Index> adjacency{}; // Indices in Definitions::adjacency, -1 for null.
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
};

struct Building {
    Hash hash;
    CitizenChanges citizens{};
};

struct Bonus {
    Change change;
    Index tech = -1, civic = -1;
};

struct Adjacency {
    std::string id;
    Change change;
    Index tiles_required = 1;
    Index civic = -1, obsolete_civic = -1, tech = -1, obsolete_tech = -1;
    bool self = false, river = false, sea_resource = false, resource = false;
    std::string resource_class{};
    bool wonder = false, other_district = false, natural_wonder = false;
    Index feature = -1, improvement = -1, terrain = -1, district = -1;
};

struct AdjacencyReference {
    Index row;
    Hash id_hash; // MakeHash of the referencing row's yield change ID.
};

struct Exclusion {
    std::string id;
    Index trait;
};

struct Improvement {
    Hash hash;
    std::vector<Change> changes{};
    std::vector<AdjacencyReference> adjacency{};
    std::vector<std::optional<Bonus>> bonuses{};
    Hash appeal_yield = 0;
    Index appeal_percent = 0;
    bool goody = false, goody_notify = false;
    [[nodiscard]] bool IsGoody() const;
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
};

struct DroughtRule {
    Hash type;
    bool prevents;
};

// All definition arrays and references retain native collection order.
struct Definitions {
    YieldTypes types;
    std::vector<Yield> yields{};
    std::vector<Terrain> terrains{};
    std::vector<BaseYieldRow<GameCore::Definition::Terrain_YieldChange>> terrain_changes{};
    std::vector<Feature> features{};
    std::vector<BaseYieldRow<GameCore::Definition::Feature_YieldChange>> feature_changes{};
    std::vector<Resource> resources{};
    std::vector<std::optional<Condition>> conditions{};
    std::vector<Improvement> improvements{};
    std::vector<Adjacency> adjacency{};
    std::vector<Exclusion> excluded{};
    std::vector<District> districts{};
    std::vector<Building> buildings{};
    std::vector<DroughtRule> district_xp2{}, improvement_xp2{};
    std::vector<Index> great_person_classes{};
    Index terrain_class_count = 0;
    Index city_food = 2, city_production = 1, drought_loss = 1;
    std::vector<ResourceFeature> resource_features{};

    [[nodiscard]] bool AreSameOrReplacement(Index first, Index second) const;
    [[nodiscard]] Index NormalizeYields(Index value_q8, Index yield,
        std::optional<Index> strategic_bonus_q8 = {}) const;

};

struct PlotYieldData {
    std::vector<Change> changes{};
    [[nodiscard]] Index GetPlotYield(Index yield) const;

    const Map::Plot* plot = nullptr;
    [[nodiscard]] const Map::Plot* GetPlot() const;
    [[nodiscard]] Index GetPlotIndex(const Map& map) const;
    [[nodiscard]] PlotCoord GetPlotLocation() const;
    [[nodiscard]] std::vector<Change> GetPlotYields() const;

};

struct FeatureManager {
    std::vector<Index> fallback{};
    std::map<Index, std::vector<Index>> changes{};
    [[nodiscard]] Index GetPlotYield(Index plot, Index yield) const;
};

struct Drought {
    Index type;
    bool active;
    std::vector<Index> plots;
};

struct Climate {
    std::vector<std::optional<Drought>> droughts{}; // Resolved ID order.
    [[nodiscard]] Index GetActiveDroughtTypeAtPlot(Index plot) const;
};

struct DistrictState {
    Index type;
    bool complete = false, pillaged = false, defensible = false;
    std::optional<Index> owner{}; // Defaults to the plot owner for colocated district views.
    const DistrictWork* instance = nullptr; // Stable placed district, when managed by construction.
};

struct TerrainModifier {
    Index terrain, improvement;
    Change change;
};

struct TerrainClassModifier {
    Index improvement;
    Change change;
};

struct DynamicAdjacencyBonus {
    Index district, terrain, feature, improvement;
    bool river, adjacent_district;
    Index minimum_appeal, yield, tiles_required, amount;
    std::string description{}; // Counted save bytes. Not part of adjacency matching.

    [[nodiscard]] bool MatchesDynamic(Index type, Index terrain_type, Index feature_type,
        bool on_river, Index appeal, bool other_district, Index yield_type) const;
    [[nodiscard]] bool MatchesImprovement(Index type, Index improvement_type, Index yield_type) const;
};

struct CityState {
    WorkerCityID key;
    Index center = -1;
    const CityBuildings* buildings = nullptr;
    std::vector<const DistrictState*> districts{};
    std::vector<Index> plots{}; // Hexspace city order, missing entries -1.
    std::vector<Index> per_flood{};
    std::vector<TerrainModifier> terrain_modifiers{};
    std::vector<TerrainClassModifier> class_modifiers{};
    std::vector<DynamicAdjacencyBonus> dynamic_adjacency{};
    Index per_flood_fallback = 0;
    struct ValidTerrain { Index terrain, improvement; };
    std::vector<ValidTerrain> valid_terrains{};
    std::vector<Index> allowed_improvements{};

    void ChangeYieldPerFlood(Index yield, Index amount);
    void AddCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount);
    void RemoveCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount);
    void AddYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount);
    void RemoveYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount);
    void AddCityValidTerrainImprovement(Index improvement, Index terrain);
    void RemoveCityValidTerrainImprovement(Index improvement, Index terrain);
    [[nodiscard]] bool HasCityValidTerrainImprovement(Index improvement, Index terrain) const;
    void AddCityAllowedImprovement(Index improvement);
    void RemoveCityAllowedImprovement(Index improvement);
    [[nodiscard]] bool GetCityAllowedImprovement(Index improvement) const;

    void AddDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
        Index minimum_appeal, bool adjacent_district, Index yield, Index tiles_required, Index amount);
    void RemoveDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
        Index minimum_appeal, bool adjacent_district, Index yield);
    void AddImprovementAdjacencyBonus(Index district, Index improvement, Index yield,
        Index tiles_required, Index amount);
    void RemoveImprovementAdjacencyBonus(Index district, Index improvement, Index yield);
    [[nodiscard]] std::vector<DynamicAdjacencyBonus> GetDynamicAdjacencyBonuses(
        const Definitions& defs, Index district, Index yield) const;

    [[nodiscard]] bool HasDistrict(const Definitions& defs, Index type, bool complete,
        bool replacements) const;
    [[nodiscard]] Index GetYieldPerFlood(Index yield) const;
    [[nodiscard]] bool HasCityTerrainAdjacentImprovementModifier(Index terrain, Index yield) const;
    [[nodiscard]] Index GetCityTerrainAdjacentImprovementModifier(
        Index terrain, Index improvement, Index yield) const; // Q8
    [[nodiscard]] Index GetYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement) const;
};

struct TimelineEntry {
    Index person_class = -1, player = -1;
    Index individual = -1, era = -1;
    Index cost = std::numeric_limits<Index>::max();
    Index turn = -1;

    [[nodiscard]] bool IsValid() const;
};

struct GreatPeople {
    std::vector<TimelineEntry> timeline{};
    [[nodiscard]] Index CountPeopleReceivedByPlayer(Index person_class, Index player) const;
};

struct ResourceModifier {
    Index yield, person_class, resource, amount;
};

struct Player {
    const research::PlayerTechs* techs = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    Index suzerain = -1;
    std::vector<bool> unlocked{};
    std::vector<Index> terrain_work{};
    // Null means no resource layer. The layer stores unsigned short counts.
    std::optional<std::vector<std::uint16_t>> revealed{};
    // Null means the configured definition did not resolve.
    std::optional<std::vector<Index>> civilization_traits{}, leader_traits{};
    std::vector<ResourceModifier> resource_modifiers{};
    // Optional live player vector. The roster owns the storage.
    const std::vector<Index>* terrain_work_source = nullptr;

    [[nodiscard]] Index GetRevealedResourceType(Index plot) const;
    [[nodiscard]] bool GetTerrainWorkImpassable(Index terrain) const;
    void ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
        Index yield, Index person_class, Index resource, Index amount);
    [[nodiscard]] Index GetYieldChangePerEarnedGreatPersonClassOnResource(
        Index yield, Index person_class, Index resource) const;
};

struct PlayerSlot {
    Index mapping = -1;
    const Player* player = nullptr;
};

struct Players {
    std::array<PlayerSlot, 65> slots{};
    [[nodiscard]] bool IsValidRange(Index id) const;
    [[nodiscard]] bool IsValid(Index id) const;
    [[nodiscard]] const Player* GetValidPlayer(Index id) const;
};

struct Rules;
struct Plot;

inline constexpr Hash root_properties = 0x7be9ccd7, improvement_properties = 0xd9a34c75,
    yield_changes = 0x877b95f0, directions = 0xf9fa9bc3;

struct Property;
using PropertyMap = std::map<Hash, Property>;

// Typed variant and its ArrayVariant payload. Raw bytes include any terminator.
// The low 24 bits of flags hold the element count for array values.
struct Property {
    std::uint16_t type = 0;
    std::uint64_t bits = 0;
    Hash flags = 0;
    std::shared_ptr<PropertyMap> entries{};
    std::uint16_t modifiers = 0;
    Hash element_size = 0;
    std::string bytes{};

    [[nodiscard]] const char* AsString() const;
    [[nodiscard]] Hash GetElementCount() const;
    [[nodiscard]] Hash GetElementSize() const;
    void Set(bool);
    void Set(Hash);
    void Set(float);
    void Set(std::int64_t);
    void Set(std::uint64_t);
    void Set(const char*);

    // Payload operations leave the type and modifiers alone.
    void ClearValue();
    void SetValue(bool);
    void SetValue(Index);
    void SetValue(Hash);
    void SetValue(float);
    void SetValue(std::int64_t);
    void SetValue(std::uint64_t);
    void SetValue(const char*, Hash options);
    void SetValue(Hash width, Hash count, std::string data, Hash options);
    void SetFlags(Hash);
    [[nodiscard]] Hash ValueCount() const;
    [[nodiscard]] Hash ValueSize() const;

    [[nodiscard]] Index AsInt() const;
    [[nodiscard]] Hash AsUnsigned() const;
    [[nodiscard]] const PropertyMap* AsMap() const;
    void Set(Index value);
    void Clear();
};

struct ImprovementInstance {
    explicit ImprovementInstance(const Plot* owner);
    const Plot* plot;
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Index GetType() const;
    [[nodiscard]] bool IsPillaged() const;
    [[nodiscard]] const PropertyMap& GetProperties() const;
    [[nodiscard]] Hash GetDirections() const;
    [[nodiscard]] bool HasDirection(Index direction) const;
    [[nodiscard]] PropertyMap* EditProperties();

private:
    friend struct Plot;
    Plot* editable = nullptr;

};

struct Plot {
    std::int8_t owner = -1;
    std::uint32_t city_id = 0xffffffff;
    const DistrictState* district = nullptr;
    std::int16_t wonder = -1, terrain = -1, feature = -1, resource = -1, improvement = -1;
    std::int16_t appeal = 0;
    bool impassable = false, pillaged = false, river = false;
    const River* floodplain_river = nullptr;
    const PlotYieldData* effects = nullptr;
    std::shared_ptr<PropertyMap> properties{};
    Index continent = -1;
    bool rough_feature = false, feature_volatile = false;

    [[nodiscard]] Index GetTerrainType() const;
    [[nodiscard]] Index GetOwner() const;
    [[nodiscard]] bool IsOwned() const;
    [[nodiscard]] Index GetWonderType() const;
    [[nodiscard]] bool IsInternalOnlyDistrict(const Definitions&) const;
    [[nodiscard]] bool IsHills(const Definitions&) const;
    [[nodiscard]] bool IsFlatlands(const Definitions&) const;
    [[nodiscard]] bool IsOpenGround(const Definitions&) const;
    [[nodiscard]] bool IsRoughGround(const Definitions&) const;
    [[nodiscard]] bool IsCanyon() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool HasSpecialImprovement() const;
    [[nodiscard]] bool IsForcedWorkedState() const;
    [[nodiscard]] bool IsKindOf(Hash type) const;
    void SetFeatureAsVolatile(bool);

    [[nodiscard]] static bool IsFinalKindOf(Hash type);
    [[nodiscard]] const PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] const PropertyMap& GetDynamicProperties(Hash key) const;
    [[nodiscard]] ImprovementInstance GetImprovement() const;
    [[nodiscard]] ImprovementInstance EditImprovement();
    [[nodiscard]] PropertyMap& EditDynamicProperties();
    [[nodiscard]] PropertyMap* EditDynamicProperties(Hash key);

    [[nodiscard]] Index GetCachedAppeal() const;
    void SetAppeal(Index value);
    [[nodiscard]] Index GetContinentType() const;
    [[nodiscard]] Index GetImprovementType() const;
    [[nodiscard]] bool IsImprovementPillaged() const;
    [[nodiscard]] bool IsGoodyHut(const Definitions&) const;
    [[nodiscard]] bool IsGoodyNotify(const Definitions& defs) const;

    [[nodiscard]] Index GetDistrictType() const;
    [[nodiscard]] bool IsDistrictComplete() const;
    [[nodiscard]] bool IsDistrictPillaged() const;
    [[nodiscard]] bool IsCity(const Definitions& defs) const;
    [[nodiscard]] bool IsWater(const Definitions& defs) const;
    [[nodiscard]] bool IsNaturalWonder(const Definitions& defs) const;
};

struct CachedPlot {
    Map::Plot plot;
    [[nodiscard]] static bool IsFinalKindOf(Hash type);

};

// Preserve the input plot identity for live queries and the native kind
// check for views whose location must be resolved against the current map.
struct PlotInput {
    const Map::Plot& plot;
    bool (*is_final_kind_of)(Hash);
    PlotInput(const Map::Plot& live) : plot(live), is_final_kind_of(Plot::IsFinalKindOf) {}
    PlotInput(const CachedPlot& cache) : plot(cache.plot), is_final_kind_of(CachedPlot::IsFinalKindOf) {}
};

struct MapChange {
    Index plot, district;
    [[nodiscard]] bool MatchesPlot(const Map::Plot& target) const;
    [[nodiscard]] bool MatchesOtherDistrictPlot(const Map::Plot&) const;
    [[nodiscard]] bool MatchesSpecificDistrictPlot(const Map::Plot&) const;
};

struct Contribution {
    Hash id;
    std::vector<Index> tiles;
};

struct PlotEffects {
    std::function<Hash(const Map::Plot&, const CityState*, Index improvement)> add;
    std::function<const PlotYieldData&(Hash)> get;
    std::function<void(Hash)> remove;
};

struct Rules {
    Rules(const Map& map, const Definitions& defs);

    const Map& map;
    const Definitions& defs;
    std::vector<Plot> plots; // Parallel to Map, in plot index order.
    FeatureManager features{};
    Climate climate{};
    Players players{};
    // Live content layers take precedence over isolated Player::revealed inputs.
    const visibility::Manager* visibility = nullptr;
    [[nodiscard]] Index ReadRevealedResource(Index player, Index plot) const;
    std::vector<CityState> cities{};
    const research::GameTechs* techs = nullptr;
    const civics::GameCulture* culture = nullptr;
    const GreatPeople* great_people = nullptr; // Null if no game.
    const PlotEffects* effects = nullptr; // Null if no game or effects manager.
    Index local_observer = -1;
    std::function<Index(const Map::Plot&)> unowned_appeal{};

    [[nodiscard]] Index GetYield(PlotInput input, Index yield, Index player,
        bool natural_only = false) const;
    [[nodiscard]] Index GetPlotYield(const Map::Plot& plot, Index yield, Index player,
        bool natural_only) const;
    [[nodiscard]] Index GetPlotYield(const Map::Plot& plot, Index yield) const;
    [[nodiscard]] Index GetAppeal(const Map::Plot& plot) const;
    [[nodiscard]] bool IsWonderComplete(const Plot& plot) const;
    [[nodiscard]] Index GetBuildingsAtLocation(const CityBuildings& buildings,
        Index plot, std::vector<Index>& result) const;
    [[nodiscard]] bool IsResourceVisible(const Player& player, Index resource) const;
    [[nodiscard]] Index GetPlayerVisibleResource(const Player& player, Index resource) const;
    [[nodiscard]] Index GetVisibleResource(const Player& player, Index resource) const;
    [[nodiscard]] Index GetVisibleResource(Index player, Index resource) const;
    [[nodiscard]] Index CalculateYieldChangePerEarnedGreatPersonClassOnResource(
        Index player, Index yield, Index resource) const;
    [[nodiscard]] Index GetNumDifferentTerrainTypesForCities(Index player) const;
    [[nodiscard]] bool HasDroughtPrevention(const CityState& city) const;

    [[nodiscard]] const CityState* FindCity(Index player, Hash id) const;

    // District overloads use whole units. Planning changes only affect the dynamic
    // adjacent-district bonus in GetPlayerDistrictYieldFrom.
    [[nodiscard]] Index GetDistrictYieldFrom(Index district, Index yield, const Map::Plot* plot,
        std::span<const MapChange> changes = {}) const;
    [[nodiscard]] Index GetDistrictYieldFrom(Index district, Index yield, PlotCoord location,
        std::span<const MapChange> changes = {}) const;
    [[nodiscard]] Index GetPlayerDistrictYieldFrom(Index player, Hash city, Index district,
        Index yield, const Map::Plot* plot, std::span<const MapChange> changes = {}) const;
    [[nodiscard]] Index GetYieldFromTerrain(Index terrain, Index amount, const Map::Plot& plot) const;
    [[nodiscard]] Index GetYieldFromFeature(Index feature, Index amount, const Map::Plot& plot) const;
    [[nodiscard]] Index GetYieldFromImprovement(Index improvement, Index amount,
        const Map::Plot& plot) const;
    [[nodiscard]] Index GetYieldFromAdjacentDistrict(Index amount, const Map::Plot* plot,
        std::span<const MapChange> changes = {}) const;
    void AccumulateAdjacentDistrict(Index player, Index amount, const Map::Plot& neighbor,
        std::span<const MapChange> changes, Index& total) const;

    [[nodiscard]] bool IsBonusValid(Index player, const Adjacency* row) const;
    [[nodiscard]] Index GetPlayerYieldFrom(Index player, const Adjacency* row, Index yield,
        const Map::Plot* plot, std::span<const MapChange> changes = {},
        std::vector<Index>* tiles = nullptr) const;
    // The three bonus helpers return signed Q8. Composition returns whole units.
    [[nodiscard]] Index GetPlayerBonusTechYieldFrom(Index player, Index improvement, Index yield) const;
    [[nodiscard]] Index GetPlayerBonusCivicYieldFrom(Index player, Index improvement, Index yield) const;
    [[nodiscard]] Index GetPlayerBonusYieldFromModifiers(Index improvement,
        const Map::Plot& plot, Index yield) const;
    [[nodiscard]] Index GetPlayerYieldFrom(Index player, Index improvement, Index yield,
        const Map::Plot* plot, std::vector<Contribution>* contributions = nullptr) const;
    [[nodiscard]] Index GetYieldFrom(Index improvement, Index yield, const Map::Plot* plot,
        std::vector<Contribution>* contributions = nullptr) const;

private:
    [[nodiscard]] const CityState* owning_city(const Plot& plot) const;
    [[nodiscard]] const Player& player_at(Index player) const;
    [[nodiscard]] bool has_tech(const Player& player, Index tech) const;
    [[nodiscard]] bool has_civic(const Player& player, Index civic) const;

};

// Borrow both inputs for as long as WorkerInputs::get_yield is bound.
struct WorkerQuery {
    const Rules& rules;
    std::span<const WorkerPlot> plots;
    [[nodiscard]] Index operator()(Index plot, Index yield, Index player) const;
};

} // namespace c6::plot_yield
