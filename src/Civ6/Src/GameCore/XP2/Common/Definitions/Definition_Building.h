#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

namespace GameCore::Definition {

class BuildingCollectionBuilder {
public:
    // XP2 declaration 0x21ecd30
    static GameCore::Definition::Building * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed550
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fccc60
inline uint32 Building::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2990
inline bool Building::IsIsWonder() const {
    return m_IsWonder;
}

// Linux XP2 RVA 0x1fe2ac0
inline int32 Building::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}

// Linux XP2 RVA 0x1fe2ad0
inline int32 Building::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}

// Linux XP2 RVA 0x2003800
inline int32 Building::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x28c52f0
inline bool Building::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

// Linux XP2 RVA 0x26ac1f0
inline const BuildingReplaceReferenceCollection & Building::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x2059730
inline const Building_GreatWorkReferenceCollection & Building::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

// Linux XP2 RVA 0x285fb70
inline bool Building::IsCapital() const {
    return m_Capital;
}

// Linux XP2 RVA 0x2bf6960
inline const Building_CitizenYieldChangeReferenceCollection & Building::GetCitizenYieldChangesReference() const {
    return m_CitizenYieldChangesReference;
}

// Linux XP2 RVA 0x21d5460
inline int32 Building::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x21d5370
inline int32 Building::GetEntertainment() const {
    return m_Entertainment;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x1fe5b70
inline uint32 GameCore::Definition::Building::GetTypeHash() const {
    return m_BuildingTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe26e0
inline const GameCore::Definition::Technology * Building::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe26f0
inline const GameCore::Definition::Civic * Building::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition

// Linux XP2 RVA 0x1fe4c50
inline int32 GameCore::Definition::Building::GetDefenseModifier() const {
    return m_DefenseModifier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5380
inline int32 Building::GetRegionalRange() const {
    return m_RegionalRange;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Building::GetOuterDefenseStrength() const {
    return m_OuterDefenseStrength;
}
inline uint32 GameCore::Definition::Building::GetPurchaseYieldHash() const {
    return m_PurchaseYieldHash;
}
inline int32 GameCore::Definition::Building::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::Building::IsEnabledByReligion() const {
    return m_EnabledByReligion;
}
inline void GameCore::Definition::Building::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building::SetIsAdjacentCapital(bool adjacentCapital) {
    this->m_AdjacentCapital = adjacentCapital;
}
inline void GameCore::Definition::Building::SetIsAdjacentToMountain(bool adjacentToMountain) {
    this->m_AdjacentToMountain = adjacentToMountain;
}
inline void GameCore::Definition::Building::SetIsAllowsHolyCity(bool allowsHolyCity) {
    this->m_AllowsHolyCity = allowsHolyCity;
}
inline void GameCore::Definition::Building::SetIsCapital(bool capital) {
    this->m_Capital = capital;
}
inline void GameCore::Definition::Building::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Building::SetDefenseModifier(int32 defenseModifier) {
    this->m_DefenseModifier = defenseModifier;
}
inline void GameCore::Definition::Building::SetIsEnabledByReligion(bool enabledByReligion) {
    this->m_EnabledByReligion = enabledByReligion;
}
inline void GameCore::Definition::Building::SetEntertainment(int32 entertainment) {
    this->m_Entertainment = entertainment;
}
inline void GameCore::Definition::Building::SetGrantFortification(int32 grantFortification) {
    this->m_GrantFortification = grantFortification;
}
inline void GameCore::Definition::Building::SetHousing(int32 housing) {
    this->m_Housing = housing;
}
inline void GameCore::Definition::Building::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}
inline void GameCore::Definition::Building::SetIsIsWonder(bool isWonder) {
    this->m_IsWonder = isWonder;
}
inline void GameCore::Definition::Building::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::Building::SetMaxPlayerInstances(int32 maxPlayerInstances) {
    this->m_MaxPlayerInstances = maxPlayerInstances;
}
inline void GameCore::Definition::Building::SetMaxWorldInstances(int32 maxWorldInstances) {
    this->m_MaxWorldInstances = maxWorldInstances;
}
inline void GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) {
    this->m_MustBeAdjacentLand = mustBeAdjacentLand;
}
inline void GameCore::Definition::Building::SetIsMustBeLake(bool mustBeLake) {
    this->m_MustBeLake = mustBeLake;
}
inline void GameCore::Definition::Building::SetIsMustNotBeLake(bool mustNotBeLake) {
    this->m_MustNotBeLake = mustNotBeLake;
}
inline void GameCore::Definition::Building::SetIsMustPurchase(bool mustPurchase) {
    this->m_MustPurchase = mustPurchase;
}
inline void GameCore::Definition::Building::SetOuterDefenseStrength(int32 outerDefenseStrength) {
    this->m_OuterDefenseStrength = outerDefenseStrength;
}
inline void GameCore::Definition::Building::SetRegionalRange(int32 regionalRange) {
    this->m_RegionalRange = regionalRange;
}
inline void GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) {
    this->m_RequiresAdjacentRiver = requiresAdjacentRiver;
}
inline void GameCore::Definition::Building::SetIsRequiresPlacement(bool requiresPlacement) {
    this->m_RequiresPlacement = requiresPlacement;
}
inline void GameCore::Definition::Building::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}
inline void GameCore::Definition::Building::SetIsRequiresRiver(bool requiresRiver) {
    this->m_RequiresRiver = requiresRiver;
}
inline void GameCore::Definition::Building::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Building::IsInternalOnly() const {
    return m_InternalOnly;
}
inline bool GameCore::Definition::Building::IsRequiresAdjacentRiver() const {
    return m_RequiresAdjacentRiver;
}
inline bool GameCore::Definition::Building::IsRequiresReligion() const {
    return m_RequiresReligion;
}
inline bool GameCore::Definition::Building::IsRequiresRiver() const {
    return m_RequiresRiver;
}
inline bool GameCore::Definition::Building::IsMustBeLake() const {
    return m_MustBeLake;
}
inline bool GameCore::Definition::Building::IsMustNotBeLake() const {
    return m_MustNotBeLake;
}
inline bool GameCore::Definition::Building::IsAdjacentToMountain() const {
    return m_AdjacentToMountain;
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * Building::GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetBuildingType() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building::GetPurchaseYieldReference() const { return m_PurchaseYieldReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetTypeName() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Building::GetName() const { return m_Name.c_str(); }
}

namespace GameCore::Definition {
inline void Building::SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference) { m_AdjacentDistrictReference = adjacentDistrictReference; }
}
namespace GameCore::Definition {
inline void Building::SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference) { m_AdjacentImprovementReference = adjacentImprovementReference; }
}
namespace GameCore::Definition {
inline void Building::SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference) { m_AdjacentResourceReference = adjacentResourceReference; }
}
namespace GameCore::Definition {
inline void Building::SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference) { m_CityAdjacentTerrainReference = cityAdjacentTerrainReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Building::SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference) { m_PurchaseYieldReference = purchaseYieldReference; }
}
namespace GameCore::Definition {
inline void Building::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void Building::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqDistrict() const { return m_PrereqDistrict.IsValid() ? m_PrereqDistrict.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain.IsValid() ? m_CityAdjacentTerrain.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Terrain * Building::GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement.IsValid() ? m_GovernmentTierRequirement.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool Building::IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }
}
namespace GameCore::Definition {
inline bool Building::IsAdjacentCapital() const { return m_AdjacentCapital; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Building::GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Resource * Building::GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Building::GetCitizenSlots() const {
    return m_CitizenSlots;
}
}
namespace GameCore::Definition {
inline void Building::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    m_CitizenSlots = citizenSlots;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Building::IsCoast() const {
    return m_Coast;
}
}
namespace GameCore::Definition {
inline void Building::SetIsCoast(const GameCore::Optional<bool> & coast) {
    m_Coast = coast;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Building::GetOuterDefenseHitPoints() const {
    return m_OuterDefenseHitPoints;
}
}
namespace GameCore::Definition {
inline void Building::SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints) {
    m_OuterDefenseHitPoints = outerDefenseHitPoints;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Building::IsUnlocksGovernmentPolicy() const {
    return m_UnlocksGovernmentPolicy;
}
}
namespace GameCore::Definition {
inline void Building::SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy) {
    m_UnlocksGovernmentPolicy = unlocksGovernmentPolicy;
}
}
namespace GameCore::Definition {
inline void Building::SetCitizenYieldChangesReference(Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference);
}
}
namespace GameCore::Definition {
inline void Building::SetDependentBuildingCollection(BuildingReferenceCollection && dependentBuildingCollection) {
    m_DependentBuildingCollection = std::move(dependentBuildingCollection);
}
}
namespace GameCore::Definition {
inline const Building_GreatPersonPointReferenceCollection & Building::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}
}
namespace GameCore::Definition {
inline void Building::SetGreatPersonPointsReference(Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}
}
namespace GameCore::Definition {
inline void Building::SetGreatWorkCollection(Building_GreatWorkReferenceCollection && greatWorkCollection) {
    m_GreatWorkCollection = std::move(greatWorkCollection);
}
}
namespace GameCore::Definition {
inline void Building::SetMutuallyExclusiveBuildingReference(MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    m_MutuallyExclusiveBuildingReference = std::move(mutuallyExclusiveBuildingReference);
}
}
namespace GameCore::Definition {
inline const BuildingReferenceCollection & Building::GetPrereqBuildingCollection() const {
    return m_PrereqBuildingCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetPrereqBuildingCollection(BuildingReferenceCollection && prereqBuildingCollection) {
    m_PrereqBuildingCollection = std::move(prereqBuildingCollection);
}
}
namespace GameCore::Definition {
inline const BuildingReplaceReferenceCollection & Building::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetReplacedByCollection(BuildingReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}
}
namespace GameCore::Definition {
inline void Building::SetReplacesCollection(BuildingReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Building::GetRequiredFeatures() const {
    return m_RequiredFeatures;
}
}
namespace GameCore::Definition {
inline void Building::SetRequiredFeatures(FeatureReferenceCollection && requiredFeatures) {
    m_RequiredFeatures = std::move(requiredFeatures);
}
}
namespace GameCore::Definition {
inline void Building::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}
}
namespace GameCore::Definition {
inline const UnitReferenceCollection & Building::GetUnitsPermittedCollection() const {
    return m_UnitsPermittedCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetUnitsPermittedCollection(UnitReferenceCollection && unitsPermittedCollection) {
    m_UnitsPermittedCollection = std::move(unitsPermittedCollection);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Building::GetValidFeatures() const {
    return m_ValidFeatures;
}
}
namespace GameCore::Definition {
inline void Building::SetValidFeatures(FeatureReferenceCollection && validFeatures) {
    m_ValidFeatures = std::move(validFeatures);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Building::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Building::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Building_YieldChangeReferenceCollection & Building::GetYieldChanges() const {
    return m_YieldChanges;
}
}
namespace GameCore::Definition {
inline void Building::SetYieldChanges(Building_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}
namespace GameCore::Definition {
inline const Building_YieldDistrictCopyReferenceCollection & Building::GetYieldDistrictCopyReference() const {
    return m_YieldDistrictCopyReference;
}
}
namespace GameCore::Definition {
inline void Building::SetYieldDistrictCopyReference(Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    m_YieldDistrictCopyReference = std::move(yieldDistrictCopyReference);
}
}
namespace GameCore::Definition {
inline void Building::SetYieldsPerEra(Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    m_YieldsPerEra = std::move(yieldsPerEra);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1260
inline uint32 Building::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x29ef7a0
inline const Trait * Building::GetTraitReference() const { return m_TraitReference; }

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2c439f0
inline int32 GameCore::Definition::Building::GetGrantFortification() const {
    return m_GrantFortification;
}

// Linux XP2 RVA 0x21d5360
inline int32 GameCore::Definition::Building::GetMaintenance() const {
    return m_Maintenance;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe51c0
inline bool Building::IsMustPurchase() const {
    return m_MustPurchase;
}

// Linux XP2 RVA 0x1fe5340
inline const BuildingReferenceCollection & Building::GetDependentBuildingCollection() const {
    return m_DependentBuildingCollection;
}

// Linux XP2 RVA 0x1fe29a0
inline bool Building::IsRequiresPlacement() const {
    return m_RequiresPlacement;
}

// Linux XP2 RVA 0x1fe2aa0
inline const District * Building::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

// Linux XP2 RVA 0x1fe52f0
inline const MutuallyExclusiveBuildingReferenceCollection & Building::GetMutuallyExclusiveBuildingReference() const {
    return m_MutuallyExclusiveBuildingReference;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21ed560
void ResolveReferences_BuildingAdjacentDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21ed570
void ResolveReferences_BuildingAdjacentImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x21ed580
void ResolveReferences_BuildingAdjacentResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x21ed590
void ResolveReferences_BuildingCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_CitizenYieldChangeCollection & building_CitizenYieldChangeDefinitions);
// XP2 declaration 0x21ed5a0
void ResolveReferences_BuildingCityAdjacentTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21ed5b0
void ResolveReferences_BuildingDependentBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ed5c0
void ResolveReferences_BuildingGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_GreatPersonPointCollection & building_GreatPersonPointDefinitions);
// XP2 declaration 0x21ed5d0
void ResolveReferences_BuildingGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_GreatWorkCollection & building_GreatWorkDefinitions);
// XP2 declaration 0x21ed5e0
void ResolveReferences_BuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::MutuallyExclusiveBuildingCollection & mutuallyExclusiveBuildingDefinitions);
// XP2 declaration 0x21ed5f0
void ResolveReferences_BuildingPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ed600
void ResolveReferences_BuildingPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21ed610
void ResolveReferences_BuildingPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21ed620
void ResolveReferences_BuildingPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21ed630
void ResolveReferences_BuildingPurchaseYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::YieldCollection & yieldDefinitions);
// XP2 declaration 0x21ed640
void ResolveReferences_BuildingReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::BuildingReplaceCollection & buildingReplaceDefinitions);
// XP2 declaration 0x21ed650
void ResolveReferences_BuildingReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::BuildingReplaceCollection & buildingReplaceDefinitions);
// XP2 declaration 0x21ed660
void ResolveReferences_BuildingRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21ed670
void ResolveReferences_BuildingStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::StartingBuildingCollection & startingBuildingDefinitions);
// XP2 declaration 0x21ed680
void ResolveReferences_BuildingTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::TraitCollection & traitDefinitions);
// XP2 declaration 0x21ed690
void ResolveReferences_BuildingUnitsPermittedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x21ed6a0
void ResolveReferences_BuildingValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21ed6b0
void ResolveReferences_BuildingValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21ed6c0
void ResolveReferences_BuildingYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_YieldChangeCollection & building_YieldChangeDefinitions);
// XP2 declaration 0x21ed6d0
void ResolveReferences_BuildingYieldDistrictCopyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_YieldDistrictCopyCollection & building_YieldDistrictCopyDefinitions);
// XP2 declaration 0x21ed6e0
void ResolveReferences_BuildingYieldsPerEra(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & building, const GameCore::Definition::Building_YieldPerEraCollection & building_YieldPerEraDefinitions);

} // namespace GameCore::Definition
