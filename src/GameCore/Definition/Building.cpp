#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
    m_AdjacentDistrictHash = adjacentDistrict ? GameCore::Utilities::MakeHash(adjacentDistrict) : 0;
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char* adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.reset();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21ec840
void Building::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char* cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char* governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.reset();
}

// Linux XP2 RVA 0x21ec9d0
void Building::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ec9f0
void Building::SetObsoleteEra(const char* obsoleteEra) {
    m_ObsoleteEra = obsoleteEra ? obsoleteEra : "";
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char* prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.reset();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char* purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.reset();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char* quote) {
    if (quote) m_Quote = quote;
    else m_Quote.reset();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char* quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.reset();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x2224640
Building::Building() = default;

// Linux XP2 RVA 0x2278f70
// Linux XP2 RVA 0x2279110
Building::~Building() = default;

// Linux XP2 RVA 0x231afa0
void Building::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2112770
    [[nodiscard]] std::int32_t Building::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2224980
    void Building::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b09e0
    void Building::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2224990
    void Building::SetIsAdjacentCapital(bool adjacentCapital) { m_AdjacentCapital = adjacentCapital; }

    // Linux XP2 RVA 0x22249b0
    void Building::SetIsAdjacentToMountain(bool adjacentToMountain) { m_AdjacentToMountain = adjacentToMountain; }

    // Linux XP2 RVA 0x22249d0
    void Building::SetIsAllowsHolyCity(bool allowsHolyCity) { m_AllowsHolyCity = allowsHolyCity; }

    // Linux XP2 RVA 0x22249f0
    void Building::SetIsCapital(bool capital) { m_Capital = capital; }

    // Linux XP2 RVA 0x2224a10
    void Building::SetCitizenSlots(const std::optional<std::int32_t>& citizenSlots) { m_CitizenSlots = citizenSlots; }

    // Linux XP2 RVA 0x2224a20
    void Building::SetIsCoast(const std::optional<bool>& coast) { m_Coast = coast; }

    // Linux XP2 RVA 0x2224a50
    void Building::SetCost(std::int32_t cost) { m_Cost = cost; }

    // Linux XP2 RVA 0x2224a60
    void Building::SetDefenseModifier(std::int32_t defenseModifier) { m_DefenseModifier = defenseModifier; }

    // Linux XP2 RVA 0x2224a70
    void Building::SetIsEnabledByReligion(bool enabledByReligion) { m_EnabledByReligion = enabledByReligion; }

    // Linux XP2 RVA 0x2224a90
    void Building::SetEntertainment(std::int32_t entertainment) { m_Entertainment = entertainment; }

    // Linux XP2 RVA 0x2224aa0
    void Building::SetGrantFortification(std::int32_t grantFortification) { m_GrantFortification = grantFortification; }

    // Linux XP2 RVA 0x2224ab0
    void Building::SetHousing(std::int32_t housing) { m_Housing = housing; }

    // Linux XP2 RVA 0x2224ac0
    void Building::SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }

    // Linux XP2 RVA 0x2224ae0
    void Building::SetIsIsWonder(bool isWonder) { m_IsWonder = isWonder; }

    // Linux XP2 RVA 0x2224b00
    void Building::SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }

    // Linux XP2 RVA 0x2224b10
    void Building::SetMaxPlayerInstances(std::int32_t maxPlayerInstances) { m_MaxPlayerInstances = maxPlayerInstances; }

    // Linux XP2 RVA 0x2224b20
    void Building::SetMaxWorldInstances(std::int32_t maxWorldInstances) { m_MaxWorldInstances = maxWorldInstances; }

    // Linux XP2 RVA 0x2224b30
    void Building::SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) { m_MustBeAdjacentLand = mustBeAdjacentLand; }

    // Linux XP2 RVA 0x2224b50
    void Building::SetIsMustBeLake(bool mustBeLake) { m_MustBeLake = mustBeLake; }

    // Linux XP2 RVA 0x2224b70
    void Building::SetIsMustNotBeLake(bool mustNotBeLake) { m_MustNotBeLake = mustNotBeLake; }

    // Linux XP2 RVA 0x1fe51c0
    [[nodiscard]] bool Building::IsMustPurchase() const { return m_MustPurchase; }

    // Linux XP2 RVA 0x2224b90
    void Building::SetIsMustPurchase(bool mustPurchase) { m_MustPurchase = mustPurchase; }

    // Linux XP2 RVA 0x2224bb0
    void Building::SetOuterDefenseHitPoints(const std::optional<std::int32_t>& outerDefenseHitPoints) { m_OuterDefenseHitPoints = outerDefenseHitPoints; }

    // Linux XP2 RVA 0x2224bc0
    void Building::SetOuterDefenseStrength(std::int32_t outerDefenseStrength) { m_OuterDefenseStrength = outerDefenseStrength; }

    // Linux XP2 RVA 0x200dd40
    [[nodiscard]] std::uint32_t Building::GetPurchaseYieldHash() const { return m_PurchaseYieldHash; }

    // Linux XP2 RVA 0x2224bd0
    void Building::SetRegionalRange(std::int32_t regionalRange) { m_RegionalRange = regionalRange; }

    // Linux XP2 RVA 0x2224be0
    void Building::SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) { m_RequiresAdjacentRiver = requiresAdjacentRiver; }

    // Linux XP2 RVA 0x2224c00
    void Building::SetIsRequiresPlacement(bool requiresPlacement) { m_RequiresPlacement = requiresPlacement; }

    // Linux XP2 RVA 0x2224c20
    void Building::SetIsRequiresReligion(bool requiresReligion) { m_RequiresReligion = requiresReligion; }

    // Linux XP2 RVA 0x2224c40
    void Building::SetIsRequiresRiver(bool requiresRiver) { m_RequiresRiver = requiresRiver; }

    // Linux XP2 RVA 0x2224c60
    void Building::SetIsUnlocksGovernmentPolicy(const std::optional<bool>& unlocksGovernmentPolicy) { m_UnlocksGovernmentPolicy = unlocksGovernmentPolicy; }

    // Linux XP2 RVA 0x22845f0
    void Building::SetAdjacentDistrictReference(const District* adjacentDistrictReference) { m_AdjacentDistrictReference = adjacentDistrictReference; }

    // Linux XP2 RVA 0x2284620
    void Building::SetAdjacentImprovementReference(const Improvement* adjacentImprovementReference) { m_AdjacentImprovementReference = adjacentImprovementReference; }

    // Linux XP2 RVA 0x2284650
    void Building::SetAdjacentResourceReference(const Resource* adjacentResourceReference) { m_AdjacentResourceReference = adjacentResourceReference; }

    // Linux XP2 RVA 0x2284940
    void Building::SetCitizenYieldChangesReference(Building_CitizenYieldChangeReferenceCollection&& citizenYieldChangesReference) { m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference); }

    // Linux XP2 RVA 0x2284a00
    void Building::SetCityAdjacentTerrainReference(const Terrain* cityAdjacentTerrainReference) { m_CityAdjacentTerrainReference = cityAdjacentTerrainReference; }

    // Linux XP2 RVA 0x1fe5340
    [[nodiscard]] const BuildingReferenceCollection& Building::GetDependentBuildingCollection() const { return m_DependentBuildingCollection; }

    // Linux XP2 RVA 0x2284c90
    void Building::SetDependentBuildingCollection(BuildingReferenceCollection&& dependentBuildingCollection) { m_DependentBuildingCollection = std::move(dependentBuildingCollection); }

    // Linux XP2 RVA 0x21d5270
    [[nodiscard]] const Building_GreatPersonPointReferenceCollection& Building::GetGreatPersonPointsReference() const { return m_GreatPersonPointsReference; }

    // Linux XP2 RVA 0x2285010
    void Building::SetGreatPersonPointsReference(Building_GreatPersonPointReferenceCollection&& greatPersonPointsReference) { m_GreatPersonPointsReference = std::move(greatPersonPointsReference); }

    // Linux XP2 RVA 0x2285390
    void Building::SetGreatWorkCollection(Building_GreatWorkReferenceCollection&& greatWorkCollection) { m_GreatWorkCollection = std::move(greatWorkCollection); }

    // Linux XP2 RVA 0x2285710
    void Building::SetMutuallyExclusiveBuildingReference(MutuallyExclusiveBuildingReferenceCollection&& mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = std::move(mutuallyExclusiveBuildingReference); }

    // Linux XP2 RVA 0x22857d0
    void Building::SetPrereqBuildingCollection(BuildingReferenceCollection&& prereqBuildingCollection) { m_PrereqBuildingCollection = std::move(prereqBuildingCollection); }

    // Linux XP2 RVA 0x2285800
    void Building::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2285830
    void Building::SetPrereqDistrictReference(const District* prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }

    // Linux XP2 RVA 0x2285860
    void Building::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x1fe51d0
    [[nodiscard]] const Yield* Building::GetPurchaseYieldReference() const { return m_PurchaseYieldReference; }

    // Linux XP2 RVA 0x2285890
    void Building::SetPurchaseYieldReference(const Yield* purchaseYieldReference) { m_PurchaseYieldReference = purchaseYieldReference; }

    // Linux XP2 RVA 0x2285b80
    void Building::SetReplacedByCollection(BuildingReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }

    // Linux XP2 RVA 0x2285c40
    void Building::SetReplacesCollection(BuildingReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }

    // Linux XP2 RVA 0x2285ed0
    void Building::SetRequiredFeatures(FeatureReferenceCollection&& requiredFeatures) { m_RequiredFeatures = std::move(requiredFeatures); }

    // Linux XP2 RVA 0x2286250
    void Building::SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }

    // Linux XP2 RVA 0x2286310
    void Building::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x21d5450
    [[nodiscard]] const UnitReferenceCollection& Building::GetUnitsPermittedCollection() const { return m_UnitsPermittedCollection; }

    // Linux XP2 RVA 0x22865a0
    void Building::SetUnitsPermittedCollection(UnitReferenceCollection&& unitsPermittedCollection) { m_UnitsPermittedCollection = std::move(unitsPermittedCollection); }

    // Linux XP2 RVA 0x2286660
    void Building::SetValidFeatures(FeatureReferenceCollection&& validFeatures) { m_ValidFeatures = std::move(validFeatures); }

    // Linux XP2 RVA 0x22868f0
    void Building::SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }

    // Linux XP2 RVA 0x2286c70
    void Building::SetYieldChanges(Building_YieldChangeReferenceCollection&& yieldChanges) { m_YieldChanges = std::move(yieldChanges); }

    // Linux XP2 RVA 0x2286ff0
    void Building::SetYieldDistrictCopyReference(Building_YieldDistrictCopyReferenceCollection&& yieldDistrictCopyReference) { m_YieldDistrictCopyReference = std::move(yieldDistrictCopyReference); }

    // Linux XP2 RVA 0x2287370
    void Building::SetYieldsPerEra(Building_YieldPerEraReferenceCollection&& yieldsPerEra) { m_YieldsPerEra = std::move(yieldsPerEra); }

    // Linux XP2 RVA 0x2a3e340
    [[nodiscard]] std::optional<bool> Building::IsCoast() const { return m_Coast; }

    // Linux XP2 RVA 0x2a3e3b0
    [[nodiscard]] bool Building::IsAdjacentCapital() const { return m_AdjacentCapital; }

    // Linux XP2 RVA 0x2a81050
    [[nodiscard]] std::optional<bool> Building::IsUnlocksGovernmentPolicy() const { return m_UnlocksGovernmentPolicy; }

    // Linux XP2 RVA 0x1fe2ae0
    [[nodiscard]] const District* Building::GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }

    // Linux XP2 RVA 0x2a3e3c0
    [[nodiscard]] const Improvement* Building::GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }

    // Linux XP2 RVA 0x2a3e400
    [[nodiscard]] const Resource* Building::GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }

    // Linux XP2 RVA 0x1fe4af0
    [[nodiscard]] const char* Building::GetBuildingType() const { return m_BuildingType.c_str(); }

    // Linux XP2 RVA 0x2871030
    [[nodiscard]] std::optional<std::int32_t> Building::GetCitizenSlots() const { return m_CitizenSlots; }

    // Linux XP2 RVA 0x2bf6960
    [[nodiscard]] const DefinitionReferenceCollection<Building_CitizenYieldChange>& Building::GetCitizenYieldChangesReference() const { return m_CitizenYieldChangesReference; }

    // Linux XP2 RVA 0x285fbb0
    [[nodiscard]] const char* Building::GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain ? m_CityAdjacentTerrain->c_str() : nullptr; }

    // Linux XP2 RVA 0x285fbe0
    [[nodiscard]] const Terrain* Building::GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }

    // Linux XP2 RVA 0x285fc20
    [[nodiscard]] const char* Building::GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement ? m_GovernmentTierRequirement->c_str() : nullptr; }

    // Linux XP2 RVA 0x2059730
    [[nodiscard]] const DefinitionReferenceCollection<Building_GreatWork>& Building::GetGreatWorkCollection() const { return m_GreatWorkCollection; }

    // Linux XP2 RVA 0x1fe52f0
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveBuilding>& Building::GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

    // Linux XP2 RVA 0x21e3a90
    [[nodiscard]] const char* Building::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2b2c500
    [[nodiscard]] const char* Building::GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }

    // Linux XP2 RVA 0x21d52c0
    [[nodiscard]] std::optional<std::int32_t> Building::GetOuterDefenseHitPoints() const { return m_OuterDefenseHitPoints; }

    // Linux XP2 RVA 0x1fe2ab0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& Building::GetPrereqBuildingCollection() const { return m_PrereqBuildingCollection; }

    // Linux XP2 RVA 0x2423c50
    [[nodiscard]] const char* Building::GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe26f0
    [[nodiscard]] const Civic* Building::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x241fe60
    [[nodiscard]] const char* Building::GetPrereqDistrict() const { return m_PrereqDistrict ? m_PrereqDistrict->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2aa0
    [[nodiscard]] const District* Building::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

    // Linux XP2 RVA 0x2423c80
    [[nodiscard]] const char* Building::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe26e0
    [[nodiscard]] const Technology* Building::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x26ac1b0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& Building::GetReplacedByCollection() const { return m_ReplacedByCollection; }

    // Linux XP2 RVA 0x26ac1f0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& Building::GetReplacesCollection() const { return m_ReplacesCollection; }

    // Linux XP2 RVA 0x2a3e3d0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& Building::GetRequiredFeatures() const { return m_RequiredFeatures; }

    // Linux XP2 RVA 0x29ef7a0
    [[nodiscard]] const Trait* Building::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x20e2be0
    [[nodiscard]] const char* Building::GetTypeName() const { return m_BuildingType.c_str(); }

    // Linux XP2 RVA 0x21d54b0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& Building::GetValidFeatures() const { return m_ValidFeatures; }

    // Linux XP2 RVA 0x2a3e3e0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& Building::GetValidTerrains() const { return m_ValidTerrains; }

    // Linux XP2 RVA 0x20dd980
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldChange>& Building::GetYieldChanges() const { return m_YieldChanges; }

    // Linux XP2 RVA 0x2869a40
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldDistrictCopy>& Building::GetYieldDistrictCopyReference() const { return m_YieldDistrictCopyReference; }

    // Linux XP2 RVA 0x2a3e3a0
    [[nodiscard]] bool Building::IsAdjacentToMountain() const { return m_AdjacentToMountain; }

    // Linux XP2 RVA 0x28c52f0
    [[nodiscard]] bool Building::IsAllowsHolyCity() const { return m_AllowsHolyCity; }

    // Linux XP2 RVA 0x285fb70
    [[nodiscard]] bool Building::IsCapital() const { return m_Capital; }

    // Linux XP2 RVA 0x21e3a80
    [[nodiscard]] bool Building::IsEnabledByReligion() const { return m_EnabledByReligion; }

    // Linux XP2 RVA 0x285fb60
    [[nodiscard]] bool Building::IsInternalOnly() const { return m_InternalOnly; }

    // Linux XP2 RVA 0x1fe2990
    [[nodiscard]] bool Building::IsIsWonder() const { return m_IsWonder; }

    // Linux XP2 RVA 0x2a3e380
    [[nodiscard]] bool Building::IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }

    // Linux XP2 RVA 0x2a3e370
    [[nodiscard]] bool Building::IsMustBeLake() const { return m_MustBeLake; }

    // Linux XP2 RVA 0x2a3e390
    [[nodiscard]] bool Building::IsMustNotBeLake() const { return m_MustNotBeLake; }

    // Linux XP2 RVA 0x285fba0
    [[nodiscard]] bool Building::IsRequiresAdjacentRiver() const { return m_RequiresAdjacentRiver; }

    // Linux XP2 RVA 0x1fe29a0
    [[nodiscard]] bool Building::IsRequiresPlacement() const { return m_RequiresPlacement; }

    // Linux XP2 RVA 0x285fc10
    [[nodiscard]] bool Building::IsRequiresReligion() const { return m_RequiresReligion; }

    // Linux XP2 RVA 0x2a3e330
    [[nodiscard]] bool Building::IsRequiresRiver() const { return m_RequiresRiver; }

    // Linux XP2 RVA 0x20a1260
    [[nodiscard]] std::uint32_t Building::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x1fccc60
    [[nodiscard]] std::uint32_t Building::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2003800
    [[nodiscard]] std::int32_t Building::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x1fe4c50
    [[nodiscard]] std::int32_t Building::GetDefenseModifier() const { return m_DefenseModifier; }

    // Linux XP2 RVA 0x21d5370
    [[nodiscard]] std::int32_t Building::GetEntertainment() const { return m_Entertainment; }

    // Linux XP2 RVA 0x2c439f0
    [[nodiscard]] std::int32_t Building::GetGrantFortification() const { return m_GrantFortification; }

    // Linux XP2 RVA 0x21d5460
    [[nodiscard]] std::int32_t Building::GetHousing() const { return m_Housing; }

    // Linux XP2 RVA 0x21d5360
    [[nodiscard]] std::int32_t Building::GetMaintenance() const { return m_Maintenance; }

    // Linux XP2 RVA 0x1fe2ad0
    [[nodiscard]] std::int32_t Building::GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }

    // Linux XP2 RVA 0x1fe2ac0
    [[nodiscard]] std::int32_t Building::GetMaxWorldInstances() const { return m_MaxWorldInstances; }

    // Linux XP2 RVA 0x1fe51b0
    [[nodiscard]] std::int32_t Building::GetOuterDefenseStrength() const { return m_OuterDefenseStrength; }

    // Linux XP2 RVA 0x21d5380
    [[nodiscard]] std::int32_t Building::GetRegionalRange() const { return m_RegionalRange; }

    // Linux XP2 RVA 0x1fe5b70
    [[nodiscard]] std::uint32_t Building::GetTypeHash() const { return m_BuildingTypeHash; }

}
