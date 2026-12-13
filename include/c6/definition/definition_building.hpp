#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building : public IProperties {
public:
    std::optional<bool> m_Coast{};
    bool m_AdjacentCapital{};
    std::optional<bool> m_UnlocksGovernmentPolicy{};

    // Linux XP2 RVA 0x2a3e340
    [[nodiscard]] std::optional<bool> IsCoast() const { return m_Coast; }
    // Linux XP2 RVA 0x2a3e3b0
    [[nodiscard]] bool IsAdjacentCapital() const { return m_AdjacentCapital; }
    // Linux XP2 RVA 0x2a81050
    [[nodiscard]] std::optional<bool> IsUnlocksGovernmentPolicy() const { return m_UnlocksGovernmentPolicy; }

    std::optional<std::int32_t> m_CitizenSlots{};
    std::optional<std::int32_t> m_OuterDefenseHitPoints{};
    std::string m_BuildingType{};
    std::string m_Name{};
    std::string m_ObsoleteEra{};
    std::optional<std::string> m_CityAdjacentTerrain{};
    std::optional<std::string> m_GovernmentTierRequirement{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqDistrict{};
    std::optional<std::string> m_PrereqTech{};
    bool m_IsWonder{};
    bool m_EnabledByReligion{};
    bool m_InternalOnly{};
    bool m_Capital{};
    bool m_AllowsHolyCity{};
    bool m_MustBeAdjacentLand{};
    bool m_AdjacentToMountain{};
    bool m_RequiresPlacement{};
    bool m_RequiresAdjacentRiver{};
    bool m_RequiresReligion{};
    bool m_RequiresRiver{};
    bool m_MustBeLake{};
    bool m_MustNotBeLake{};
    const District* m_AdjacentDistrictReference{};
    const Improvement* m_AdjacentImprovementReference{};
    const Resource* m_AdjacentResourceReference{};
    DefinitionReferenceCollection<Building_CitizenYieldChange> m_CitizenYieldChangesReference{};
    const Terrain* m_CityAdjacentTerrainReference{};
    DefinitionReferenceCollection<Building_GreatWork> m_GreatWorkCollection{};
    DefinitionReferenceCollection<MutuallyExclusiveBuilding> m_MutuallyExclusiveBuildingReference{};
    DefinitionReferenceCollection<Building> m_PrereqBuildingCollection{};
    const Civic* m_PrereqCivicReference{};
    const District* m_PrereqDistrictReference{};
    const Technology* m_PrereqTechReference{};
    DefinitionReferenceCollection<BuildingReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<BuildingReplace> m_ReplacesCollection{};
    DefinitionReferenceCollection<Feature> m_RequiredFeatures{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<Feature> m_ValidFeatures{};
    DefinitionReferenceCollection<Terrain> m_ValidTerrains{};
    DefinitionReferenceCollection<Building_YieldChange> m_YieldChanges{};
    DefinitionReferenceCollection<Building_YieldDistrictCopy> m_YieldDistrictCopyReference{};

    // Linux XP2 RVA 0x1fe2ae0
    [[nodiscard]] const District* GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }
    // Linux XP2 RVA 0x2a3e3c0
    [[nodiscard]] const Improvement* GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }
    // Linux XP2 RVA 0x2a3e400
    [[nodiscard]] const Resource* GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }
    // Linux XP2 RVA 0x1fe4af0
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType.c_str(); }
    // Linux XP2 RVA 0x2871030
    [[nodiscard]] std::optional<std::int32_t> GetCitizenSlots() const { return m_CitizenSlots; }
    // Linux XP2 RVA 0x2bf6960
    [[nodiscard]] const DefinitionReferenceCollection<Building_CitizenYieldChange>& GetCitizenYieldChangesReference() const { return m_CitizenYieldChangesReference; }
    // Linux XP2 RVA 0x285fbb0
    [[nodiscard]] const char* GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain ? m_CityAdjacentTerrain->c_str() : nullptr; }
    // Linux XP2 RVA 0x285fbe0
    [[nodiscard]] const Terrain* GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }
    // Linux XP2 RVA 0x285fc20
    [[nodiscard]] const char* GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement ? m_GovernmentTierRequirement->c_str() : nullptr; }
    // Linux XP2 RVA 0x2059730
    [[nodiscard]] const DefinitionReferenceCollection<Building_GreatWork>& GetGreatWorkCollection() const { return m_GreatWorkCollection; }
    // Linux XP2 RVA 0x1fe52f0
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveBuilding>& GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }
    // Linux XP2 RVA 0x21e3a90
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2b2c500
    [[nodiscard]] const char* GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }
    // Linux XP2 RVA 0x21d52c0
    [[nodiscard]] std::optional<std::int32_t> GetOuterDefenseHitPoints() const { return m_OuterDefenseHitPoints; }
    // Linux XP2 RVA 0x1fe2ab0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetPrereqBuildingCollection() const { return m_PrereqBuildingCollection; }
    // Linux XP2 RVA 0x2423c50
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe26f0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x241fe60
    [[nodiscard]] const char* GetPrereqDistrict() const { return m_PrereqDistrict ? m_PrereqDistrict->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2aa0
    [[nodiscard]] const District* GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }
    // Linux XP2 RVA 0x2423c80
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe26e0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x26ac1b0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& GetReplacedByCollection() const { return m_ReplacedByCollection; }
    // Linux XP2 RVA 0x26ac1f0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& GetReplacesCollection() const { return m_ReplacesCollection; }
    // Linux XP2 RVA 0x2a3e3d0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetRequiredFeatures() const { return m_RequiredFeatures; }
    // Linux XP2 RVA 0x29ef7a0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x20e2be0
    [[nodiscard]] const char* GetTypeName() const { return m_BuildingType.c_str(); }
    // Linux XP2 RVA 0x21d54b0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetValidFeatures() const { return m_ValidFeatures; }
    // Linux XP2 RVA 0x2a3e3e0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& GetValidTerrains() const { return m_ValidTerrains; }
    // Linux XP2 RVA 0x20dd980
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldChange>& GetYieldChanges() const { return m_YieldChanges; }
    // Linux XP2 RVA 0x2869a40
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldDistrictCopy>& GetYieldDistrictCopyReference() const { return m_YieldDistrictCopyReference; }
    // Linux XP2 RVA 0x2a3e3a0
    [[nodiscard]] bool IsAdjacentToMountain() const { return m_AdjacentToMountain; }
    // Linux XP2 RVA 0x28c52f0
    [[nodiscard]] bool IsAllowsHolyCity() const { return m_AllowsHolyCity; }
    // Linux XP2 RVA 0x285fb70
    [[nodiscard]] bool IsCapital() const { return m_Capital; }
    // Linux XP2 RVA 0x21e3a80
    [[nodiscard]] bool IsEnabledByReligion() const { return m_EnabledByReligion; }
    // Linux XP2 RVA 0x285fb60
    [[nodiscard]] bool IsInternalOnly() const { return m_InternalOnly; }
    // Linux XP2 RVA 0x1fe2990
    [[nodiscard]] bool IsIsWonder() const { return m_IsWonder; }
    // Linux XP2 RVA 0x2a3e380
    [[nodiscard]] bool IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }
    // Linux XP2 RVA 0x2a3e370
    [[nodiscard]] bool IsMustBeLake() const { return m_MustBeLake; }
    // Linux XP2 RVA 0x2a3e390
    [[nodiscard]] bool IsMustNotBeLake() const { return m_MustNotBeLake; }
    // Linux XP2 RVA 0x285fba0
    [[nodiscard]] bool IsRequiresAdjacentRiver() const { return m_RequiresAdjacentRiver; }
    // Linux XP2 RVA 0x1fe29a0
    [[nodiscard]] bool IsRequiresPlacement() const { return m_RequiresPlacement; }
    // Linux XP2 RVA 0x285fc10
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }
    // Linux XP2 RVA 0x2a3e330
    [[nodiscard]] bool IsRequiresRiver() const { return m_RequiresRiver; }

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
    // XP2 declaration 0x22249b0
    void SetIsAdjacentToMountain(bool adjacentToMountain);
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21ec7d0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x22249d0
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x21ec840
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x22249f0
    void SetIsCapital(bool capital);
    // XP2 declaration 0x2224a10
    void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    // XP2 declaration 0x21ec880
    void SetCityAdjacentTerrain(const char * cityAdjacentTerrain);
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
    // XP2 declaration 0x2224a70
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x2224a90
    void SetEntertainment(int32 entertainment);
    // XP2 declaration 0x21ec960
    void SetGovernmentTierRequirement(const char * governmentTierRequirement);
    // XP2 declaration 0x2224aa0
    void SetGrantFortification(int32 grantFortification);
    // XP2 declaration 0x2224ab0
    void SetHousing(int32 housing);
    // XP2 declaration 0x2224ac0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x2224ae0
    void SetIsIsWonder(bool isWonder);
    // XP2 declaration 0x2224b00
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x2224b10
    void SetMaxPlayerInstances(int32 maxPlayerInstances);
    // XP2 declaration 0x2224b20
    void SetMaxWorldInstances(int32 maxWorldInstances);
    // XP2 declaration 0x2224b30
    void SetIsMustBeAdjacentLand(bool mustBeAdjacentLand);
    // XP2 declaration 0x2224b50
    void SetIsMustBeLake(bool mustBeLake);
    // XP2 declaration 0x2224b70
    void SetIsMustNotBeLake(bool mustNotBeLake);
    // XP2 declaration 0x1fe51c0
    bool IsMustPurchase() const;
    // XP2 declaration 0x2224b90
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x21ec9d0
    void SetName(const char * name);
    // XP2 declaration 0x21ec9f0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x2224bb0
    void SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints);
    // XP2 declaration 0x2224bc0
    void SetOuterDefenseStrength(int32 outerDefenseStrength);
    // XP2 declaration 0x21eca10
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21eca80
    void SetPrereqDistrict(const char * prereqDistrict);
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
    // XP2 declaration 0x2224be0
    void SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver);
    // XP2 declaration 0x2224c00
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x2224c20
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x2224c40
    void SetIsRequiresRiver(bool requiresRiver);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21eccc0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2224c60
    void SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy);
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
    // XP2 declaration 0x1fe5340
    const GameCore::Definition::BuildingReferenceCollection & GetDependentBuildingCollection() const;
    // XP2 declaration 0x2284c90
    void SetDependentBuildingCollection(GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
    // XP2 declaration 0x21d5270
    const GameCore::Definition::Building_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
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
    // XP2 declaration 0x1fe51d0
    const GameCore::Definition::Yield * GetPurchaseYieldReference() const;
    // XP2 declaration 0x2285890
    void SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference);
    // XP2 declaration 0x2285b80
    void SetReplacedByCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x2285c40
    void SetReplacesCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x2285ed0
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    // No separate body
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x2286250
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2286310
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x21d5450
    const GameCore::Definition::UnitReferenceCollection & GetUnitsPermittedCollection() const;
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
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentDistrict;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentImprovement;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentResource;  // offset 0x98
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdvisorType;  // offset 0xa8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0xc8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PurchaseYield;  // offset 0x118
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Quote;  // offset 0x128
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_QuoteAudio;  // offset 0x138
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0x148
    bool m_MustPurchase : 1;  // offset 0x159
    GameCore::Definition::BuildingReferenceCollection m_DependentBuildingCollection;  // offset 0x198
    GameCore::Definition::Building_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // offset 0x1b0
    const GameCore::Definition::Yield * m_PurchaseYieldReference;  // offset 0x228
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // offset 0x278
    GameCore::Definition::UnitReferenceCollection m_UnitsPermittedCollection;  // offset 0x298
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
