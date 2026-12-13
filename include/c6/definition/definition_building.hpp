#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_Cost{};
    std::int32_t m_DefenseModifier{};
    std::int32_t m_Entertainment{};
    std::int32_t m_GrantFortification{};
    std::int32_t m_Housing{};
    std::int32_t m_Maintenance{};
    std::int32_t m_MaxPlayerInstances{};
    std::int32_t m_MaxWorldInstances{};
    std::int32_t m_OuterDefenseStrength{};
    std::int32_t m_RegionalRange{};

    // Linux XP2 RVA 0x20a1260
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x1fccc60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2003800
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x1fe4c50
    [[nodiscard]] std::int32_t GetDefenseModifier() const { return m_DefenseModifier; }
    // Linux XP2 RVA 0x21d5370
    [[nodiscard]] std::int32_t GetEntertainment() const { return m_Entertainment; }
    // Linux XP2 RVA 0x2c439f0
    [[nodiscard]] std::int32_t GetGrantFortification() const { return m_GrantFortification; }
    // Linux XP2 RVA 0x21d5460
    [[nodiscard]] std::int32_t GetHousing() const { return m_Housing; }
    // Linux XP2 RVA 0x21d5360
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x1fe2ad0
    [[nodiscard]] std::int32_t GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }
    // Linux XP2 RVA 0x1fe2ac0
    [[nodiscard]] std::int32_t GetMaxWorldInstances() const { return m_MaxWorldInstances; }
    // Linux XP2 RVA 0x1fe51b0
    [[nodiscard]] std::int32_t GetOuterDefenseStrength() const { return m_OuterDefenseStrength; }
    // Linux XP2 RVA 0x21d5380
    [[nodiscard]] std::int32_t GetRegionalRange() const { return m_RegionalRange; }
    // Linux XP2 RVA 0x1fe5b70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building
    // XP2 declaration 0x2224640
    Building();
    // XP2 declaration 0x2278f70
    // XP2 declaration 0x2279110
    virtual ~Building();  // virtual slot 0
    // No separate body
    Building(const GameCore::Definition::Building &);
    // No separate body
    Building(GameCore::Definition::Building &&);
    // No separate body
    GameCore::Definition::Building & operator=(const GameCore::Definition::Building &);
    // No separate body
    GameCore::Definition::Building & operator=(GameCore::Definition::Building &&);
    // XP2 declaration 0x2112770
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2224980
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22b09e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2be0  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e3b0  stock definition
    bool IsAdjacentCapital() const;
    // XP2 declaration 0x2224990
    void SetIsAdjacentCapital(bool adjacentCapital);
    // No separate body
    const char * GetAdjacentDistrict() const;
    // No separate body
    uint32 GetAdjacentDistrictHash() const;
    // XP2 declaration 0x21ec670
    void SetAdjacentDistrict(const char * adjacentDistrict);
    // No separate body
    const char * GetAdjacentImprovement() const;
    // XP2 declaration 0x21ec6f0
    void SetAdjacentImprovement(const char * adjacentImprovement);
    // No separate body
    const char * GetAdjacentResource() const;
    // XP2 declaration 0x21ec760
    void SetAdjacentResource(const char * adjacentResource);
    // XP2 declaration 0x2a3e3a0  stock definition
    bool IsAdjacentToMountain() const;
    // XP2 declaration 0x22249b0
    void SetIsAdjacentToMountain(bool adjacentToMountain);
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21ec7d0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x28c52f0  stock definition
    bool IsAllowsHolyCity() const;
    // XP2 declaration 0x22249d0
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x1fe4af0  stock definition
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ec840
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x285fb70  stock definition
    bool IsCapital() const;
    // XP2 declaration 0x22249f0
    void SetIsCapital(bool capital);
    // XP2 declaration 0x2871030  stock definition
    GameCore::Optional<int> GetCitizenSlots() const;
    // XP2 declaration 0x2224a10
    void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    // XP2 declaration 0x285fbb0  stock definition
    const char * GetCityAdjacentTerrain() const;
    // XP2 declaration 0x21ec880
    void SetCityAdjacentTerrain(const char * cityAdjacentTerrain);
    // XP2 declaration 0x2a3e340  stock definition
    GameCore::Optional<bool> IsCoast() const;
    // XP2 declaration 0x2224a20
    void SetIsCoast(const GameCore::Optional<bool> & coast);
    // XP2 declaration 0x2224a50
    void SetCost(int32 cost);
    // XP2 declaration 0x2224a60
    void SetDefenseModifier(int32 defenseModifier);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21ec8f0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e3a80  stock definition
    bool IsEnabledByReligion() const;
    // XP2 declaration 0x2224a70
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x2224a90
    void SetEntertainment(int32 entertainment);
    // XP2 declaration 0x285fc20  stock definition
    const char * GetGovernmentTierRequirement() const;
    // XP2 declaration 0x21ec960
    void SetGovernmentTierRequirement(const char * governmentTierRequirement);
    // XP2 declaration 0x2224aa0
    void SetGrantFortification(int32 grantFortification);
    // XP2 declaration 0x2224ab0
    void SetHousing(int32 housing);
    // XP2 declaration 0x285fb60  stock definition
    bool IsInternalOnly() const;
    // XP2 declaration 0x2224ac0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x1fe2990  stock definition
    bool IsIsWonder() const;
    // XP2 declaration 0x2224ae0
    void SetIsIsWonder(bool isWonder);
    // XP2 declaration 0x2224b00
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x2224b10
    void SetMaxPlayerInstances(int32 maxPlayerInstances);
    // XP2 declaration 0x2224b20
    void SetMaxWorldInstances(int32 maxWorldInstances);
    // XP2 declaration 0x2a3e380  stock definition
    bool IsMustBeAdjacentLand() const;
    // XP2 declaration 0x2224b30
    void SetIsMustBeAdjacentLand(bool mustBeAdjacentLand);
    // XP2 declaration 0x2a3e370  stock definition
    bool IsMustBeLake() const;
    // XP2 declaration 0x2224b50
    void SetIsMustBeLake(bool mustBeLake);
    // XP2 declaration 0x2a3e390  stock definition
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
    // XP2 declaration 0x2b2c500  stock definition
    const char * GetObsoleteEra() const;
    // XP2 declaration 0x21ec9f0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x21d52c0  stock definition
    GameCore::Optional<int> GetOuterDefenseHitPoints() const;
    // XP2 declaration 0x2224bb0
    void SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints);
    // XP2 declaration 0x2224bc0
    void SetOuterDefenseStrength(int32 outerDefenseStrength);
    // XP2 declaration 0x2423c50  stock definition
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21eca10
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x241fe60  stock definition
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x21eca80
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x2423c80  stock definition
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ecaf0
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetPurchaseYield() const;
    // XP2 declaration 0x200dd40
    uint32 GetPurchaseYieldHash() const;
    // XP2 declaration 0x21ecb60
    void SetPurchaseYield(const char * purchaseYield);
    // No separate body
    const char * GetQuote() const;
    // XP2 declaration 0x21ecbe0
    void SetQuote(const char * quote);
    // No separate body
    const char * GetQuoteAudio() const;
    // XP2 declaration 0x21ecc50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x2224bd0
    void SetRegionalRange(int32 regionalRange);
    // XP2 declaration 0x285fba0  stock definition
    bool IsRequiresAdjacentRiver() const;
    // XP2 declaration 0x2224be0
    void SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver);
    // XP2 declaration 0x1fe29a0  stock definition
    bool IsRequiresPlacement() const;
    // XP2 declaration 0x2224c00
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x285fc10  stock definition
    bool IsRequiresReligion() const;
    // XP2 declaration 0x2224c20
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x2a3e330  stock definition
    bool IsRequiresRiver() const;
    // XP2 declaration 0x2224c40
    void SetIsRequiresRiver(bool requiresRiver);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21eccc0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a81050  stock definition
    GameCore::Optional<bool> IsUnlocksGovernmentPolicy() const;
    // XP2 declaration 0x2224c60
    void SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy);
    // XP2 declaration 0x1fe2ae0  stock definition
    const GameCore::Definition::District * GetAdjacentDistrictReference() const;
    // XP2 declaration 0x22845f0
    void SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference);
    // XP2 declaration 0x2a3e3c0  stock definition
    const GameCore::Definition::Improvement * GetAdjacentImprovementReference() const;
    // XP2 declaration 0x2284620
    void SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference);
    // XP2 declaration 0x2a3e400  stock definition
    const GameCore::Definition::Resource * GetAdjacentResourceReference() const;
    // XP2 declaration 0x2284650
    void SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference);
    // XP2 declaration 0x2bf6960  stock definition
    const GameCore::Definition::Building_CitizenYieldChangeReferenceCollection & GetCitizenYieldChangesReference() const;
    // XP2 declaration 0x2284940
    void SetCitizenYieldChangesReference(GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x285fbe0  stock definition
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
    // XP2 declaration 0x2059730  stock definition
    const GameCore::Definition::Building_GreatWorkReferenceCollection & GetGreatWorkCollection() const;
    // XP2 declaration 0x2285390
    void SetGreatWorkCollection(GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
    // XP2 declaration 0x1fe52f0  stock definition
    const GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection & GetMutuallyExclusiveBuildingReference() const;
    // XP2 declaration 0x2285710
    void SetMutuallyExclusiveBuildingReference(GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x1fe2ab0  stock definition
    const GameCore::Definition::BuildingReferenceCollection & GetPrereqBuildingCollection() const;
    // XP2 declaration 0x22857d0
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x1fe26f0  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2285800
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2aa0  stock definition
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x2285830
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe26e0  stock definition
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
    // XP2 declaration 0x26ac1f0  stock definition
    const GameCore::Definition::BuildingReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x2285c40
    void SetReplacesCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x2a3e3d0  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetRequiredFeatures() const;
    // XP2 declaration 0x2285ed0
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    // No separate body
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x2286250
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x29ef7a0  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2286310
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x21d5450
    const GameCore::Definition::UnitReferenceCollection & GetUnitsPermittedCollection() const;
    // XP2 declaration 0x22865a0
    void SetUnitsPermittedCollection(GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
    // XP2 declaration 0x21d54b0  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetValidFeatures() const;
    // XP2 declaration 0x2286660
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x2a3e3e0  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x22868f0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x20dd980  stock definition
    const GameCore::Definition::Building_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2286c70
    void SetYieldChanges(GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x2869a40  stock definition
    const GameCore::Definition::Building_YieldDistrictCopyReferenceCollection & GetYieldDistrictCopyReference() const;
    // XP2 declaration 0x2286ff0
    void SetYieldDistrictCopyReference(GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
    // No separate body
    const GameCore::Definition::Building_YieldPerEraReferenceCollection & GetYieldsPerEra() const;
    // XP2 declaration 0x2287370
    void SetYieldsPerEra(GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
    // XP2 declaration 0x231afa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_AdjacentDistrictHash;  // offset 0x1c
    uint32 m_PurchaseYieldHash;  // offset 0x20
    GameCore::Optional<int> m_CitizenSlots;  // offset 0x4c
    GameCore::Optional<int> m_OuterDefenseHitPoints;  // offset 0x54
    String::Basic m_BuildingType;  // offset 0x60
    String::Basic m_Name;  // offset 0x68
    String::Basic m_ObsoleteEra;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentDistrict;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentImprovement;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentResource;  // offset 0x98
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdvisorType;  // offset 0xa8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CityAdjacentTerrain;  // offset 0xb8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0xc8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GovernmentTierRequirement;  // offset 0xd8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0xe8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqDistrict;  // offset 0xf8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x108
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PurchaseYield;  // offset 0x118
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Quote;  // offset 0x128
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_QuoteAudio;  // offset 0x138
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0x148
    bool m_AdjacentCapital : 1;  // offset 0x158
    bool m_AdjacentToMountain : 1;  // offset 0x158
    bool m_AllowsHolyCity : 1;  // offset 0x158
    bool m_Capital : 1;  // offset 0x158
    bool m_EnabledByReligion : 1;  // offset 0x158
    bool m_InternalOnly : 1;  // offset 0x158
    bool m_IsWonder : 1;  // offset 0x158
    bool m_MustBeAdjacentLand : 1;  // offset 0x158
    bool m_MustBeLake : 1;  // offset 0x159
    bool m_MustNotBeLake : 1;  // offset 0x159
    bool m_MustPurchase : 1;  // offset 0x159
    bool m_RequiresAdjacentRiver : 1;  // offset 0x159
    bool m_RequiresPlacement : 1;  // offset 0x159
    bool m_RequiresReligion : 1;  // offset 0x159
    bool m_RequiresRiver : 1;  // offset 0x159
    GameCore::Optional<bool> m_Coast;  // offset 0x15a
    GameCore::Optional<bool> m_UnlocksGovernmentPolicy;  // offset 0x15c
    const GameCore::Definition::District * m_AdjacentDistrictReference;  // offset 0x160
    const GameCore::Definition::Improvement * m_AdjacentImprovementReference;  // offset 0x168
    const GameCore::Definition::Resource * m_AdjacentResourceReference;  // offset 0x170
    GameCore::Definition::Building_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;  // offset 0x178
    const GameCore::Definition::Terrain * m_CityAdjacentTerrainReference;  // offset 0x190
    GameCore::Definition::BuildingReferenceCollection m_DependentBuildingCollection;  // offset 0x198
    GameCore::Definition::Building_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // offset 0x1b0
    GameCore::Definition::Building_GreatWorkReferenceCollection m_GreatWorkCollection;  // offset 0x1c8
    GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection m_MutuallyExclusiveBuildingReference;  // offset 0x1e0
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;  // offset 0x1f8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x210
    const GameCore::Definition::District * m_PrereqDistrictReference;  // offset 0x218
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x220
    const GameCore::Definition::Yield * m_PurchaseYieldReference;  // offset 0x228
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacedByCollection;  // offset 0x230
    GameCore::Definition::BuildingReplaceReferenceCollection m_ReplacesCollection;  // offset 0x248
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;  // offset 0x260
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // offset 0x278
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x290
    GameCore::Definition::UnitReferenceCollection m_UnitsPermittedCollection;  // offset 0x298
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;  // offset 0x2b0
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // offset 0x2c8
    GameCore::Definition::Building_YieldChangeReferenceCollection m_YieldChanges;  // offset 0x2e0
    GameCore::Definition::Building_YieldDistrictCopyReferenceCollection m_YieldDistrictCopyReference;  // offset 0x2f8
    GameCore::Definition::Building_YieldPerEraReferenceCollection m_YieldsPerEra;  // offset 0x310
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingAdjacentDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22845b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22845e0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingAdjacentImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284600
    static const char * GetPropertySql();
    // XP2 declaration 0x2284610
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingAdjacentResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284630
    static const char * GetPropertySql();
    // XP2 declaration 0x2284640
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange> > {
public:
    // XP2 declaration 0x2284660
    static const char * GetPropertySql();
    // XP2 declaration 0x22846f0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingCityAdjacentTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22849e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22849f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCollectionBuilder
namespace GameCore::Definition {
class BuildingCollectionBuilder {
public:
    // XP2 declaration 0x21ecd30
    static GameCore::Definition::Building * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed550
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingDependentBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2284a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2284a50
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint> > {
public:
    // XP2 declaration 0x2284d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2284dc0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork> > {
public:
    // XP2 declaration 0x22850b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285140
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> > {
public:
    // XP2 declaration 0x2285430
    static const char * GetPropertySql();
    // XP2 declaration 0x22854c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x22857b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22857e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285810
    static const char * GetPropertySql();
    // XP2 declaration 0x2285820
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285840
    static const char * GetPropertySql();
    // XP2 declaration 0x2285850
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPurchaseYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285870
    static const char * GetPropertySql();
    // XP2 declaration 0x2285880
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x22858a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285930
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplacesCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x2285c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c30
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder
namespace GameCore::Definition {
class BuildingRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2285c50
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c90
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x2285f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2286000
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingTraitReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22862f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2286300
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder
namespace GameCore::Definition {
class BuildingUnitsPermittedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2286320
    static const char * GetPropertySql();
    // XP2 declaration 0x2286360
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingValidFeaturesPropertyBuilder
namespace GameCore::Definition {
class BuildingValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2286640
    static const char * GetPropertySql();
    // XP2 declaration 0x2286650
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class BuildingValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2286670
    static const char * GetPropertySql();
    // XP2 declaration 0x22866b0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldChangesPropertyBuilder
namespace GameCore::Definition {
class BuildingYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> > {
public:
    // XP2 declaration 0x2286990
    static const char * GetPropertySql();
    // XP2 declaration 0x2286a20
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingYieldDistrictCopyReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy> > {
public:
    // XP2 declaration 0x2286d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2286da0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldsPerEraPropertyBuilder
namespace GameCore::Definition {
class BuildingYieldsPerEraPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra> > {
public:
    // XP2 declaration 0x2287090
    static const char * GetPropertySql();
    // XP2 declaration 0x2287120
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};
}
#endif // XP2 scaffold
