#pragma once

#include "GameCore/Definition/References.hpp"
#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"

#include "GameCore/Player/Culture.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Map/River/Manager.hpp"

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

namespace Simulation::Builder { struct Area; }

namespace GameCore {
enum class AdjacencyBonusTypes : int {
    NO_ADJACENCY = -1, ADJACENCY_DISTRICT = 0, ADJACENCY_FEATURE = 1,
    ADJACENCY_IMPROVEMENT = 2, ADJACENCY_NATURAL_WONDER = 3, ADJACENCY_RESOURCE = 4,
    ADJACENCY_RESOURCE_CLASS = 5, ADJACENCY_RIVER = 6, ADJACENCY_SEA_RESOURCE = 7,
    ADJACENCY_TERRAIN = 8, ADJACENCY_WONDER = 9
};
}

namespace GameCore::Definition {
class Resource_Harvest;
class Improvement_ValidResource;
class Terrain_YieldChange;
class Feature_YieldChange;
class Resource_YieldChange;
class Feature_AdjacentYield;
}

namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace Simulation::PlotYield {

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

}

namespace GameCore::Definition {

struct Terrain {
    Simulation::PlotYield::Hash hash;
    bool water = false;
    std::vector<Simulation::PlotYield::Index> classes{};
    Simulation::PlotYield::Index sight_modifier = 0, sight_through_modifier = 0;

    [[nodiscard]] bool IsHills() const;
    [[nodiscard]] Simulation::PlotYield::Index GetSightModifier() const;
    [[nodiscard]] Simulation::PlotYield::Index GetSightThroughModifier() const;
    Simulation::PlotYield::Index appeal = 0;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal() const;
    bool hills = false;
    std::string name{};
    [[nodiscard]] const char* GetTerrainType() const;

    std::uint32_t collection_index = 0;
    Simulation::PlotYield::Index antiquity_priority = 0, defense_modifier = 0;
    bool impassable = false, shallow_water = false;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Simulation::PlotYield::Index GetAntiquityPriority() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDefenseModifier() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsShallowWater() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTerrainTypeHash() const;
    [[nodiscard]] bool IsWater() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetTerrainClasses() const;

    bool mountain = false;
    void SetTerrainType(const char* value);
    [[nodiscard]] bool IsMountain() const;
    void SetIsMountain(bool value);

public:
    // XP2 declaration 0x2194cd0
    const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & GetImprovementCollection() const;
    void SetName(const char* value);
    // XP2 declaration 0x2271ee0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetAntiquityPriority(std::int32_t value);
    void SetAppeal(std::int32_t value);
    void SetDefenseModifier(std::int32_t value);
    void SetIsHills(bool value);
    void SetIsImpassable(bool value);
    void SetInfluenceCost(std::int32_t value);
    void SetMovementCost(std::int32_t value);
    void SetIsShallowWater(bool value);
    void SetSightModifier(std::int32_t value);
    void SetSightThroughModifier(std::int32_t value);
    void SetIsWater(bool value);
    // XP2 declaration 0x2280d00
    // XP2 declaration 0x2280d70
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection improvement_adjacent_terrain_collection{};
    void SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
    GameCore::Definition::Improvement_ValidTerrainReferenceCollection improvement_collection{};
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
    GameCore::Definition::StartBiasTerrainReferenceCollection start_bias_terrain_collection{};
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    void SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
    GameCore::Definition::ResourceReferenceCollection valid_resources{};
    void SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::int32_t influence_cost{};
    std::int32_t movement_cost{};
    std::string display_name{};
};

struct Feature {
    Simulation::PlotYield::Hash hash;
    bool natural_wonder = false;
    bool double_adjacent_terrain = false;
    std::vector<Simulation::PlotYield::AdjacentYield> adjacent{};
    bool no_resource = false;
    Simulation::PlotYield::Index sight_through_modifier = 0;

    [[nodiscard]] Simulation::PlotYield::Index GetSightThroughModifier() const;

    [[nodiscard]] bool IsNoResource() const;
    [[nodiscard]] bool IsAddsFreshWater() const;
    Simulation::PlotYield::Index appeal = 0;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal() const;
    bool adds_fresh_water = false;
    std::string name{};
    bool forest = false;
    [[nodiscard]] const char* GetFeatureType() const;
    [[nodiscard]] bool IsForest() const;

    std::uint32_t collection_index = 0;
    Simulation::PlotYield::Index antiquity_priority = 0, danger_value = 0, defense_modifier = 0, movement_change = 0;
    Simulation::PlotYield::Index tiles = 1, max_distance_land = 0, min_distance_land = 0, min_distance_wonder = 0;
    bool coast = false, follow_rules_in_wb = false, impassable = false, lake = false;
    bool no_adjacent_features = false, no_coast = false, no_river = false;
    bool removable = false, requires_river = false, settlement = false;
    std::optional<std::string> custom_placement{};
    std::vector<Simulation::PlotYield::Index> adjacent_features{}, adjacent_terrains{}, not_adjacent_terrains{};
    std::vector<Simulation::PlotYield::Index> not_near_features{}, valid_terrains{};
    GameCore::Definition::Feature_RemoveReferenceCollection removal_yields{};
    const Technology* remove_tech = nullptr;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Simulation::PlotYield::Index GetAntiquityPriority() const;
    [[nodiscard]] bool IsCoast() const;
    [[nodiscard]] const char* GetCustomPlacement() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDangerValue() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDefenseModifier() const;
    [[nodiscard]] bool IsDoubleAdjacentTerrainYield() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetFeatureTypeHash() const;
    [[nodiscard]] bool IsFollowRulesInWB() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsLake() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMaxDistanceLand() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMinDistanceLand() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMinDistanceNW() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMovementChange() const;
    [[nodiscard]] bool IsNaturalWonder() const;
    [[nodiscard]] bool IsNoAdjacentFeatures() const;
    [[nodiscard]] bool IsNoCoast() const;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsSettlement() const;
    [[nodiscard]] Simulation::PlotYield::Index GetTiles() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetAdjacentFeatures() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetAdjacentTerrains() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::AdjacentYield>& GetAdjacentYields() const;
    [[nodiscard]] const GameCore::Definition::Feature_RemoveReferenceCollection& GetFeatureRemoveCollection() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetNotAdjacentTerrains() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetNotNearFeatures() const;
    [[nodiscard]] const Technology* GetRemoveTechReference() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetValidTerrains() const;

    std::vector<const GameCore::Definition::Feature_YieldChange*> yield_changes{};
    void SetFeatureType(const char* value);
    void SetIsDoubleAdjacentTerrainYield(bool value);
    void SetIsNaturalWonder(bool value);
    [[nodiscard]] const std::vector<const GameCore::Definition::Feature_YieldChange*>& GetYieldChanges() const;

public:
    void SetAddCivic(const char* value);
    void SetCustomPlacement(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetQuote(const char* value);
    void SetQuoteAudio(const char* value);
    void SetRemoveTech(const char* value);
    // XP2 declaration 0x2233700
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAddsFreshWater(bool value);
    void SetIsAdjacent(bool value);
    void SetAntiquityPriority(std::int32_t value);
    void SetAppeal(std::int32_t value);
    void SetIsCoast(bool value);
    void SetDangerValue(std::int32_t value);
    void SetDefenseModifier(std::int32_t value);
    void SetIsFollowRulesInWB(bool value);
    void SetIsForest(bool value);
    void SetIsImpassable(bool value);
    void SetIsLake(bool value);
    void SetMaxDistanceLand(std::int32_t value);
    void SetMinDistanceLand(std::int32_t value);
    void SetMinDistanceNW(std::int32_t value);
    void SetMovementChange(std::int32_t value);
    void SetIsNoAdjacentFeatures(bool value);
    void SetIsNoCoast(bool value);
    void SetIsNoResource(bool value);
    void SetIsNoRiver(bool value);
    void SetIsNotCliff(bool value);
    void SetIsNotNearFeature(bool value);
    void SetIsRemovable(bool value);
    void SetIsRequiresRiver(bool value);
    void SetIsSettlement(bool value);
    void SetSightThroughModifier(std::int32_t value);
    void SetTiles(std::int32_t value);
    // XP2 declaration 0x227bce0
    // XP2 declaration 0x227bdd0
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Civic* add_civic_reference{};
    void SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference);
    void SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
    void SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
    void SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
    void SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
    void SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
    void SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
    void SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference);
    GameCore::Definition::StartBiasFeatureReferenceCollection start_bias_feature_collection{};
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    GameCore::Definition::Feature_UnitMovementReferenceCollection unit_movements{};
    void SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    void SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::optional<std::string> add_civic{};
    std::uint32_t add_civic_hash{};
    bool is_adjacent{};
    std::optional<std::string> description{};
    std::string display_name{};
    bool not_cliff{};
    bool not_near_feature{};
    std::optional<std::string> quote{};
    std::optional<std::string> quote_audio{};
    std::optional<std::string> remove_tech_name{};
    std::uint32_t remove_tech_hash{};
};

struct Resource {
    Simulation::PlotYield::Hash hash;
    Simulation::PlotYield::Hash class_hash;
    std::string class_name;
    Simulation::PlotYield::Index tech = -1, civic = -1;
    std::vector<std::optional<Simulation::PlotYield::ResourceYield>> changes{};
    std::string name{};
    std::vector<Simulation::PlotYield::Index> valid_terrains{};
    bool no_river = false, lake_eligible = false, requires_river = false, adjacent_land = false;

    std::uint32_t collection_index = 0;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const noexcept;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsLakeEligible() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsAdjacentToLand() const;

    Simulation::PlotYield::Index frequency = 0, happiness = 0, sea_frequency = 0;
    std::optional<Simulation::PlotYield::Index> peak_chronology{};
    bool present = true;  // False represents a null stockpile definition slot.
    [[nodiscard]] Simulation::PlotYield::Index GetHappinessInEra(std::optional<Simulation::PlotYield::Index> chronology) const noexcept;
    std::string peak_era{};
    std::optional<std::string> prereq_tech{}, prereq_civic{};
    const Technology* tech_reference = nullptr;
    const Civic* civic_reference = nullptr;
    std::vector<const GameCore::Definition::Resource_Harvest*> harvests{};
    std::vector<const GameCore::Definition::Improvement_ValidResource*> improvements{};

    [[nodiscard]] Simulation::PlotYield::Index TechIndex() const;
    [[nodiscard]] Simulation::PlotYield::Index CivicIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetResourceTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetResourceClassType() const;
    [[nodiscard]] const char* GetPeakEra() const;
    void SetResourceType(const char* value);
    void SetResourceClassType(const char* value);
    void SetPeakEra(const char* value);
    [[nodiscard]] Simulation::PlotYield::Index GetFrequency() const;
    void SetFrequency(Simulation::PlotYield::Index value);
    [[nodiscard]] Simulation::PlotYield::Index GetHappiness() const;
    void SetHappiness(Simulation::PlotYield::Index value);
    [[nodiscard]] Simulation::PlotYield::Index GetSeaFrequency() const;
    void SetSeaFrequency(Simulation::PlotYield::Index value);
    [[nodiscard]] const char* GetPrereqCivic() const;
    void SetPrereqCivic(const char* value);
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    void SetPrereqCivicReference(const Civic* value);
    [[nodiscard]] const char* GetPrereqTech() const;
    void SetPrereqTech(const char* value);
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    void SetPrereqTechReference(const Technology* value);
    [[nodiscard]] const std::vector<const GameCore::Definition::Resource_Harvest*>& GetHarvests() const;
    [[nodiscard]] const std::vector<const GameCore::Definition::Improvement_ValidResource*>& GetImprovementCollection() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetValidTerrains() const;
    [[nodiscard]] const std::vector<std::optional<Simulation::PlotYield::ResourceYield>>& GetYieldChangeCollection() const;

public:
    // XP2 declaration 0x20dff10
    const GameCore::Definition::UnitReferenceCollection & GetStrategicUnitCollection() const;
    // XP2 declaration 0x21d68a0
    const GameCore::Definition::ProjectReferenceCollection & GetResourceProjectCollection() const;
    void SetName(const char* value);
    // XP2 declaration 0x226b500
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAdjacentToLand(bool value);
    void SetIsClumped(bool value);
    void SetIsLakeEligible(bool value);
    void SetIsNoRiver(bool value);
    void SetIsRequiresRiver(bool value);
    void SetRevealedEra(std::int32_t value);
    // XP2 declaration 0x227fb50
    // XP2 declaration 0x227fc10
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    void SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection improvement_adjacent_resource_collection{};
    void SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
    GameCore::Definition::ProjectReferenceCollection resource_project_collection{};
    void SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
    GameCore::Definition::StartBiasResourceReferenceCollection start_bias_resource_collection{};
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    GameCore::Definition::UnitReferenceCollection strategic_unit_collection{};
    void SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
    GameCore::Definition::Resource_TradeRouteYieldReferenceCollection trade_route_yield_changes{};
    void SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    void SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
    const char* GetName() const;

    std::int32_t database_row_id{};
    bool clumped{};
    std::string display_name{};
    std::int32_t revealed_era{};
};

struct Resource_ValidFeature {
    std::string resource, feature;

    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetFeatureType() const;

public:
    void SetFeatureType(const char* value);
    void SetResourceType(const char* value);
    // XP2 declaration 0x226cf20
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    // XP2 declaration 0x227ff30
    // XP2 declaration 0x227ff60
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    std::int32_t database_row_id{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace Simulation::PlotYield {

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

}

namespace GameCore::AI {

// All definition arrays and references retain native collection order.
struct ValueManager {
    Simulation::PlotYield::YieldTypes types;
    std::vector<Simulation::PlotYield::Yield> yields{};
    std::vector<GameCore::Definition::Terrain> terrains{};
    std::vector<Simulation::PlotYield::BaseYieldRow<GameCore::Definition::Terrain_YieldChange>> terrain_changes{};
    std::vector<GameCore::Definition::Feature> features{};
    std::vector<Simulation::PlotYield::BaseYieldRow<GameCore::Definition::Feature_YieldChange>> feature_changes{};
    std::vector<GameCore::Definition::Resource> resources{};
    std::vector<std::optional<Simulation::PlotYield::Condition>> conditions{};
    std::vector<Simulation::PlotYield::Improvement> improvements{};
    std::vector<Simulation::PlotYield::Adjacency> adjacency{};
    std::vector<Simulation::PlotYield::Exclusion> excluded{};
    std::vector<Simulation::PlotYield::District> districts{};
    std::vector<Simulation::PlotYield::Building> buildings{};
    std::vector<Simulation::PlotYield::DroughtRule> district_xp2{}, improvement_xp2{};
    std::vector<Simulation::PlotYield::Index> great_person_classes{};
    Simulation::PlotYield::Index terrain_class_count = 0;
    Simulation::PlotYield::Index city_food = 2, city_production = 1, drought_loss = 1;
    std::vector<GameCore::Definition::Resource_ValidFeature> resource_features{};

    [[nodiscard]] bool AreSameOrReplacement(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second) const;
    [[nodiscard]] Simulation::PlotYield::Index NormalizeYields(Simulation::PlotYield::Index value_q8, Simulation::PlotYield::Index yield,
        std::optional<Simulation::PlotYield::Index> strategic_bonus_q8 = {}) const;

public:
    // XP2 declaration 0x21c2ee0
    // DWARF: static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21c3030
    // DWARF: static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const GameCore::AI::ValueManager::ModList & mods, GameCore::AI::AiMapChanges & changes);
    static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> & mods, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c31b0
    static GameCore::FixedPoint Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c4a50
    static GameCore::FixedPoint NormalizePseudoYields(GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21c4bf0
    static GameCore::FixedPoint DiscountIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21c4f40
    static GameCore::FixedPoint AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c53f0
    static GameCore::FixedPoint PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c5840
    static GameCore::FixedPoint Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    // XP2 declaration 0x21c6b00
    static GameCore::FixedPoint HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn);
    // XP2 declaration 0x21c7040
    static GameCore::FixedPoint CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21c71b0
    static GameCore::FixedPoint AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    // XP2 declaration 0x21c7290
    static GameCore::FixedPoint NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot);
    // XP2 declaration 0x21c77d0
    static GameCore::FixedPoint HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c7c50
    static GameCore::FixedPoint HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c7f90
    static GameCore::FixedPoint Value(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c8a90
    static GameCore::FixedPoint GainResourceValue(const GameCore::Player::Instance & player, GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c9530
    // DWARF: static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> > & policies, const Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> > & govts, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & policyMods, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & govtMods, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const std::vector<GameCore::PolicyTypes> & policies, const std::vector<GameCore::GovernmentTypes> & govts, const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & policyMods, const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & govtMods, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ca0b0
    static GameCore::FixedPoint DiscountTimedIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime);
    // XP2 declaration 0x21ca190
    // DWARF: static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ca260
    static GameCore::FixedPoint Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21cbfd0
    // DWARF: static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21ccc80
    static GameCore::FixedPoint NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cd260
    static GameCore::FixedPoint DiscountFixedAmount(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21cd4b0
    static GameCore::FixedPoint Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored);
    // XP2 declaration 0x21ce800
    static GameCore::FixedPoint CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint);
    // XP2 declaration 0x21cf190
    static GameCore::FixedPoint Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts);
    // XP2 declaration 0x21cf260
    static FixedPointT<8> CityValue(const GameCore::AI::CityKnowledge & cityKnowledge, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21cf6a0
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21cfab0
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0010
    // DWARF: static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0270
    static GameCore::FixedPoint NetValue(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21d0a00
    static GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21d0b10
    // DWARF: static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d0d00
    static GameCore::FixedPoint Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21d0ec0
    // DWARF: static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2130
    // DWARF: static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2470
    static GameCore::FixedPoint TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes);
    // XP2 declaration 0x21d2640
    static GameCore::FixedPoint AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d2860
    // DWARF: static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d2950
    static GameCore::FixedPoint WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3220
    static GameCore::FixedPoint WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3430
    static GameCore::FixedPoint WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d35e0
    // DWARF: static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const GameCore::AI::ValueManager::ModList * mods);
    static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const ::xp2::Type<"GameCore::AI::ValueManager::ModList"> * mods);
    // XP2 declaration 0x21d3720
    static GameCore::UnitTypes GetBuilderType();
    // XP2 declaration 0x21d3750
    static GameCore::FixedPoint GetBestTradeRouteValue(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21d3790
    static GameCore::FixedPoint LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
};

} // namespace GameCore::AI

namespace GameEffects {

struct PlotYieldData {
    std::vector<Simulation::PlotYield::Change> changes{};
    [[nodiscard]] Simulation::PlotYield::Index GetPlotYield(Simulation::PlotYield::Index yield) const;

    const GameCore::Map::IInstance::Plot* plot = nullptr;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPlot() const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlotIndex(const GameCore::Map::IInstance& map) const;
    [[nodiscard]] Simulation::PlotCoord GetPlotLocation() const;
    [[nodiscard]] std::vector<Simulation::PlotYield::Change> GetPlotYields() const;

public:
    // XP2 declaration 0x23f1c80
    static void Construct(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x243d770
    void Destruct();
};

} // namespace GameEffects

namespace Simulation::PlotYield {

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
    const GameCore::City::Buildings* buildings = nullptr;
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
        const GameCore::AI::ValueManager& defs, Index district, Index yield) const;

    [[nodiscard]] bool HasDistrict(const GameCore::AI::ValueManager& defs, Index type, bool complete,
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
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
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

}

namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::PlotYield {
struct Plot;

inline constexpr Hash root_properties = 0x7be9ccd7, improvement_properties = 0xd9a34c75,
    yield_changes = 0x877b95f0, directions = 0xf9fa9bc3;

using Property = ::Data::TypedVariant;
using PropertyMap = ::Data::TypedVariantMap;

}

namespace GameCore::Map::Improvement {

struct Instance {
    explicit Instance(const Simulation::PlotYield::Plot* owner);
    const Simulation::PlotYield::Plot* plot;
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Simulation::PlotYield::Index GetType() const;
    [[nodiscard]] bool IsPillaged() const;
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetProperties() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetDirections() const;
    [[nodiscard]] bool HasDirection(Simulation::PlotYield::Index direction) const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap* EditProperties();

private:
    friend struct Simulation::PlotYield::Plot;
    Simulation::PlotYield::Plot* editable = nullptr;

public:
    // XP2 declaration 0x2a3e760
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2a3e770
    GameCore::Map::Improvement::IDType GetID() const;
};

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

struct Plot {
    std::int8_t owner = -1;
    std::uint32_t city_id = 0xffffffff;
    const DistrictState* district = nullptr;
    std::int16_t wonder = -1, terrain = -1, feature = -1, resource = -1, improvement = -1;
    std::int16_t appeal = 0;
    bool impassable = false, pillaged = false, river = false;
    const GameCore::Map::River::Instance* floodplain_river = nullptr;
    const GameEffects::PlotYieldData* effects = nullptr;
    std::shared_ptr<PropertyMap> properties{};
    Index continent = -1;
    bool rough_feature = false, feature_volatile = false;

    [[nodiscard]] Index GetTerrainType() const;
    [[nodiscard]] Index GetOwner() const;
    [[nodiscard]] bool IsOwned() const;
    [[nodiscard]] Index GetWonderType() const;
    [[nodiscard]] bool IsInternalOnlyDistrict(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsHills(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsFlatlands(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsOpenGround(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsRoughGround(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsCanyon() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool HasSpecialImprovement() const;
    [[nodiscard]] bool IsForcedWorkedState() const;
    [[nodiscard]] bool IsKindOf(Hash type) const;
    void SetFeatureAsVolatile(bool);

    [[nodiscard]] static bool IsFinalKindOf(Hash type);
    [[nodiscard]] const PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] const PropertyMap& GetDynamicProperties(Hash key) const;
    [[nodiscard]] GameCore::Map::Improvement::Instance GetImprovement() const;
    [[nodiscard]] GameCore::Map::Improvement::Instance EditImprovement();
    [[nodiscard]] PropertyMap& EditDynamicProperties();
    [[nodiscard]] PropertyMap* EditDynamicProperties(Hash key);

    [[nodiscard]] Index GetCachedAppeal() const;
    void SetAppeal(Index value);
    [[nodiscard]] Index GetContinentType() const;
    [[nodiscard]] Index GetImprovementType() const;
    [[nodiscard]] bool IsImprovementPillaged() const;
    [[nodiscard]] bool IsGoodyHut(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsGoodyNotify(const GameCore::AI::ValueManager& defs) const;

    [[nodiscard]] Index GetDistrictType() const;
    [[nodiscard]] bool IsDistrictComplete() const;
    [[nodiscard]] bool IsDistrictPillaged() const;
    [[nodiscard]] bool IsCity(const GameCore::AI::ValueManager& defs) const;
    [[nodiscard]] bool IsWater(const GameCore::AI::ValueManager& defs) const;
    [[nodiscard]] bool IsNaturalWonder(const GameCore::AI::ValueManager& defs) const;
};

}

namespace GameCore::Cache::Map::Plot {

struct Instance : Simulation::PlotYield::Plot {
    GameCore::Map::IInstance::Plot plot{-1, Simulation::PlotCoord::Default()};
    // The host cache binds the owning map in place of Cache::Context::EditMap.
    GameCore::Cache::Map::Instance* parent = nullptr;
    const std::pair<const int, Simulation::Builder::Area>* area = nullptr;
    const GameCore::Map::Landmass::Instance* landmass = nullptr;
    const GameCore::Map::Region::Instance* region = nullptr;
    std::uint16_t resource_count = 0, layout = 0;
    std::int8_t units = 0, improvement_owner = -1, route = -1, route_era = -1;
    bool route_pillaged = false, bridged = false, starting = false, added = false;
    bool hills = false, adjacent_to_land = false;
    std::int8_t river_count = 0, river_crossings = 0, cliff_crossings = 0;
    std::array<std::int8_t, 3> flow{};
    std::uint8_t rivers = 0, cliffs = 0;
    GameCore::Map::Plot::Reflection::CacheVariants1 cache_variants{};
    std::uint16_t city_attribute_index = 0;
    std::unique_ptr<Simulation::PlotYield::PropertyMap> cached_properties;
    explicit Instance(GameCore::Map::IInstance::Plot identity) : plot(identity) {}
    [[nodiscard]] static bool IsFinalKindOf(Simulation::PlotYield::Hash type);

public:
    bool IsValidFoundLocation() const;
    Instance();
    virtual ~Instance();
    bool IsKindOf(unsigned int uiType) const;
    void Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData);
    void Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects);
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f82e0
    void Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8300
    // DWARF: void SetCachedProperties(uint hKey, const Data::VariantContainer & kContainer);
    void SetCachedProperties(unsigned int hKey, const ::xp2::Type<"Data::VariantContainer"> & kContainer);
    void ClearCachedProperties(unsigned int hKey);
    // XP2 declaration 0x27f8460
    void Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8470
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f8690
    void Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;
    // XP2 declaration 0x27f8890
    void Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27f8990
    void Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8a40
    void Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8a60
    void Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const;
    const GameCore::Cache::Map::Plot::CityAttributes & GetCityAttributes() const;
    GameCore::Cache::Map::Plot::CityAttributes & EditCityAttributes();
    void ClearCityAttributes();
    void InitializeCityAttributes();
    // XP2 declaration 0x27f8b90
    // DWARF: virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetDynamicProperties() const;
    // XP2 declaration 0x27f8bd0
    const GameCore::Map::IInstance & GetMap() const;
    // XP2 declaration 0x27f8be0
    GameCore::Map::IInstance & EditMap();
    // DWARF: const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties() const;
    // DWARF: const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties(uint hKey) const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties(unsigned int hKey) const;
    int GetWorkerCount() const;
    bool IsForcedWorkedState() const;
    int GetMovementCost() const;
    int GetDefenseModifier() const;
    int GetAppeal() const;
    bool IsChokepoint() const;
};

} // namespace GameCore::Cache::Map::Plot

namespace Simulation::PlotYield {

// Preserve the input plot identity for live queries and the native kind
// check for views whose location must be resolved against the current map.
struct PlotInput {
    const GameCore::Map::IInstance::Plot& plot;
    bool (*is_final_kind_of)(Hash);
    PlotInput(const GameCore::Map::IInstance::Plot& live) : plot(live), is_final_kind_of(Plot::IsFinalKindOf) {}
    PlotInput(const GameCore::Cache::Map::Plot::Instance& cache) : plot(cache.plot), is_final_kind_of(GameCore::Cache::Map::Plot::Instance::IsFinalKindOf) {}
};

struct MapChange {
    Index plot, district;
    [[nodiscard]] bool MatchesPlot(const GameCore::Map::IInstance::Plot& target) const;
    [[nodiscard]] bool MatchesOtherDistrictPlot(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] bool MatchesSpecificDistrictPlot(const GameCore::Map::IInstance::Plot&) const;
};

struct Contribution {
    Hash id;
    std::vector<Index> tiles;
};

struct PlotEffects {
    std::function<Hash(const GameCore::Map::IInstance::Plot&, const CityState*, Index improvement)> add;
    std::function<const GameEffects::PlotYieldData&(Hash)> get;
    std::function<void(Hash)> remove;
};

}

namespace GameCore::Map::Improvement {

struct Yields {
    Yields(const GameCore::Map::IInstance& map, const GameCore::AI::ValueManager& defs);

    const GameCore::Map::IInstance& map;
    const GameCore::AI::ValueManager& defs;
    std::vector<Simulation::PlotYield::Plot> plots; // Parallel to Map, in plot index order.
    Simulation::PlotYield::FeatureManager features{};
    Simulation::PlotYield::Climate climate{};
    Simulation::PlotYield::Players players{};
    // Live content layers take precedence over isolated Player::revealed inputs.
    const GameCore::Map::Player::Visibility::Manager* visibility = nullptr;
    [[nodiscard]] Simulation::PlotYield::Index ReadRevealedResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index plot) const;
    std::vector<Simulation::PlotYield::CityState> cities{};
    const GameCore::Game::Techs* techs = nullptr;
    const GameCore::Game::Culture* culture = nullptr;
    const Simulation::PlotYield::GreatPeople* great_people = nullptr; // Null if no game.
    const Simulation::PlotYield::PlotEffects* effects = nullptr; // Null if no game or effects manager.
    Simulation::PlotYield::Index local_observer = -1;
    std::function<Simulation::PlotYield::Index(const GameCore::Map::IInstance::Plot&)> unowned_appeal{};

    [[nodiscard]] Simulation::PlotYield::Index GetYield(Simulation::PlotYield::PlotInput input, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player,
        bool natural_only = false) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player,
        bool natural_only) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal(const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] bool IsWonderComplete(const Simulation::PlotYield::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetBuildingsAtLocation(const GameCore::City::Buildings& buildings,
        Simulation::PlotYield::Index plot, std::vector<Simulation::PlotYield::Index>& result) const;
    [[nodiscard]] bool IsResourceVisible(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetVisibleResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index CalculateYieldChangePerEarnedGreatPersonClassOnResource(
        Simulation::PlotYield::Index player, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index resource) const;
    [[nodiscard]] Simulation::PlotYield::Index GetNumDifferentTerrainTypesForCities(Simulation::PlotYield::Index player) const;
    [[nodiscard]] bool HasDroughtPrevention(const Simulation::PlotYield::CityState& city) const;

    [[nodiscard]] const Simulation::PlotYield::CityState* FindCity(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash id) const;

    // District overloads use whole units. Planning changes only affect the dynamic
    // adjacent-district bonus in GetPlayerDistrictYieldFrom.
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotCoord location,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerDistrictYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city, Simulation::PlotYield::Index district,
        Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromTerrain(Simulation::PlotYield::Index terrain, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromFeature(Simulation::PlotYield::Index feature, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromImprovement(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index amount,
        const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFromAdjacentDistrict(Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot* plot,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    void AccumulateAdjacentDistrict(Simulation::PlotYield::Index player, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& neighbor,
        std::span<const Simulation::PlotYield::MapChange> changes, Simulation::PlotYield::Index& total) const;

    [[nodiscard]] bool IsBonusValid(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerYieldFrom(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row, Simulation::PlotYield::Index yield,
        const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes = {},
        std::vector<Simulation::PlotYield::Index>* tiles = nullptr) const;
    // The three bonus helpers return signed Q8. Composition returns whole units.
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusTechYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusCivicYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerBonusYieldFromModifiers(Simulation::PlotYield::Index improvement,
        const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const;
    [[nodiscard]] Simulation::PlotYield::Index GetPlayerYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield,
        const GameCore::Map::IInstance::Plot* plot, std::vector<Simulation::PlotYield::Contribution>* contributions = nullptr) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
        std::vector<Simulation::PlotYield::Contribution>* contributions = nullptr) const;

private:
    [[nodiscard]] const Simulation::PlotYield::CityState* owning_city(const Simulation::PlotYield::Plot& plot) const;
    [[nodiscard]] const Simulation::PlotYield::Player& player_at(Simulation::PlotYield::Index player) const;
    [[nodiscard]] bool has_tech(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index tech) const;
    [[nodiscard]] bool has_civic(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index civic) const;

public:
    class YieldContributions;
    [[nodiscard]] Simulation::PlotYield::Index GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y,
        std::span<const Simulation::PlotYield::MapChange> changes = {}) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y) const;
    [[nodiscard]] Simulation::PlotYield::Index GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotCoord location) const;
    [[nodiscard]] GameCore::AdjacencyBonusTypes GetAdjacencyBonusType(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city,
        Simulation::PlotYield::Index district, const GameCore::Map::Plot::Instance& neighbor, Simulation::PlotYield::Index direction, Simulation::PlotYield::Index& subtype) const;
    // XP2 declaration 0x2a409a0
    String::Basic GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
};

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Borrow both inputs for as long as WorkerInputs::yield_rules is bound.
struct WorkerQuery {
    const GameCore::Map::Improvement::Yields& rules;
    std::span<const WorkerPlot> plots;
    [[nodiscard]] Index operator()(Index plot, Index yield, Index player) const;
};

} // namespace Simulation::PlotYield

namespace GameCore::Map::Improvement {

class Yields::YieldContributions {
public:
    // XP2 declaration 0x2a412e0
    YieldContributions();
    // XP2 declaration 0x2a412f0
    ~YieldContributions();
    // XP2 declaration 0x2a41530
    YieldContributions(Yields::YieldContributions &&);
private:
    unsigned int uiAdjacencyYieldChangeType;  // 0x0
    xp2::Type<"GameCore::Map::Improvement::Yields::PlotIndexArray"> kPlots;  // 0x8
};

} // namespace GameCore::Map::Improvement
