#pragma once

#include "c6/civics.hpp"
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
#include <vector>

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

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain
public:
    // XP2 declaration 0x2271ee0
    Terrain();
    // XP2 declaration 0x2280d00
    // XP2 declaration 0x2280d70
    virtual ~Terrain();  // virtual slot 0
    // No separate body
    Terrain(const GameCore::Definition::Terrain &);
    // No separate body
    Terrain(GameCore::Definition::Terrain &&);
    // No separate body
    GameCore::Definition::Terrain & operator=(const GameCore::Definition::Terrain &);
    // No separate body
    GameCore::Definition::Terrain & operator=(GameCore::Definition::Terrain &&);
    // XP2 declaration 0x22821c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2271f70
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e3240  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b4b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20f4080  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3230  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2961070  stock definition
    int32 GetAntiquityPriority() const;
    // XP2 declaration 0x2271f80
    void SetAntiquityPriority(int32 antiquityPriority);
    // XP2 declaration 0x2271f90
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x2bcad90  stock definition
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x2271fa0
    void SetDefenseModifier(int32 defenseModifier);
    // XP2 declaration 0x2271fb0
    void SetIsHills(bool hills);
    // XP2 declaration 0x2d19d50  stock definition
    bool IsImpassable() const;
    // XP2 declaration 0x2271fc0
    void SetIsImpassable(bool impassable);
    // No separate body
    int32 GetInfluenceCost() const;
    // XP2 declaration 0x2271fd0
    void SetInfluenceCost(int32 influenceCost);
    // XP2 declaration 0x2d61540
    bool IsMountain() const;
    // XP2 declaration 0x2271fe0
    void SetIsMountain(bool mountain);
    // XP2 declaration 0x2271ff0
    void SetMovementCost(int32 movementCost);
    // XP2 declaration 0x295ba70
    const char * GetName() const;
    // XP2 declaration 0x2219be0
    void SetName(const char * name);
    // XP2 declaration 0x2bcadd0  stock definition
    bool IsShallowWater() const;
    // XP2 declaration 0x2272000
    void SetIsShallowWater(bool shallowWater);
    // XP2 declaration 0x2272010
    void SetSightModifier(int32 sightModifier);
    // XP2 declaration 0x2272020
    void SetSightThroughModifier(int32 sightThroughModifier);
    // XP2 declaration 0x2bf69d0  stock definition
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x2219c00
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2bcadc0  stock definition
    bool IsWater() const;
    // XP2 declaration 0x2272030
    void SetIsWater(bool water);
    // No separate body
    const GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection & GetImprovementAdjacentTerrainCollection() const;
    // XP2 declaration 0x2322840
    void SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
    // XP2 declaration 0x2194cd0
    const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x2322b20
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
    // No separate body
    const GameCore::Definition::StartBiasTerrainReferenceCollection & GetStartBiasTerrainCollection() const;
    // XP2 declaration 0x2322be0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x2427270  stock definition
    const GameCore::Definition::TerrainClassReferenceCollection & GetTerrainClasses() const;
    // XP2 declaration 0x2322ed0
    void SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
    // No separate body
    const GameCore::Definition::ResourceReferenceCollection & GetValidResources() const;
    // XP2 declaration 0x23231f0
    void SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources);
    // XP2 declaration 0x231e980
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct Feature {
    Hash hash;
    bool natural_wonder = false;
    bool double_adjacent_terrain = false;
    std::vector<Change> adjacent{};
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

#if 0 // XP2 scaffold
// GameCore::Definition::Feature
public:
    // XP2 declaration 0x2233700
    Feature();
    // XP2 declaration 0x227bce0
    // XP2 declaration 0x227bdd0
    virtual ~Feature();  // virtual slot 0
    // No separate body
    Feature(const GameCore::Definition::Feature &);
    // No separate body
    Feature(GameCore::Definition::Feature &&);
    // No separate body
    GameCore::Definition::Feature & operator=(const GameCore::Definition::Feature &);
    // No separate body
    GameCore::Definition::Feature & operator=(GameCore::Definition::Feature &&);
    // XP2 declaration 0x2281fe0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22338a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe8250  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cac00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe7fb0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e32b0  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAddCivic() const;
    // No separate body
    uint32 GetAddCivicHash() const;
    // XP2 declaration 0x21f8940
    void SetAddCivic(const char * addCivic);
    // XP2 declaration 0x22338b0
    void SetIsAddsFreshWater(bool addsFreshWater);
    // No separate body
    bool IsAdjacent() const;
    // XP2 declaration 0x22338d0
    void SetIsAdjacent(bool adjacent);
    // XP2 declaration 0x2961080  stock definition
    int32 GetAntiquityPriority() const;
    // XP2 declaration 0x22338f0
    void SetAntiquityPriority(int32 antiquityPriority);
    // XP2 declaration 0x2233900
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x2d19be0  stock definition
    bool IsCoast() const;
    // XP2 declaration 0x2233910
    void SetIsCoast(bool coast);
    // XP2 declaration 0x2d19cf0  stock definition
    const char * GetCustomPlacement() const;
    // XP2 declaration 0x21f89c0
    void SetCustomPlacement(const char * customPlacement);
    // XP2 declaration 0x2143420  stock definition
    int32 GetDangerValue() const;
    // XP2 declaration 0x2233930
    void SetDangerValue(int32 dangerValue);
    // XP2 declaration 0x2bcada0  stock definition
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x2233940
    void SetDefenseModifier(int32 defenseModifier);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f8a20
    void SetDescription(const char * description);
    // XP2 declaration 0x2bf6a00  stock definition
    bool IsDoubleAdjacentTerrainYield() const;
    // XP2 declaration 0x2233950
    void SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield);
    // XP2 declaration 0x20a11a0  stock definition
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f8a80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2d19bc0  stock definition
    bool IsFollowRulesInWB() const;
    // XP2 declaration 0x2233970
    void SetIsFollowRulesInWB(bool followRulesInWB);
    // XP2 declaration 0x2233990
    void SetIsForest(bool forest);
    // XP2 declaration 0x2d19d60  stock definition
    bool IsImpassable() const;
    // XP2 declaration 0x22339b0
    void SetIsImpassable(bool impassable);
    // XP2 declaration 0x2d19920  stock definition
    bool IsLake() const;
    // XP2 declaration 0x22339d0
    void SetIsLake(bool lake);
    // XP2 declaration 0x2d19c20  stock definition
    int32 GetMaxDistanceLand() const;
    // XP2 declaration 0x22339f0
    void SetMaxDistanceLand(int32 maxDistanceLand);
    // XP2 declaration 0x2d19c30  stock definition
    int32 GetMinDistanceLand() const;
    // XP2 declaration 0x2233a00
    void SetMinDistanceLand(int32 minDistanceLand);
    // XP2 declaration 0x2d19cc0  stock definition
    int32 GetMinDistanceNW() const;
    // XP2 declaration 0x2233a10
    void SetMinDistanceNW(int32 minDistanceNW);
    // XP2 declaration 0x2bcad70  stock definition
    int32 GetMovementChange() const;
    // XP2 declaration 0x2233a20
    void SetMovementChange(int32 movementChange);
    // XP2 declaration 0x285fc90
    const char * GetName() const;
    // XP2 declaration 0x21f8ac0
    void SetName(const char * name);
    // XP2 declaration 0x2194af0  stock definition
    bool IsNaturalWonder() const;
    // XP2 declaration 0x2233a30
    void SetIsNaturalWonder(bool naturalWonder);
    // XP2 declaration 0x2d19c10  stock definition
    bool IsNoAdjacentFeatures() const;
    // XP2 declaration 0x2233a50
    void SetIsNoAdjacentFeatures(bool noAdjacentFeatures);
    // XP2 declaration 0x2d19bd0  stock definition
    bool IsNoCoast() const;
    // XP2 declaration 0x2233a70
    void SetIsNoCoast(bool noCoast);
    // XP2 declaration 0x2233a90
    void SetIsNoResource(bool noResource);
    // XP2 declaration 0x2d19bf0  stock definition
    bool IsNoRiver() const;
    // XP2 declaration 0x2233ab0
    void SetIsNoRiver(bool noRiver);
    // No separate body
    bool IsNotCliff() const;
    // XP2 declaration 0x2233ad0
    void SetIsNotCliff(bool notCliff);
    // No separate body
    bool IsNotNearFeature() const;
    // XP2 declaration 0x2233af0
    void SetIsNotNearFeature(bool notNearFeature);
    // No separate body
    const char * GetQuote() const;
    // XP2 declaration 0x21f8ae0
    void SetQuote(const char * quote);
    // No separate body
    const char * GetQuoteAudio() const;
    // XP2 declaration 0x21f8b50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x1fe25e0  stock definition
    bool IsRemovable() const;
    // XP2 declaration 0x2233b10
    void SetIsRemovable(bool removable);
    // No separate body
    const char * GetRemoveTech() const;
    // No separate body
    uint32 GetRemoveTechHash() const;
    // XP2 declaration 0x21f8bc0
    void SetRemoveTech(const char * removeTech);
    // XP2 declaration 0x2d19c00  stock definition
    bool IsRequiresRiver() const;
    // XP2 declaration 0x2233b30
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x28bdf10  stock definition
    bool IsSettlement() const;
    // XP2 declaration 0x2233b50
    void SetIsSettlement(bool settlement);
    // XP2 declaration 0x2233b70
    void SetSightThroughModifier(int32 sightThroughModifier);
    // XP2 declaration 0x2d19910  stock definition
    int32 GetTiles() const;
    // XP2 declaration 0x2233b80
    void SetTiles(int32 tiles);
    // XP2 declaration 0x22929d0
    void SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference);
    // XP2 declaration 0x2d19c70  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetAdjacentFeatures() const;
    // XP2 declaration 0x2292a00
    void SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
    // XP2 declaration 0x2d19c40  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetAdjacentTerrains() const;
    // XP2 declaration 0x2292a30
    void SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
    // XP2 declaration 0x2bf6a90  stock definition
    const GameCore::Definition::Feature_AdjacentYieldReferenceCollection & GetAdjacentYields() const;
    // XP2 declaration 0x2292d20
    void SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
    // XP2 declaration 0x21d6780  stock definition
    const GameCore::Definition::Feature_RemoveReferenceCollection & GetFeatureRemoveCollection() const;
    // XP2 declaration 0x22930a0
    void SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
    // XP2 declaration 0x2d19c80  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetNotAdjacentTerrains() const;
    // XP2 declaration 0x2293160
    void SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
    // XP2 declaration 0x2d19ca0  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetNotNearFeatures() const;
    // XP2 declaration 0x2293190
    void SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
    // XP2 declaration 0x26d1570  stock definition
    const GameCore::Definition::Technology * GetRemoveTechReference() const;
    // XP2 declaration 0x22931c0
    void SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference);
    // No separate body
    const GameCore::Definition::StartBiasFeatureReferenceCollection & GetStartBiasFeatureCollection() const;
    // XP2 declaration 0x22931f0
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    // XP2 declaration 0x22934e0
    void SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
    // XP2 declaration 0x2d19cb0  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x22935a0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d6720
    const GameCore::Definition::Feature_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2293890
    void SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x231bf00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct Resource {
    Hash hash;
    Hash class_hash;
    std::string class_name;
    Index tech = -1, civic = -1;
    std::vector<std::optional<Change>> changes{};
    std::string name{};
    std::vector<Index> valid_terrains{};
    bool no_river = false, lake_eligible = false, requires_river = false, adjacent_land = false;

    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsLakeEligible() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsAdjacentToLand() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Resource
public:
    // XP2 declaration 0x226b500
    Resource();
    // XP2 declaration 0x227fb50
    // XP2 declaration 0x227fc10
    virtual ~Resource();  // virtual slot 0
    // No separate body
    Resource(const GameCore::Definition::Resource &);
    // No separate body
    Resource(GameCore::Definition::Resource &&);
    // No separate body
    GameCore::Definition::Resource & operator=(const GameCore::Definition::Resource &);
    // No separate body
    GameCore::Definition::Resource & operator=(GameCore::Definition::Resource &&);
    // XP2 declaration 0x2283780
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226b640
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fcd1c0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fccb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe7d70  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e33f0  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x226b650
    void SetIsAdjacentToLand(bool adjacentToLand);
    // No separate body
    bool IsClumped() const;
    // XP2 declaration 0x226b660
    void SetIsClumped(bool clumped);
    // XP2 declaration 0x2d85380
    int32 GetFrequency() const;
    // XP2 declaration 0x226b670
    void SetFrequency(int32 frequency);
    // XP2 declaration 0x2be57c0  stock definition
    int32 GetHappiness() const;
    // XP2 declaration 0x226b680
    void SetHappiness(int32 happiness);
    // XP2 declaration 0x226b690
    void SetIsLakeEligible(bool lakeEligible);
    // XP2 declaration 0x264cae0
    const char * GetName() const;
    // XP2 declaration 0x2215160
    void SetName(const char * name);
    // XP2 declaration 0x226b6a0
    void SetIsNoRiver(bool noRiver);
    // XP2 declaration 0x2be57d0  stock definition
    const char * GetPeakEra() const;
    // XP2 declaration 0x2215180
    void SetPeakEra(const char * peakEra);
    // XP2 declaration 0x2b74d70  stock definition
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x22151a0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x242bf60  stock definition
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2215200
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x226b6b0
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x20f3600  stock definition
    const char * GetResourceClassType() const;
    // XP2 declaration 0x2215260
    void SetResourceClassType(const char * resourceClassType);
    // XP2 declaration 0x1fe6ad0  stock definition
    const char * GetResourceType() const;
    // XP2 declaration 0x20dfa00  stock definition
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x22152a0
    void SetResourceType(const char * resourceType);
    // No separate body
    int32 GetRevealedEra() const;
    // XP2 declaration 0x226b6c0
    void SetRevealedEra(int32 revealedEra);
    // XP2 declaration 0x2d85390  stock definition
    int32 GetSeaFrequency() const;
    // XP2 declaration 0x226b6d0
    void SetSeaFrequency(int32 seaFrequency);
    // XP2 declaration 0x21d5560  stock definition
    const GameCore::Definition::Resource_HarvestReferenceCollection & GetHarvests() const;
    // XP2 declaration 0x231fb50
    void SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
    // No separate body
    const GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection & GetImprovementAdjacentResourceCollection() const;
    // XP2 declaration 0x231fc10
    void SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
    // XP2 declaration 0x2194c70  stock definition
    const GameCore::Definition::Improvement_ValidResourceReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x231fc40
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
    // XP2 declaration 0x2b74860  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x231fc70
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x242bf90  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x231fca0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d68a0
    const GameCore::Definition::ProjectReferenceCollection & GetResourceProjectCollection() const;
    // XP2 declaration 0x231fcd0
    void SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
    // No separate body
    const GameCore::Definition::StartBiasResourceReferenceCollection & GetStartBiasResourceCollection() const;
    // XP2 declaration 0x231fd00
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    // XP2 declaration 0x20dff10
    const GameCore::Definition::UnitReferenceCollection & GetStrategicUnitCollection() const;
    // XP2 declaration 0x231fd30
    void SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
    // No separate body
    const GameCore::Definition::Resource_TradeRouteYieldReferenceCollection & GetTradeRouteYieldChanges() const;
    // XP2 declaration 0x2320020
    void SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x2d0cc80  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x23200e0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d6820  stock definition
    const GameCore::Definition::Resource_YieldChangeReferenceCollection & GetYieldChangeCollection() const;
    // XP2 declaration 0x23203d0
    void SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
    // XP2 declaration 0x231dd80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct ResourceFeature {
    std::string resource, feature;

    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetFeatureType() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ValidFeature
public:
    // XP2 declaration 0x226cf20
    ResourceFeature();
    // XP2 declaration 0x227ff30
    // XP2 declaration 0x227ff60
    virtual ~ResourceFeature();  // virtual slot 0
    // No separate body
    ResourceFeature(const GameCore::Definition::Resource_ValidFeature &);
    // No separate body
    ResourceFeature(GameCore::Definition::Resource_ValidFeature &&);
    // No separate body
    GameCore::Definition::Resource_ValidFeature & operator=(const GameCore::Definition::Resource_ValidFeature &);
    // No separate body
    GameCore::Definition::Resource_ValidFeature & operator=(GameCore::Definition::Resource_ValidFeature &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cf80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff3f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2216620
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2216640
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231df80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
#endif // XP2 scaffold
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
    std::vector<BaseChange> terrain_changes{};
    std::vector<Feature> features{};
    std::vector<BaseChange> feature_changes{};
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

#if 0 // XP2 scaffold
// GameCore::AI::ValueManager
public:
    // XP2 declaration 0x21c2ee0
    static GameCore::FixedPoint Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21c31b0
    static GameCore::FixedPoint Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21c7290
    static GameCore::FixedPoint NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot);
    // XP2 declaration 0x21c9530
    static GameCore::FixedPoint Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> > & policies, const Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> > & govts, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & policyMods, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & govtMods, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21ca190
    static GameCore::FixedPoint Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21ca260
    static GameCore::FixedPoint Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21ccc80
    static GameCore::FixedPoint NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cd4b0
    static GameCore::FixedPoint Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored);
    // XP2 declaration 0x21cf6a0
    static GameCore::FixedPoint Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21cfab0
    static GameCore::FixedPoint Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21d0010
    static GameCore::FixedPoint Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21c7f90
    static GameCore::FixedPoint Value(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21d0270
    static GameCore::FixedPoint NetValue(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21d0b10
    static GameCore::FixedPoint Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21cbfd0
    static GameCore::FixedPoint Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21d0d00
    static GameCore::FixedPoint Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21d0ec0
    static GameCore::FixedPoint Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21d2130
    static GameCore::FixedPoint Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21c5840
    static GameCore::FixedPoint Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
    // XP2 declaration 0x21cf190
    static GameCore::FixedPoint Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts);
    // XP2 declaration 0x21ce800
    static GameCore::FixedPoint CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint);
    // XP2 declaration 0x21d35e0
    static GameCore::FixedPoint InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21c4a50
    static GameCore::FixedPoint NormalizePseudoYields(GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21cd260
    static GameCore::FixedPoint DiscountFixedAmount(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21c4bf0
    static GameCore::FixedPoint DiscountIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time);
    // XP2 declaration 0x21ca0b0
    static GameCore::FixedPoint DiscountTimedIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime);
    // XP2 declaration 0x21c8a90
    static GameCore::FixedPoint GainResourceValue(const GameCore::Player::Instance & player, GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c6b00
    static GameCore::FixedPoint HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn);
    // XP2 declaration 0x21c4f40
    static GameCore::FixedPoint AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21c53f0
    static GameCore::FixedPoint PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21cf260
    static GameCore::FixedPoint CityValue(const GameCore::AI::CityKnowledge & cityKnowledge, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21c7040
    static GameCore::FixedPoint CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city);
    // XP2 declaration 0x21d3750
    static GameCore::FixedPoint GetBestTradeRouteValue(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21d2470
    static GameCore::FixedPoint TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes);
    // XP2 declaration 0x21d3790
    static GameCore::FixedPoint LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn);
    // XP2 declaration 0x21d2640
    static GameCore::FixedPoint AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d2860
    static GameCore::FixedPoint AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const c6::plot_yield::Definitions::ModList * mods);
    // XP2 declaration 0x21d2950
    static GameCore::FixedPoint WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3220
    static GameCore::FixedPoint WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x21d3430
    static GameCore::FixedPoint WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
private:
    // XP2 declaration 0x21c77d0
    static GameCore::FixedPoint HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c7c50
    static GameCore::FixedPoint HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c3030
    static GameCore::FixedPoint ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const c6::plot_yield::Definitions::ModList & mods, GameCore::AI::AiMapChanges & changes);
    // XP2 declaration 0x21d3720
    static GameCore::UnitTypes GetBuilderType();
    // XP2 declaration 0x21d0a00
    static GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21c71b0
    static GameCore::FixedPoint AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city);
#endif // XP2 scaffold
};

struct PlotYieldData {
    std::vector<Change> changes{};
    [[nodiscard]] Index GetPlotYield(Index yield) const;

#if 0 // XP2 scaffold
// GameEffects::PlotYieldData
// Native 0x0: const GameCore::City::Instance * m_pCity;
// Native 0x8: const GameCore::Map::Plot::Instance * m_pPlot;
// Native 0x10: const GameCore::ImprovementTypes m_eImprovementOverride;
// Native 0x18: std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > > m_PlotYields;
public:
    // XP2 declaration 0x23f1c80
    PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x243d770
    ~PlotYieldData();
    // No separate body
    PlotYieldData(const GameEffects::PlotYieldData &);
    // No separate body
    PlotYieldData(GameEffects::PlotYieldData &&);
    // No separate body
    GameEffects::PlotYieldData & operator=(const GameEffects::PlotYieldData &);
    // No separate body
    GameEffects::PlotYieldData & operator=(GameEffects::PlotYieldData &&);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ee2e0  stock effect-adapter
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2342580  stock effect-adapter
    GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ee420  stock effect-adapter
    GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23f1ce0
    std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > > GetPlotYields() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Instance
public:
    // No separate body
    ImprovementInstance();
    // XP2 declaration 0x2a3e760
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2a3e770
    GameCore::Map::Improvement::IDType GetID() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Plot::Instance
public:
    // XP2 declaration 0x27f7df0
    CachedPlot();
    // XP2 declaration 0x27f7e20
    // XP2 declaration 0x27f7e50
    virtual ~CachedPlot();  // virtual slot 0
    // XP2 declaration 0x27f7e70
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x27f8c90
    virtual int GetMovementCost() const;  // virtual slot 4
    // XP2 declaration 0x27f8ca0
    virtual int GetDefenseModifier() const;  // virtual slot 5
    // XP2 declaration 0x27f8cb0
    virtual int GetAppeal() const;  // virtual slot 6
    // XP2 declaration 0x27f8b30
    virtual const GameCore::Cache::Map::Plot::CityAttributes & GetCityAttributes() const;  // virtual slot 7
    // XP2 declaration 0x27f8b40
    virtual GameCore::Cache::Map::Plot::CityAttributes & EditCityAttributes();  // virtual slot 8
    // XP2 declaration 0x27f8b90
    virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties() const;  // virtual slot 10
    // XP2 declaration 0x27f8bd0
    virtual const GameCore::Map::IInstance & GetMap() const;  // virtual slot 14
    // XP2 declaration 0x27f8be0
    virtual GameCore::Map::IInstance & EditMap();  // virtual slot 15
    // XP2 declaration 0x27f7e90
    void Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f81c0
    void Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8250
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f82e0
    void Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8460
    void Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2cc9c40
    bool IsChokepoint() const;
    // XP2 declaration 0x27f8c60
    int GetWorkerCount() const;
    // XP2 declaration 0x27993a0
    bool IsValidFoundLocation() const;
    // XP2 declaration 0x27f8c70
    bool IsForcedWorkedState() const;
    // XP2 declaration 0x27f8bf0
    const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties() const;
    // XP2 declaration 0x27f8c10
    const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties(uint hKey) const;
    // XP2 declaration 0x27f8300
    void SetCachedProperties(uint hKey, const Data::VariantContainer & kContainer);
    // XP2 declaration 0x27f8440
    void ClearCachedProperties(uint hKey);
    // XP2 declaration 0x27f8670
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f7f40
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27f8040
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f8470
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData);
    // XP2 declaration 0x27f80f0
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData);
    // XP2 declaration 0x27f8a40
    void Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8890
    void Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27f8990
    void Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8690
    void Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;
    // XP2 declaration 0x27f8a60
    void Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const;
protected:
    // XP2 declaration 0x27f8b60
    virtual void ClearCityAttributes();  // virtual slot 17
    // XP2 declaration 0x27f8b80
    virtual void InitializeCityAttributes();  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Yields
public:
    // XP2 declaration 0x2a3e910
    int GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ed30
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const;
    // XP2 declaration 0x2a3edf0
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const;
    // XP2 declaration 0x2a40190
    GameCore::AdjacencyBonusTypes GetAdjacencyBonusType(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes eDirection, int & iSubType) const;
    // XP2 declaration 0x2a409a0
    String::Basic GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
#endif // XP2 scaffold
};

// Borrow both inputs for as long as WorkerInputs::get_yield is bound.
struct WorkerQuery {
    const Rules& rules;
    std::span<const WorkerPlot> plots;
    [[nodiscard]] Index operator()(Index plot, Index yield, Index player) const;
};

} // namespace c6::plot_yield
