#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/BuildingReplaceReferenceCollection.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/Building_GreatPersonPointReferenceCollection.hpp"
#include "GameCore/Definition/Building_GreatWorkReferenceCollection.hpp"
#include "GameCore/Definition/Building_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyReferenceCollection.hpp"
#include "GameCore/Definition/Building_YieldPerEraReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/FeatureReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingReferenceCollection.hpp"
#include "GameCore/Definition/StartingBuildingReferenceCollection.hpp"
#include "GameCore/Definition/TerrainReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Building final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_AdjacentDistrictHash;
    uint32 m_PurchaseYieldHash;
    int32 m_Cost;
    int32 m_DefenseModifier;
    int32 m_Entertainment;
    int32 m_GrantFortification;
    int32 m_Housing;
    int32 m_Maintenance;
    int32 m_MaxPlayerInstances;
    int32 m_MaxWorldInstances;
    int32 m_OuterDefenseStrength;
    int32 m_RegionalRange;
    GameCore::Optional<int> m_CitizenSlots;
    GameCore::Optional<int> m_OuterDefenseHitPoints;
    ::String::Basic m_BuildingType;
    ::String::Basic m_Name;
    ::String::Basic m_ObsoleteEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentImprovement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentResource;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CityAdjacentTerrain;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GovernmentTierRequirement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PurchaseYield;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Quote;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_QuoteAudio;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    bool m_AdjacentCapital : 1;
    bool m_AdjacentToMountain : 1;
    bool m_AllowsHolyCity : 1;
    bool m_Capital : 1;
    bool m_EnabledByReligion : 1;
    bool m_InternalOnly : 1;
    bool m_IsWonder : 1;
    bool m_MustBeAdjacentLand : 1;
    bool m_MustBeLake : 1;
    bool m_MustNotBeLake : 1;
    bool m_MustPurchase : 1;
    bool m_RequiresAdjacentRiver : 1;
    bool m_RequiresPlacement : 1;
    bool m_RequiresReligion : 1;
    bool m_RequiresRiver : 1;
    GameCore::Optional<bool> m_Coast;
    GameCore::Optional<bool> m_UnlocksGovernmentPolicy;
    const GameCore::Definition::District * m_AdjacentDistrictReference;
    const GameCore::Definition::Improvement * m_AdjacentImprovementReference;
    const GameCore::Definition::Resource * m_AdjacentResourceReference;
    GameCore::Definition::Building_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;
    const GameCore::Definition::Terrain * m_CityAdjacentTerrainReference;
    GameCore::Definition::BuildingReferenceCollection m_DependentBuildingCollection;
    GameCore::Definition::Building_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;
    GameCore::Definition::Building_GreatWorkReferenceCollection m_GreatWorkCollection;
    GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection m_MutuallyExclusiveBuildingReference;
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::District * m_PrereqDistrictReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Yield * m_PurchaseYieldReference;
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacedByCollection;
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacesCollection;
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;
    const GameCore::Definition::Trait * m_TraitReference;
    GameCore::Definition::UnitReferenceCollection m_UnitsPermittedCollection;
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;
    GameCore::Definition::Building_YieldChangeReferenceCollection m_YieldChanges;
    GameCore::Definition::Building_YieldDistrictCopyReferenceCollection m_YieldDistrictCopyReference;
    GameCore::Definition::Building_YieldPerEraReferenceCollection m_YieldsPerEra;
public:
    // XP2 declaration 0x2224640
    Building() = default;
    // XP2 declaration 0x2278f70
    // XP2 declaration 0x2279110
    virtual ~Building();
    Building(const GameCore::Definition::Building &);
    Building(GameCore::Definition::Building &&);
    GameCore::Definition::Building & operator=(const GameCore::Definition::Building &);
    GameCore::Definition::Building & operator=(GameCore::Definition::Building &&);
    // XP2 declaration 0x2112770
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2224980
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccc60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b09e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe5b70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2be0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e3b0
    bool IsAdjacentCapital() const;
    // XP2 declaration 0x2224990
    void SetIsAdjacentCapital(bool adjacentCapital);
    const char * GetAdjacentDistrict() const;
    uint32 GetAdjacentDistrictHash() const;
    // XP2 declaration 0x21ec670
    void SetAdjacentDistrict(const char * adjacentDistrict);
    const char * GetAdjacentImprovement() const;
    // XP2 declaration 0x21ec6f0
    void SetAdjacentImprovement(const char * adjacentImprovement);
    const char * GetAdjacentResource() const;
    // XP2 declaration 0x21ec760
    void SetAdjacentResource(const char * adjacentResource);
    // XP2 declaration 0x2a3e3a0
    bool IsAdjacentToMountain() const;
    // XP2 declaration 0x22249b0
    void SetIsAdjacentToMountain(bool adjacentToMountain);
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21ec7d0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x28c52f0
    bool IsAllowsHolyCity() const;
    // XP2 declaration 0x22249d0
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x1fe4af0
    const char * GetBuildingType() const;
    // XP2 declaration 0x20a1260
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ec840
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x285fb70
    bool IsCapital() const;
    // XP2 declaration 0x22249f0
    void SetIsCapital(bool capital);
    // XP2 declaration 0x2871030
    GameCore::Optional<int> GetCitizenSlots() const;
    // XP2 declaration 0x2224a10
    void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    // XP2 declaration 0x285fbb0
    const char * GetCityAdjacentTerrain() const;
    // XP2 declaration 0x21ec880
    void SetCityAdjacentTerrain(const char * cityAdjacentTerrain);
    // XP2 declaration 0x2a3e340
    GameCore::Optional<bool> IsCoast() const;
    // XP2 declaration 0x2224a20
    void SetIsCoast(const GameCore::Optional<bool> & coast);
    // XP2 declaration 0x2003800
    int32 GetCost() const;
    // XP2 declaration 0x2224a50
    void SetCost(int32 cost);
    // XP2 declaration 0x1fe4c50
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x2224a60
    void SetDefenseModifier(int32 defenseModifier);
    const char * GetDescription() const;
    // XP2 declaration 0x21ec8f0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e3a80
    bool IsEnabledByReligion() const;
    // XP2 declaration 0x2224a70
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x21d5370
    int32 GetEntertainment() const;
    // XP2 declaration 0x2224a90
    void SetEntertainment(int32 entertainment);
    // XP2 declaration 0x285fc20
    const char * GetGovernmentTierRequirement() const;
    // XP2 declaration 0x21ec960
    void SetGovernmentTierRequirement(const char * governmentTierRequirement);
    // XP2 declaration 0x2c439f0
    int32 GetGrantFortification() const;
    // XP2 declaration 0x2224aa0
    void SetGrantFortification(int32 grantFortification);
    // XP2 declaration 0x21d5460
    int32 GetHousing() const;
    // XP2 declaration 0x2224ab0
    void SetHousing(int32 housing);
    // XP2 declaration 0x285fb60
    bool IsInternalOnly() const;
    // XP2 declaration 0x2224ac0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x1fe2990
    bool IsIsWonder() const;
    // XP2 declaration 0x2224ae0
    void SetIsIsWonder(bool isWonder);
    // XP2 declaration 0x21d5360
    int32 GetMaintenance() const;
    // XP2 declaration 0x2224b00
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x1fe2ad0
    int32 GetMaxPlayerInstances() const;
    // XP2 declaration 0x2224b10
    void SetMaxPlayerInstances(int32 maxPlayerInstances);
    // XP2 declaration 0x1fe2ac0
    int32 GetMaxWorldInstances() const;
    // XP2 declaration 0x2224b20
    void SetMaxWorldInstances(int32 maxWorldInstances);
    // XP2 declaration 0x2a3e380
    bool IsMustBeAdjacentLand() const;
    // XP2 declaration 0x2224b30
    void SetIsMustBeAdjacentLand(bool mustBeAdjacentLand);
    // XP2 declaration 0x2a3e370
    bool IsMustBeLake() const;
    // XP2 declaration 0x2224b50
    void SetIsMustBeLake(bool mustBeLake);
    // XP2 declaration 0x2a3e390
    bool IsMustNotBeLake() const;
    // XP2 declaration 0x2224b70
    void SetIsMustNotBeLake(bool mustNotBeLake);
    // XP2 declaration 0x1fe51c0
    bool IsMustPurchase() const;
    // XP2 declaration 0x2224b90
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x21e3a90
    const char * GetName() const;
    // XP2 declaration 0x21ec9d0
    void SetName(const char * name);
    // XP2 declaration 0x2b2c500
    const char * GetObsoleteEra() const;
    // XP2 declaration 0x21ec9f0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x21d52c0
    GameCore::Optional<int> GetOuterDefenseHitPoints() const;
    // XP2 declaration 0x2224bb0
    void SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints);
    // XP2 declaration 0x1fe51b0
    int32 GetOuterDefenseStrength() const;
    // XP2 declaration 0x2224bc0
    void SetOuterDefenseStrength(int32 outerDefenseStrength);
    // XP2 declaration 0x2423c50
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21eca10
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x241fe60
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x21eca80
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x2423c80
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ecaf0
    void SetPrereqTech(const char * prereqTech);
    const char * GetPurchaseYield() const;
    // XP2 declaration 0x200dd40
    uint32 GetPurchaseYieldHash() const;
    // XP2 declaration 0x21ecb60
    void SetPurchaseYield(const char * purchaseYield);
    const char * GetQuote() const;
    // XP2 declaration 0x21ecbe0
    void SetQuote(const char * quote);
    const char * GetQuoteAudio() const;
    // XP2 declaration 0x21ecc50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x21d5380
    int32 GetRegionalRange() const;
    // XP2 declaration 0x2224bd0
    void SetRegionalRange(int32 regionalRange);
    // XP2 declaration 0x285fba0
    bool IsRequiresAdjacentRiver() const;
    // XP2 declaration 0x2224be0
    void SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver);
    // XP2 declaration 0x1fe29a0
    bool IsRequiresPlacement() const;
    // XP2 declaration 0x2224c00
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x285fc10
    bool IsRequiresReligion() const;
    // XP2 declaration 0x2224c20
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x2a3e330
    bool IsRequiresRiver() const;
    // XP2 declaration 0x2224c40
    void SetIsRequiresRiver(bool requiresRiver);
    const char * GetTraitType() const;
    // XP2 declaration 0x21eccc0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a81050
    GameCore::Optional<bool> IsUnlocksGovernmentPolicy() const;
    // XP2 declaration 0x2224c60
    void SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy);
    // XP2 declaration 0x1fe2ae0
    const GameCore::Definition::District * GetAdjacentDistrictReference() const;
    // XP2 declaration 0x22845f0
    void SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference);
    // XP2 declaration 0x2a3e3c0
    const GameCore::Definition::Improvement * GetAdjacentImprovementReference() const;
    // XP2 declaration 0x2284620
    void SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference);
    // XP2 declaration 0x2a3e400
    const GameCore::Definition::Resource * GetAdjacentResourceReference() const;
    // XP2 declaration 0x2284650
    void SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference);
    // XP2 declaration 0x2bf6960
    const GameCore::Definition::Building_CitizenYieldChangeReferenceCollection & GetCitizenYieldChangesReference() const;
    // XP2 declaration 0x2284940
    void SetCitizenYieldChangesReference(GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x285fbe0
    const GameCore::Definition::Terrain * GetCityAdjacentTerrainReference() const;
    // XP2 declaration 0x2284a00
    void SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
    // XP2 declaration 0x1fe5340
    const GameCore::Definition::BuildingReferenceCollection & GetDependentBuildingCollection() const;
    // XP2 declaration 0x2284c90
    void SetDependentBuildingCollection(GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
    // XP2 declaration 0x21d5270
    const GameCore::Definition::Building_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x2285010
    void SetGreatPersonPointsReference(GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x2059730
    const GameCore::Definition::Building_GreatWorkReferenceCollection & GetGreatWorkCollection() const;
    // XP2 declaration 0x2285390
    void SetGreatWorkCollection(GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
    // XP2 declaration 0x1fe52f0
    const GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection & GetMutuallyExclusiveBuildingReference() const;
    // XP2 declaration 0x2285710
    void SetMutuallyExclusiveBuildingReference(GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x1fe2ab0
    const GameCore::Definition::BuildingReferenceCollection & GetPrereqBuildingCollection() const;
    // XP2 declaration 0x22857d0
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x1fe26f0
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2285800
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2aa0
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x2285830
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe26e0
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2285860
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x1fe51d0
    const GameCore::Definition::Yield * GetPurchaseYieldReference() const;
    // XP2 declaration 0x2285890
    void SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference);
    // XP2 declaration 0x26ac1b0
    const GameCore::Definition::BuildingReplaceReferenceCollection & GetReplacedByCollection() const;
    // XP2 declaration 0x2285b80
    void SetReplacedByCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x26ac1f0
    const GameCore::Definition::BuildingReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x2285c40
    void SetReplacesCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x2a3e3d0
    const GameCore::Definition::FeatureReferenceCollection & GetRequiredFeatures() const;
    // XP2 declaration 0x2285ed0
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x2286250
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x29ef7a0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2286310
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x21d5450
    const GameCore::Definition::UnitReferenceCollection & GetUnitsPermittedCollection() const;
    // XP2 declaration 0x22865a0
    void SetUnitsPermittedCollection(GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
    // XP2 declaration 0x21d54b0
    const GameCore::Definition::FeatureReferenceCollection & GetValidFeatures() const;
    // XP2 declaration 0x2286660
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x2a3e3e0
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x22868f0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x20dd980
    const GameCore::Definition::Building_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2286c70
    void SetYieldChanges(GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x2869a40
    const GameCore::Definition::Building_YieldDistrictCopyReferenceCollection & GetYieldDistrictCopyReference() const;
    // XP2 declaration 0x2286ff0
    void SetYieldDistrictCopyReference(GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
    const GameCore::Definition::Building_YieldPerEraReferenceCollection & GetYieldsPerEra() const;
    // XP2 declaration 0x2287370
    void SetYieldsPerEra(GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
    // XP2 declaration 0x231afa0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
