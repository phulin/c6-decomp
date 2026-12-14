#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x1fe51c0
    bool IsMustPurchase() const;
    // XP2 declaration 0x1fe51d0
    const GameCore::Definition::Yield * GetPurchaseYieldReference() const;
    // XP2 declaration 0x1fe5340
    const GameCore::Definition::BuildingReferenceCollection & GetDependentBuildingCollection() const;
    // XP2 declaration 0x200dd40
    uint32_t GetPurchaseYieldHash() const;
    // XP2 declaration 0x2112770
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21d5270
    const GameCore::Definition::Building_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x21d5450
    const GameCore::Definition::UnitReferenceCollection & GetUnitsPermittedCollection() const;
    // XP2 declaration 0x21ec670
    void SetAdjacentDistrict(const char * adjacentDistrict);
    // XP2 declaration 0x21ec6f0
    void SetAdjacentImprovement(const char * adjacentImprovement);
    // XP2 declaration 0x21ec760
    void SetAdjacentResource(const char * adjacentResource);
    // XP2 declaration 0x21ec7d0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x21ec840
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ec880
    void SetCityAdjacentTerrain(const char * cityAdjacentTerrain);
    // XP2 declaration 0x21ec8f0
    void SetDescription(const char * description);
    // XP2 declaration 0x21ec960
    void SetGovernmentTierRequirement(const char * governmentTierRequirement);
    // XP2 declaration 0x21ec9d0
    void SetName(const char * name);
    // XP2 declaration 0x21ec9f0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x21eca10
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21eca80
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x21ecaf0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21ecb60
    void SetPurchaseYield(const char * purchaseYield);
    // XP2 declaration 0x21ecbe0
    void SetQuote(const char * quote);
    // XP2 declaration 0x21ecc50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x21eccc0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2224640
    Building();
    // XP2 declaration 0x2224980
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2224990
    void SetIsAdjacentCapital(bool adjacentCapital);
    // XP2 declaration 0x22249b0
    void SetIsAdjacentToMountain(bool adjacentToMountain);
    // XP2 declaration 0x22249d0
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x22249f0
    void SetIsCapital(bool capital);
    // XP2 declaration 0x2224a10
    // DWARF: void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    void SetCitizenSlots(const xp2::Type<"GameCore::Optional<int>"> & citizenSlots);
    // XP2 declaration 0x2224a20
    // DWARF: void SetIsCoast(const GameCore::Optional<bool> & coast);
    void SetIsCoast(const xp2::Type<"GameCore::Optional<bool>"> & coast);
    // XP2 declaration 0x2224a50
    void SetCost(int32_t cost);
    // XP2 declaration 0x2224a60
    void SetDefenseModifier(int32_t defenseModifier);
    // XP2 declaration 0x2224a70
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x2224a90
    void SetEntertainment(int32_t entertainment);
    // XP2 declaration 0x2224aa0
    void SetGrantFortification(int32_t grantFortification);
    // XP2 declaration 0x2224ab0
    void SetHousing(int32_t housing);
    // XP2 declaration 0x2224ac0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x2224ae0
    void SetIsIsWonder(bool isWonder);
    // XP2 declaration 0x2224b00
    void SetMaintenance(int32_t maintenance);
    // XP2 declaration 0x2224b10
    void SetMaxPlayerInstances(int32_t maxPlayerInstances);
    // XP2 declaration 0x2224b20
    void SetMaxWorldInstances(int32_t maxWorldInstances);
    // XP2 declaration 0x2224b30
    void SetIsMustBeAdjacentLand(bool mustBeAdjacentLand);
    // XP2 declaration 0x2224b50
    void SetIsMustBeLake(bool mustBeLake);
    // XP2 declaration 0x2224b70
    void SetIsMustNotBeLake(bool mustNotBeLake);
    // XP2 declaration 0x2224b90
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x2224bb0
    // DWARF: void SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints);
    void SetOuterDefenseHitPoints(const xp2::Type<"GameCore::Optional<int>"> & outerDefenseHitPoints);
    // XP2 declaration 0x2224bc0
    void SetOuterDefenseStrength(int32_t outerDefenseStrength);
    // XP2 declaration 0x2224bd0
    void SetRegionalRange(int32_t regionalRange);
    // XP2 declaration 0x2224be0
    void SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver);
    // XP2 declaration 0x2224c00
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x2224c20
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x2224c40
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x2224c60
    // DWARF: void SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy);
    void SetIsUnlocksGovernmentPolicy(const xp2::Type<"GameCore::Optional<bool>"> & unlocksGovernmentPolicy);
    // XP2 declaration 0x2278f70
    // XP2 declaration 0x2279110
    virtual ~Building();
    // XP2 declaration 0x22845f0
    void SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference);
    // XP2 declaration 0x2284620
    void SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference);
    // XP2 declaration 0x2284650
    void SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference);
    // XP2 declaration 0x2284940
    void SetCitizenYieldChangesReference(GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x2284a00
    void SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
    // XP2 declaration 0x2284c90
    void SetDependentBuildingCollection(GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
    // XP2 declaration 0x2285010
    void SetGreatPersonPointsReference(GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x2285390
    void SetGreatWorkCollection(GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
    // XP2 declaration 0x2285710
    void SetMutuallyExclusiveBuildingReference(GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x22857d0
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x2285800
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2285830
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x2285860
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2285890
    void SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference);
    // XP2 declaration 0x2285b80
    void SetReplacedByCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x2285c40
    void SetReplacesCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x2285ed0
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    // XP2 declaration 0x2286250
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2286310
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22865a0
    void SetUnitsPermittedCollection(GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
    // XP2 declaration 0x2286660
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x22868f0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x2286c70
    void SetYieldChanges(GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x2286ff0
    void SetYieldDistrictCopyReference(GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
    // XP2 declaration 0x2287370
    void SetYieldsPerEra(GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
    // XP2 declaration 0x22b09e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231afa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    uint32_t m_AdjacentDistrictHash;  // 0x1c
    uint32_t m_PurchaseYieldHash;  // 0x20
    int32_t m_Cost;  // 0x24
    int32_t m_DefenseModifier;  // 0x28
    int32_t m_Entertainment;  // 0x2c
    int32_t m_GrantFortification;  // 0x30
    int32_t m_Housing;  // 0x34
    int32_t m_Maintenance;  // 0x38
    int32_t m_MaxPlayerInstances;  // 0x3c
    int32_t m_MaxWorldInstances;  // 0x40
    int32_t m_OuterDefenseStrength;  // 0x44
    int32_t m_RegionalRange;  // 0x48
    xp2::Type<"GameCore::Optional<int>"> m_CitizenSlots;  // 0x4c
    xp2::Type<"GameCore::Optional<int>"> m_OuterDefenseHitPoints;  // 0x54
    String::Basic m_BuildingType;  // 0x60
    String::Basic m_Name;  // 0x68
    String::Basic m_ObsoleteEra;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentDistrict;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentImprovement;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentResource;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CityAdjacentTerrain;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0xc8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GovernmentTierRequirement;  // 0xd8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0xe8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqDistrict;  // 0xf8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x108
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PurchaseYield;  // 0x118
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Quote;  // 0x128
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_QuoteAudio;  // 0x138
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0x148
    bool m_AdjacentCapital;  // 0x158
    bool m_AdjacentToMountain;  // 0x158
    bool m_AllowsHolyCity;  // 0x158
    bool m_Capital;  // 0x158
    bool m_EnabledByReligion;  // 0x158
    bool m_InternalOnly;  // 0x158
    bool m_IsWonder;  // 0x158
    bool m_MustBeAdjacentLand;  // 0x158
    bool m_MustBeLake;  // 0x159
    bool m_MustNotBeLake;  // 0x159
    bool m_MustPurchase;  // 0x159
    bool m_RequiresAdjacentRiver;  // 0x159
    bool m_RequiresPlacement;  // 0x159
    bool m_RequiresReligion;  // 0x159
    bool m_RequiresRiver;  // 0x159
    xp2::Type<"GameCore::Optional<bool>"> m_Coast;  // 0x15a
    xp2::Type<"GameCore::Optional<bool>"> m_UnlocksGovernmentPolicy;  // 0x15c
    const GameCore::Definition::District * m_AdjacentDistrictReference;  // 0x160
    const GameCore::Definition::Improvement * m_AdjacentImprovementReference;  // 0x168
    const GameCore::Definition::Resource * m_AdjacentResourceReference;  // 0x170
    GameCore::Definition::Building_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;  // 0x178
    const GameCore::Definition::Terrain * m_CityAdjacentTerrainReference;  // 0x190
    GameCore::Definition::BuildingReferenceCollection m_DependentBuildingCollection;  // 0x198
    GameCore::Definition::Building_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // 0x1b0
    GameCore::Definition::Building_GreatWorkReferenceCollection m_GreatWorkCollection;  // 0x1c8
    GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection m_MutuallyExclusiveBuildingReference;  // 0x1e0
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;  // 0x1f8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x210
    const GameCore::Definition::District * m_PrereqDistrictReference;  // 0x218
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x220
    const GameCore::Definition::Yield * m_PurchaseYieldReference;  // 0x228
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacedByCollection;  // 0x230
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacesCollection;  // 0x248
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;  // 0x260
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // 0x278
    const GameCore::Definition::Trait * m_TraitReference;  // 0x290
    GameCore::Definition::UnitReferenceCollection m_UnitsPermittedCollection;  // 0x298
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;  // 0x2b0
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // 0x2c8
    GameCore::Definition::Building_YieldChangeReferenceCollection m_YieldChanges;  // 0x2e0
    GameCore::Definition::Building_YieldDistrictCopyReferenceCollection m_YieldDistrictCopyReference;  // 0x2f8
    GameCore::Definition::Building_YieldPerEraReferenceCollection m_YieldsPerEra;  // 0x310
};

} // namespace xp2::GameCore::Definition
