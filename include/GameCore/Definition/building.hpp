#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_PurchaseYieldHash{};
    bool m_MustPurchase{};
    BuildingReferenceCollection m_DependentBuildingCollection{};
    Building_GreatPersonPointReferenceCollection m_GreatPersonPointsReference{};
    const Yield* m_PurchaseYieldReference{};
    StartingBuildingReferenceCollection m_StartingBuildingCollection{};
    UnitReferenceCollection m_UnitsPermittedCollection{};
    Building_YieldPerEraReferenceCollection m_YieldsPerEra{};

    // Linux XP2 RVA 0x2112770
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2224980
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b09e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2224990
    void SetIsAdjacentCapital(bool adjacentCapital) { m_AdjacentCapital = adjacentCapital; }
    // Linux XP2 RVA 0x22249b0
    void SetIsAdjacentToMountain(bool adjacentToMountain) { m_AdjacentToMountain = adjacentToMountain; }
    // Linux XP2 RVA 0x22249d0
    void SetIsAllowsHolyCity(bool allowsHolyCity) { m_AllowsHolyCity = allowsHolyCity; }
    // Linux XP2 RVA 0x22249f0
    void SetIsCapital(bool capital) { m_Capital = capital; }
    // Linux XP2 RVA 0x2224a10
    void SetCitizenSlots(const std::optional<std::int32_t>& citizenSlots) { m_CitizenSlots = citizenSlots; }
    // Linux XP2 RVA 0x2224a20
    void SetIsCoast(const std::optional<bool>& coast) { m_Coast = coast; }
    // Linux XP2 RVA 0x2224a50
    void SetCost(std::int32_t cost) { m_Cost = cost; }
    // Linux XP2 RVA 0x2224a60
    void SetDefenseModifier(std::int32_t defenseModifier) { m_DefenseModifier = defenseModifier; }
    // Linux XP2 RVA 0x2224a70
    void SetIsEnabledByReligion(bool enabledByReligion) { m_EnabledByReligion = enabledByReligion; }
    // Linux XP2 RVA 0x2224a90
    void SetEntertainment(std::int32_t entertainment) { m_Entertainment = entertainment; }
    // Linux XP2 RVA 0x2224aa0
    void SetGrantFortification(std::int32_t grantFortification) { m_GrantFortification = grantFortification; }
    // Linux XP2 RVA 0x2224ab0
    void SetHousing(std::int32_t housing) { m_Housing = housing; }
    // Linux XP2 RVA 0x2224ac0
    void SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }
    // Linux XP2 RVA 0x2224ae0
    void SetIsIsWonder(bool isWonder) { m_IsWonder = isWonder; }
    // Linux XP2 RVA 0x2224b00
    void SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }
    // Linux XP2 RVA 0x2224b10
    void SetMaxPlayerInstances(std::int32_t maxPlayerInstances) { m_MaxPlayerInstances = maxPlayerInstances; }
    // Linux XP2 RVA 0x2224b20
    void SetMaxWorldInstances(std::int32_t maxWorldInstances) { m_MaxWorldInstances = maxWorldInstances; }
    // Linux XP2 RVA 0x2224b30
    void SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) { m_MustBeAdjacentLand = mustBeAdjacentLand; }
    // Linux XP2 RVA 0x2224b50
    void SetIsMustBeLake(bool mustBeLake) { m_MustBeLake = mustBeLake; }
    // Linux XP2 RVA 0x2224b70
    void SetIsMustNotBeLake(bool mustNotBeLake) { m_MustNotBeLake = mustNotBeLake; }
    // Linux XP2 RVA 0x1fe51c0
    [[nodiscard]] bool IsMustPurchase() const { return m_MustPurchase; }
    // Linux XP2 RVA 0x2224b90
    void SetIsMustPurchase(bool mustPurchase) { m_MustPurchase = mustPurchase; }
    // Linux XP2 RVA 0x2224bb0
    void SetOuterDefenseHitPoints(const std::optional<std::int32_t>& outerDefenseHitPoints) { m_OuterDefenseHitPoints = outerDefenseHitPoints; }
    // Linux XP2 RVA 0x2224bc0
    void SetOuterDefenseStrength(std::int32_t outerDefenseStrength) { m_OuterDefenseStrength = outerDefenseStrength; }
    // Linux XP2 RVA 0x200dd40
    [[nodiscard]] std::uint32_t GetPurchaseYieldHash() const { return m_PurchaseYieldHash; }
    // Linux XP2 RVA 0x2224bd0
    void SetRegionalRange(std::int32_t regionalRange) { m_RegionalRange = regionalRange; }
    // Linux XP2 RVA 0x2224be0
    void SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) { m_RequiresAdjacentRiver = requiresAdjacentRiver; }
    // Linux XP2 RVA 0x2224c00
    void SetIsRequiresPlacement(bool requiresPlacement) { m_RequiresPlacement = requiresPlacement; }
    // Linux XP2 RVA 0x2224c20
    void SetIsRequiresReligion(bool requiresReligion) { m_RequiresReligion = requiresReligion; }
    // Linux XP2 RVA 0x2224c40
    void SetIsRequiresRiver(bool requiresRiver) { m_RequiresRiver = requiresRiver; }
    // Linux XP2 RVA 0x2224c60
    void SetIsUnlocksGovernmentPolicy(const std::optional<bool>& unlocksGovernmentPolicy) { m_UnlocksGovernmentPolicy = unlocksGovernmentPolicy; }
    // Linux XP2 RVA 0x22845f0
    void SetAdjacentDistrictReference(const District* adjacentDistrictReference) { m_AdjacentDistrictReference = adjacentDistrictReference; }
    // Linux XP2 RVA 0x2284620
    void SetAdjacentImprovementReference(const Improvement* adjacentImprovementReference) { m_AdjacentImprovementReference = adjacentImprovementReference; }
    // Linux XP2 RVA 0x2284650
    void SetAdjacentResourceReference(const Resource* adjacentResourceReference) { m_AdjacentResourceReference = adjacentResourceReference; }
    // Linux XP2 RVA 0x2284940
    void SetCitizenYieldChangesReference(Building_CitizenYieldChangeReferenceCollection&& citizenYieldChangesReference) { m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference); }
    // Linux XP2 RVA 0x2284a00
    void SetCityAdjacentTerrainReference(const Terrain* cityAdjacentTerrainReference) { m_CityAdjacentTerrainReference = cityAdjacentTerrainReference; }
    // Linux XP2 RVA 0x1fe5340
    [[nodiscard]] const BuildingReferenceCollection& GetDependentBuildingCollection() const { return m_DependentBuildingCollection; }
    // Linux XP2 RVA 0x2284c90
    void SetDependentBuildingCollection(BuildingReferenceCollection&& dependentBuildingCollection) { m_DependentBuildingCollection = std::move(dependentBuildingCollection); }
    // Linux XP2 RVA 0x21d5270
    [[nodiscard]] const Building_GreatPersonPointReferenceCollection& GetGreatPersonPointsReference() const { return m_GreatPersonPointsReference; }
    // Linux XP2 RVA 0x2285010
    void SetGreatPersonPointsReference(Building_GreatPersonPointReferenceCollection&& greatPersonPointsReference) { m_GreatPersonPointsReference = std::move(greatPersonPointsReference); }
    // Linux XP2 RVA 0x2285390
    void SetGreatWorkCollection(Building_GreatWorkReferenceCollection&& greatWorkCollection) { m_GreatWorkCollection = std::move(greatWorkCollection); }
    // Linux XP2 RVA 0x2285710
    void SetMutuallyExclusiveBuildingReference(MutuallyExclusiveBuildingReferenceCollection&& mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = std::move(mutuallyExclusiveBuildingReference); }
    // Linux XP2 RVA 0x22857d0
    void SetPrereqBuildingCollection(BuildingReferenceCollection&& prereqBuildingCollection) { m_PrereqBuildingCollection = std::move(prereqBuildingCollection); }
    // Linux XP2 RVA 0x2285800
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2285830
    void SetPrereqDistrictReference(const District* prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }
    // Linux XP2 RVA 0x2285860
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x1fe51d0
    [[nodiscard]] const Yield* GetPurchaseYieldReference() const { return m_PurchaseYieldReference; }
    // Linux XP2 RVA 0x2285890
    void SetPurchaseYieldReference(const Yield* purchaseYieldReference) { m_PurchaseYieldReference = purchaseYieldReference; }
    // Linux XP2 RVA 0x2285b80
    void SetReplacedByCollection(BuildingReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }
    // Linux XP2 RVA 0x2285c40
    void SetReplacesCollection(BuildingReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }
    // Linux XP2 RVA 0x2285ed0
    void SetRequiredFeatures(FeatureReferenceCollection&& requiredFeatures) { m_RequiredFeatures = std::move(requiredFeatures); }
    // Linux XP2 RVA 0x2286250
    void SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }
    // Linux XP2 RVA 0x2286310
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }
    // Linux XP2 RVA 0x21d5450
    [[nodiscard]] const UnitReferenceCollection& GetUnitsPermittedCollection() const { return m_UnitsPermittedCollection; }
    // Linux XP2 RVA 0x22865a0
    void SetUnitsPermittedCollection(UnitReferenceCollection&& unitsPermittedCollection) { m_UnitsPermittedCollection = std::move(unitsPermittedCollection); }
    // Linux XP2 RVA 0x2286660
    void SetValidFeatures(FeatureReferenceCollection&& validFeatures) { m_ValidFeatures = std::move(validFeatures); }
    // Linux XP2 RVA 0x22868f0
    void SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }
    // Linux XP2 RVA 0x2286c70
    void SetYieldChanges(Building_YieldChangeReferenceCollection&& yieldChanges) { m_YieldChanges = std::move(yieldChanges); }
    // Linux XP2 RVA 0x2286ff0
    void SetYieldDistrictCopyReference(Building_YieldDistrictCopyReferenceCollection&& yieldDistrictCopyReference) { m_YieldDistrictCopyReference = std::move(yieldDistrictCopyReference); }
    // Linux XP2 RVA 0x2287370
    void SetYieldsPerEra(Building_YieldPerEraReferenceCollection&& yieldsPerEra) { m_YieldsPerEra = std::move(yieldsPerEra); }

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
    static void Construct();
    // XP2 declaration 0x2278f70
    // XP2 declaration 0x2279110
    void Destruct();
    // XP2 declaration 0x231afa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
